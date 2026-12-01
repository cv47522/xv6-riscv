# Chapter 3: Page tables

---

[toc]

---

> **Theory:** [OSTEP — Paging][ostep]. Read that first; this note does not re-explain it.

Chapter source: `../../../xv6-riscv-book/mem.tex`. This note owns **how this tree builds, walks, and switches Sv39 page tables**:

- **Formats:** the address, PTE, and `satp` bit layouts as `kernel/riscv.h` encodes them.
- **Evidence:** a translation worked through with PTE values read from a running kernel.
- **Code:** `walk()`, `mappages()`, and the boot sequence in `kernel/vm.c`.

Why multi-level tables exist at all, and TLBs and PTE bits in general, belong to [OSTEP — Paging][ostep]. Lecture 4's own demos and questions are in [13-page-tables-in-xv6.md](../13-page-tables-in-xv6.md).

> [!NOTE]
> **Measured on 2026-12-01** at commit `9e80a74` with `LAB=syscall` and `make qemu-gdb CPUS=1`, by reading PTEs with GDB right after `kvminithart()` and with QEMU's `info mem`. Physical addresses of `kalloc()` pages depend on allocation order, so a different lab or CPU count can shift them; the bit layouts and formulas do not change.

## Figures

**Assembly prerequisite:** [allocation versus mapping](../../../assembly-language/docs/riscv/07-memory-and-saved-state.md#virtual-memory-map-pages-and-check-permissions). Use it for the machine-level foundation before reading this tree’s implementation below.

![A virtual address bar above a single tall page table, with arrows producing a physical address bar](fig/riscv_address.svg)

_“An abstract view of a flat page table mapping virtual to physical addresses.” — [book figure](fig/README.md), `mem.tex` `fig:riscv_address`. The 64-bit virtual address splits into a 25-bit **EXT**, a 27-bit **Index**, and a 12-bit **Offset**. The index selects one of 2^27 entries, each holding a 44-bit **PPN** and 10 **Flags**; that PPN concatenated with the untouched offset forms the 56-bit physical address. This is the lie the next figure corrects: 2^27 entries of 8 bytes is a gigabyte of page table per process, which is why no real machine uses this shape._

![A virtual address bar above three chained page tables, with a bit-level PTE diagram below](fig/riscv_pagetable.svg)

_“RISC-V address translation details.” — [book figure](fig/README.md), `mem.tex` `fig:riscv_pagetable`. Sv39: the same address, now split into **EXT** plus three 9-bit indices **L2**, **L1**, and **L0** and the 12-bit offset, walking three chained 512-entry page directories rooted at `satp`. Underneath, the 64-bit PTE laid out bit by bit — reserved bits at the top, the **PPN** in bits 53–10, then `RSW`, `D`, `A`, `G`, `U`, `X`, `W`, `R`, `V` in the low ten. Keep it open while reading `walk()` in `kernel/vm.c`: that function is the three red arrows, its `alloc` argument decides what happens when a level's `PTE_V` is clear, and those low ten bits are the flag constants in `kernel/riscv.h`._

![Two tall columns, kernel virtual on the left and physical on the right, joined by dotted lines](fig/xv6_layout.svg)

_“On the left, xv6's kernel virtual address space. RWX refer to PTE read, write, and execute permissions. On the right, the RISC-V physical address space that xv6 expects to see.” — [book figure](fig/README.md), `mem.tex` `fig:xv6_layout`. The left column, bottom to top: `PLIC` at 0x0C000000, `UART0` at 0x10000000, `VIRTIO disk` at 0x10001000, then `KERNBASE` (0x80000000) opening kernel text (R-X), kernel data, and free memory up to `PHYSTOP` (0x88000000) — and at the very top, under the trampoline at `MAXVA`, a stack of per-process kernel stacks each separated by a guard page. Every range carries its R, W, and X bits. Dotted lines to the right column show what each one maps to. Almost every one is an identity map, which is what makes `kvminit()` short; the exceptions are the interesting ones — the trampoline and those guard-page-separated kernel stacks._

![A tall column for a user address space, with an exploded panel opening the stack region](fig/processlayout.svg)

_“A process's user address space, with its initial stack.” — [book figure](fig/README.md), `mem.tex` `fig:processlayout`. The column runs 0 to `MAXVA`: **text** (R-XU), a page-aligned gap, **data**, a **guard page**, the **stack**, the **heap** (all RW-U), unused space, then **trapframe** (RW--) and **trampoline** (R-X-) at the top. Each label lists the R, W, X, and U permission bits in that fixed order, with `-` for a clear bit. The exploded panel opens the stack from the top down — the argument strings, a zero that is the **end of argv indicator**, the pointer array from `argv[argc-1]` down to `argv[0]`, and empty space below. That panel is what `kexec()` builds, in the order [ch01 walks through](ch01-operating-system-interfaces.md#replacing-the-image-kexec) — and `USERSTACK` is 2 rather than 1 under `LAB_UTIL`, so the stack in this tree can be a page taller than the one drawn._

## What xv6 actually does

**Every xv6 address space is a three-level Sv39 tree of 4 KiB page-table pages, and `satp` holds the physical page number of its root.** The kernel has one tree, shared by every hart; each process has its own.

- **One kernel page table:** `kvmmake()` in `kernel/vm.c` builds it once at boot, and `kvminithart()` loads it into `satp` on each hart. Almost every mapping is the identity, so a kernel virtual address equals the physical address.
- **One user page table per process:** `proc_pagetable()` in `kernel/proc.c` starts it with the trampoline and trapframe; `kexec()` and `uvmalloc()` fill in the low addresses.
- **Hardware and software walk the same tree:** the MMU walks it on a TLB miss; `walk()` in `kernel/vm.c` walks it in C to read or change one PTE.
- **Only the lower half of Sv39 is used:** `MAXVA` is 2^38, so the top-level index never exceeds 255 and no address needs sign extension.
- **Page-table pages are ordinary pages:** each one comes from `kalloc()`, so a tree costs one 4 KiB page per node it actually needs.

### Sv39 virtual address: index fields and offset

**A 64-bit virtual address is cut into three 9-bit indices and a 12-bit offset; only 39 bits mean anything.**

| Bits  | Width | Field           | Selects                                   | One entry covers | In this tree                               |
| ----- | ----: | --------------- | ----------------------------------------- | ---------------- | ------------------------------------------ |
| 63–39 |    25 | **Unused**      | nothing; must be zero here                | —                | `walk()` panics if `va >= MAXVA`           |
| 38–30 |     9 | **L2 index**    | an entry in the root page named by `satp` | 1 GiB            | `PX(2, va)`                                |
| 29–21 |     9 | **L1 index**    | an entry in a middle page-table page      | 2 MiB            | `PX(1, va)`                                |
| 20–12 |     9 | **L0 index**    | an entry in a leaf page-table page        | 4 KiB            | `PX(0, va)`                                |
| 11–0  |    12 | **Page offset** | a byte inside the final page              | 1 byte           | copied unchanged into the physical address |

```text
PXSHIFT(level) = PGSHIFT + 9 * level       /* 12, 21, 30 for levels 0, 1, 2 */
PX(level, va)  = (va >> PXSHIFT(level)) & 0x1FF
```

Sv39 hardware only requires bits 63–39 to copy bit 38. xv6 keeps every address below `MAXVA` (`1L << 38`, defined in `kernel/riscv.h`), so bit 38 is also zero and the upper half of the address space is never used.

### Sv39 page-table entry: PPN and flag bits

**A PTE is 64 bits: a 44-bit physical page number (PPN) above ten flag bits.** The same format serves a pointer to the next level and a leaf mapping.

| Bits  | Field    | `kernel/riscv.h` name | What it means in this tree                                                 |
| ----- | -------- | --------------------- | -------------------------------------------------------------------------- |
| 63–54 | Reserved | —                     | Always zero; xv6 never sets them.                                          |
| 53–10 | **PPN**  | `PTE2PA`, `PA2PTE`    | Physical page number of the next table, or of the mapped page at a leaf.   |
| 9–8   | RSW      | —                     | Reserved for software; the base kernel leaves them clear.                  |
| 7     | **D**    | —                     | Dirty. QEMU sets it on a write; xv6 never reads it.                        |
| 6     | **A**    | —                     | Accessed. QEMU sets it on first use, as the measured `0x4b` below shows.   |
| 5     | G        | —                     | Global. xv6 never sets it.                                                 |
| 4     | **U**    | `PTE_U`               | User mode may use the page. Clear on the trampoline, trapframe, and guard. |
| 3     | **X**    | `PTE_X`               | Executable.                                                                |
| 2     | **W**    | `PTE_W`               | Writable.                                                                  |
| 1     | **R**    | `PTE_R`               | Readable.                                                                  |
| 0     | **V**    | `PTE_V`               | Valid. Clear means "nothing here": the MMU faults and `walk()` stops.      |

> [!IMPORTANT]
> **`V` set with `R`, `W`, and `X` all clear marks a pointer to the next level; any of `R`, `W`, or `X` set marks a leaf.** `walk()` writes intermediate PTEs as `PA2PTE(page) | PTE_V` only, and `uvmunmap()` panics with `not a leaf` when `PTE_FLAGS(*pte) == PTE_V` at level 0. The base kernel puts every leaf at level 0; only the `LAB_PGTBL` superpage code accepts a leaf higher up.

The two conversion macros are the same move in opposite directions. A physical page address has twelve zero bits at the bottom; the PTE stores the remaining bits above its ten flag bits.

```text
PA2PTE(pa)     = (pa  >> 12) << 10         /* drop the offset, make room for flags */
PTE2PA(pte)    = (pte >> 10) << 12         /* drop the flags, restore the offset   */
PTE_FLAGS(pte) =  pte & 0x3FF              /* the low ten bits                     */
```

### `satp`: paging mode and root page number

**`satp` holds a mode and the root table's physical page number, not a pointer.** `MAKE_SATP()` in `kernel/riscv.h` builds it.

| Bits  | Field        | Value xv6 writes                                                               |
| ----- | ------------ | ------------------------------------------------------------------------------ |
| 63–60 | **MODE**     | `8` for Sv39 (`SATP_SV39` is `8L << 60`); `start()` writes `0`, Bare, at boot. |
| 59–44 | **ASID**     | `0`. xv6 does not use address-space identifiers.                               |
| 43–0  | **Root PPN** | `(uint64)pagetable >> 12`.                                                     |

```text
MAKE_SATP(pagetable) = (8L << 60) | ((uint64)pagetable >> 12)

kernel_pagetable = 0x87fff000  ->  satp = 0x8000000000087fff     (measured)
init's pagetable = 0x87f52000  ->  satp = 0x8000000000087f52     (measured)
```

The root must be named physically because the MMU has to read it before any translation exists. `kernel_pagetable` is a `kalloc()` pointer, which is a physical address that the kernel can also use as a virtual one thanks to the identity map, so `MAKE_SATP()` can shift it directly.

### Why three levels: Sv39 arithmetic

**The level count is forced by two sizes: a page-table page must fit in one 4 KiB page, and a PTE is 8 bytes.** The general argument, and why a multi-level table is a trie, is in [Paging: multi-level page tables][ostep-multilevel] and [more than two levels][ostep-levels]; this table plugs in xv6's numbers.

| Quantity                          | Calculation                                        | Result                       |
| --------------------------------- | -------------------------------------------------- | ---------------------------- |
| **Offset bits**                   | `PGSIZE` = 4096 = 2^12                             | 12                           |
| **PTEs per page-table page**      | 4096 B / 8 B (`sizeof(pte_t)`)                     | 512 = 2^9, so 9 bits a level |
| **Virtual page-number bits**      | 39 − 12                                            | 27                           |
| **Levels**                        | 27 / 9                                             | **3**                        |
| **A flat table instead**          | 2^27 entries × 8 B                                 | 1 GiB per process            |
| **`init`'s real tree** (measured) | 1 root + 2 for the low pages + 2 for the top pages | **5 pages, 20 KiB**          |

`init`'s low pages (text, data, guard, stack) all sit under L2 entry 0, and its trapframe and trampoline sit under L2 entry 255. Each of those two regions needs its own L1 and L0 page, and nothing else does. A flat table would spend the same gigabyte on a four-page program as on a large one; the tree spends memory only where mappings exist.

### Kernel address space built by `kvmmake()`

**The kernel maps devices and RAM at their own physical addresses, then adds two kinds of high mapping that are not identities.** The physical map itself (what QEMU puts where) is in [the OS design note](../11-os-design-in-xv6.md#qemu-machine-configuration-and-physical-memory-map); this table is what `kvmmake()` installs, with permissions as QEMU's `info mem` reported them.

| Region                       | Virtual address                           | Physical address                            | Size                                     | Permissions | Installed by       |
| ---------------------------- | ----------------------------------------- | ------------------------------------------- | ---------------------------------------- | ----------- | ------------------ |
| **UART0**                    | `0x10000000`                              | same                                        | 1 page                                   | `R W`       | `kvmmake()`        |
| **Virtio disk**              | `0x10001000`                              | same                                        | 1 page                                   | `R W`       | `kvmmake()`        |
| **PLIC**                     | `0x0c000000`                              | same                                        | `0x4000000` (64 MiB)                     | `R W`       | `kvmmake()`        |
| **Kernel text**              | `KERNBASE` to `etext` (`0x80007000` here) | same                                        | 7 pages in this build                    | `R X`       | `kvmmake()`        |
| **Kernel data and free RAM** | `etext` to `PHYSTOP` (`0x88000000`)       | same                                        | the rest of the 128 MiB                  | `R W`       | `kvmmake()`        |
| **Trampoline**               | `TRAMPOLINE` = `0x3ffffff000`             | `trampoline` = `0x80006000`                 | 1 page                                   | `R X`       | `kvmmake()`        |
| **Kernel stacks**            | `KSTACK(i)`; `0x3fffffd000` for slot 0    | a `kalloc()` page (`0x87f99000` for slot 0) | 1 page × `NPROC` (64; 10 under `LAB_FS`) | `R W`       | `proc_mapstacks()` |

The last two rows are the exceptions, and both create **two virtual addresses for one physical page**:

- **Trampoline:** its page already lies inside the identity-mapped kernel text at `0x80006000`. The second mapping at the top of the address space exists because every user page table maps it at the same address; see [the OS design note](../11-os-design-in-xv6.md#why-can-the-user-page-table-contain-kernel-pages-at-all).
- **Kernel stacks:** each stack page also sits inside the identity-mapped free RAM. Only the high mapping has a neighbour that is never mapped: `KSTACK(p)` is `TRAMPOLINE - (p + 1) * 2 * PGSIZE`, so every other page is skipped. The measured L0 entry for `0x3fffffe000`, between stack 0 and the trampoline, is `0`, so a stack overflow there faults instead of overwriting the next stack.

`LAB_NET` adds two more identity mappings, PCI-E configuration space at `0x30000000` and the e1000 registers at `0x40000000`.

### User address space for the first process

**A user tree maps a few low pages for the program and the same two pages at the top as the kernel tree.** The layout and its stack are explained in [C in xv6](../10-c-in-xv6.md#user-address-space-text-data-guard-stack-and-heap); this is the page table that layout produced for `init`, read with `info mem` at its first trap (`open`, `a7` = 15).

| Virtual address | Physical address | `info mem` attributes | Contents                     | Installed by               |
| --------------- | ---------------- | --------------------- | ---------------------------- | -------------------------- |
| `0x0`           | `0x87f4f000`     | `r-xu-a-`             | text                         | `kexec()` via `uvmalloc()` |
| `0x1000`        | `0x87f4c000`     | `rw-u---`             | data                         | `kexec()` via `uvmalloc()` |
| `0x2000`        | `0x87f4b000`     | `rw-----`             | stack guard, `PTE_U` cleared | `uvmclear()`               |
| `0x3000`        | `0x87f4a000`     | `rw-u-ad`             | stack (`USERSTACK` = 1 here) | `kexec()` via `uvmalloc()` |
| `0x3fffffe000`  | `0x87f56000`     | `rw---a-`             | trapframe, no `PTE_U`        | `proc_pagetable()`         |
| `0x3ffffff000`  | `0x80006000`     | `r-x--a-`             | trampoline, no `PTE_U`       | `proc_pagetable()`         |

QEMU prints attributes in the order `r w x u g a d`, with `-` for a clear bit. The guard page is mapped but not user-accessible, so a stack overflow in user mode faults rather than reading the data page.

### Switching page tables: every `satp` write

**Four places write `satp`, and each paging-on write sits between two `sfence.vma` instructions.**

| Writer              | File                  | Value written                                                                              | Why the fences matter                                       |
| ------------------- | --------------------- | ------------------------------------------------------------------------------------------ | ----------------------------------------------------------- |
| **`start()`**       | `kernel/start.c`      | `0`: Bare mode, paging off                                                                 | none needed; nothing is cached yet                          |
| **`kvminithart()`** | `kernel/vm.c`         | `MAKE_SATP(kernel_pagetable)`                                                              | first waits for page-table stores, then drops stale entries |
| **`uservec`**       | `kernel/trampoline.S` | `p->trapframe->kernel_satp`                                                                | entering the kernel from user mode                          |
| **`userret`**       | `kernel/trampoline.S` | the user `satp` in `a0`, built by `MAKE_SATP(p->pagetable)` in `usertrap()` or `forkret()` | returning to user mode                                      |

The fence before a write makes earlier page-table stores visible to the MMU; the fence after it discards translations cached from the old tree. Because xv6 leaves the ASID at `0`, the flush is always the whole TLB. See [TLBs and context switches][ostep-tlb-switch] for the general trade-off.

## Divergences

| Book, lecture, or upstream code                                                | This tree                                                                                                                                                                                                                     |
| ------------------------------------------------------------------------------ | ----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| **`walk()` descends all three levels**                                         | Under `LAB_PGTBL`, `walk()` returns early when an upper-level PTE is a leaf (`PTE_LEAF()`), to support superpages. Without that lab, the code matches the book.                                                               |
| **"The stack is a single page"**                                               | `USERSTACK` in `kernel/param.h` is 2 under `LAB_UTIL` and 1 otherwise; the measured `init` above has one stack page.                                                                                                          |
| **Upstream `uvmalloc()` zeroes new pages; `kalloc()` and `kfree()` fill junk** | Under `LAB_SYSCALL` all three `memset()` calls are compiled out, so a page keeps its old contents. The [attack lab](../labs/15-syscall-attack.md#setup-differences-in-this-checkout) depends on this.                         |
| **Lecture 4: heap memory is allocated lazily, on first access**                | Only for `sbrklazy()`, which raises `p->sz` and lets `vmfault()` map the page on first touch; plain `sbrk()` is eager. See [the OS design note](../11-os-design-in-xv6.md#vmfault-lazy-allocation-during-user-memory-copies). |
| **Kernel page table maps only RAM and three devices**                          | `LAB_NET` adds PCI-E configuration space and e1000 mappings in `kvmmake()`.                                                                                                                                                   |

## Code walked through

### `walk()`: the hardware walk, written in C

**`walk(pagetable, va, alloc)` returns the address of the level-0 PTE for `va`, creating missing page-table pages when `alloc` is nonzero.** It returns the PTE's address rather than its value so that callers such as `mappages()` can write it.

```mermaid
flowchart TD
    A["Caller passes walk() a root pagetable, a va, and alloc"] --> B{"Is va >= MAXVA?"}
    B -->|yes| P["walk() panics with walk"]
    B -->|no| C["walk() sets level = 2"]
    C --> D["walk() reads the PTE at &pagetable[PX(level, va)]"]
    D --> E{"Is PTE_V set in that PTE?"}
    E -->|yes| F["walk() follows it: pagetable = PTE2PA(*pte)"]
    E -->|no| G{"Is alloc nonzero, and does kalloc() return a page?"}
    G -->|no| Z["walk() returns 0"]
    G -->|yes| H["walk() zeroes the page and stores PA2PTE(page) | PTE_V"]
    F --> I{"Is level - 1 still above 0?"}
    H --> I
    I -->|yes: level--| D
    I -->|no| R["walk() returns &pagetable[PX(0, va)]"]

    classDef decision fill:#f0f0ff,stroke:#66c
    classDef data fill:#f0fff0,stroke:#6c6
    classDef processing fill:#fffff0,stroke:#cc6
    classDef commit fill:#f0ffff,stroke:#6cc
    classDef failure fill:#ffd9d9,stroke:#c66
    class B,E,G,I decision
    class D,F data
    class A,C,H processing
    class R commit
    class P,Z failure
```

_Legend: blue marks decisions, green marks reading a PTE, yellow marks work, cyan marks the successful result, and red marks failure. Each node's label carries the same meaning without colour._

Three details the diagram does not show:

- **The returned PTE may be invalid.** `walk()` checks `PTE_V` only on the two upper levels; `walkaddr()`, `mappages()`, and `uvmunmap()` each test the leaf themselves.
- **Following a PTE uses the physical address as a pointer.** `PTE2PA(*pte)` is physical, and the kernel dereferences it directly because of its identity map of RAM.
- **New intermediate PTEs carry only `PTE_V`.** That is the pointer encoding from the [PTE table](#sv39-page-table-entry-ppn-and-flag-bits); permissions live only at the leaf.

| Question               | The MMU's walk                                   | `walk()` in `kernel/vm.c`                                |
| ---------------------- | ------------------------------------------------ | -------------------------------------------------------- |
| **Which tree?**        | The one in `satp`                                | Any tree passed in, active or not                        |
| **Missing level?**     | Page fault (`scause` 12, 13, or 15)              | Returns `0`, or allocates a page when `alloc` is set     |
| **Result**             | A physical address, cached in the TLB            | A pointer to the level-0 PTE                             |
| **Permission checks?** | Checks `R`, `W`, `X`, and `U` against the access | None; `walkaddr()` checks `PTE_V` and `PTE_U` afterwards |

### `mappages()`: writing leaf PTEs for a range

`mappages(pagetable, va, size, pa, perm)` maps `size` bytes one page at a time:

1. It panics unless `va` and `size` are page-aligned and `size` is nonzero.
2. For each page, it calls `walk(pagetable, a, 1)` and returns `-1` if a page-table page cannot be allocated.
3. It panics with `mappages: remap` if the leaf already has `PTE_V`.
4. It writes `PA2PTE(pa) | perm | PTE_V` and advances `a` and `pa` by `PGSIZE`.

A `-1` return can leave the earlier pages of the range mapped, so callers such as `proc_pagetable()` and `uvmalloc()` undo what they already did.

### `kvminit()` and `kvminithart()`: building then enabling

`main()` in `kernel/main.c` runs these in order on hart 0; the other harts run only step 3:

1. `kinit()` puts every page from `end` to `PHYSTOP` on the free list. `kfree()` pushes onto the head, so the first `kalloc()` returns the highest page, `0x87fff000`.
2. `kvminit()` calls `kvmmake()`, which builds the tree while paging is still off. It is just data in memory at this point.
3. `kvminithart()` runs `sfence_vma()`, writes `MAKE_SATP(kernel_pagetable)` to `satp`, and runs `sfence_vma()` again. The next instruction fetch is translated, and works only because the kernel text is identity-mapped.

Step 1 is why the measured page-table pages below count down from `0x87fff000`: the root, then the L1 and L0 pages `walk()` allocated for UART0, each from the head of the same list.

### Worked translation: UART0 through the measured kernel tree

**Translating `0x10000000` takes three PTE loads and one concatenation; every value below was read from the running kernel.**

```mermaid
flowchart LR
    S["satp = 0x8000000000087fff<br/>root PPN 0x87fff"] --> R["root page 0x87fff000<br/>entry [0] = 0x21fff801<br/>flags V only"]
    R --> M["L1 page 0x87ffe000<br/>entry [128] = 0x21fff401<br/>flags V only"]
    M --> L["L0 page 0x87ffd000<br/>entry [0] = 0x4000007<br/>flags V R W"]
    L --> P["physical address<br/>0x10000000 + offset 0"]

    classDef routing fill:#f0f0ff,stroke:#66c
    classDef data fill:#f0fff0,stroke:#6c6
    classDef commit fill:#f0ffff,stroke:#6cc
    class S routing
    class R,M,L data
    class P commit
```

1. **Split the address.** `0x10000000 >> 30` is `0`, `(0x10000000 >> 21) & 0x1ff` is `0x80` (128), `(0x10000000 >> 12) & 0x1ff` is `0`, and the offset `0x10000000 & 0xfff` is `0`.
2. **Find the root.** `satp & 0xfffffffffff` is `0x87fff`; shifted left 12, the root is at `0x87fff000`.
3. **Read L2 entry 0** at `0x87fff000 + 0 * 8`: `0x21fff801`. Its flags are `0x001`, so it points onward to `(0x21fff801 >> 10) << 12` = `0x87ffe000`.
4. **Read L1 entry 128** at `0x87ffe000 + 128 * 8` = `0x87ffe400`: `0x21fff401`, pointing to `0x87ffd000`.
5. **Read L0 entry 0** at `0x87ffd000`: `0x4000007`. Flags `0x7` are `V | R | W`, so this is a leaf, and its page is `(0x4000007 >> 10) << 12` = `0x10000000`.
6. **Join page and offset:** `0x10000000 | 0` = `0x10000000`, the identity the kernel asked for.

The same arithmetic on other addresses, from the same GDB session:

| Virtual address                  | L2 / L1 / L0 index | Leaf PTE     | Flags     | Physical page |
| -------------------------------- | ------------------ | ------------ | --------- | ------------- |
| **`0x10001000`** (virtio)        | 0 / 128 / 1        | `0x4000407`  | `V R W`   | `0x10001000`  |
| **`0x0c000000`** (PLIC)          | 0 / 96 / 0         | `0x3000007`  | `V R W`   | `0x0c000000`  |
| **`0x80000000`** (`KERNBASE`)    | 2 / 0 / 0          | `0x2000004b` | `V R X A` | `0x80000000`  |
| **`0x3ffffff000`** (trampoline)  | 255 / 511 / 511    | `0x2000180b` | `V R X`   | `0x80006000`  |
| **`0x3fffffd000`** (`KSTACK(0)`) | 255 / 511 / 509    | `0x21fe6407` | `V R W`   | `0x87f99000`  |
| **`0x3fffffe000`** (guard)       | 255 / 511 / 510    | `0`          | none      | unmapped      |

UART0 and the virtio disk share every page-table page and differ only in the L0 index, because they are adjacent pages. The trampoline lands on index 255 at the top level, not 511, because xv6's `MAXVA` stops at bit 38.

## Questions I had

### Why does Sv39 use three levels instead of one flat table?

**A flat table for 27 page-number bits costs 1 GiB per process; three levels of 512 entries cost only the pages that are used.** The count of three is not chosen: 9 bits per level keeps each table in one 4 KiB page, and 27 / 9 = 3. The numbers are in [Why three levels](#why-three-levels-sv39-arithmetic), and `init` needs just 5 page-table pages.

### How does a virtual address become a physical address?

**Use the three 9-bit indices to read three PTEs in turn, then put the last PTE's PPN above the untouched 12-bit offset.**

```text
pa = PTE2PA(L0_pte) | (va & 0xfff)
```

The [worked translation](#worked-translation-uart0-through-the-measured-kernel-tree) does it by hand with real values.

### How is the `satp` value calculated, and is the address in it physical?

**`satp = (8 << 60) | (root_physical_address >> 12)`, and the address is physical.** The MMU reads the root before it can translate anything, so a virtual address would be circular. xv6 shifts `kernel_pagetable` directly because the identity map makes a `kalloc()` pointer both physical and virtual. See [`satp`: paging mode and root page number](#satp-paging-mode-and-root-page-number).

### Why do kernel PTEs end in `1`, `7`, `b`, or `4b`?

**The low ten bits are flags, and each pattern is one meaning:**

| Low bits | Flags     | Meaning                                              |
| -------- | --------- | ---------------------------------------------------- |
| `0x001`  | `V`       | Pointer to the next page-table level                 |
| `0x007`  | `V R W`   | Readable and writable data or device registers       |
| `0x00b`  | `V R X`   | Executable code, not writable                        |
| `0x04b`  | `V R X A` | The same, after QEMU set the accessed bit on a fetch |

## Lab connection

The [pgtbl lab](https://pdos.csail.mit.edu/6.1810/2026/labs/pgtbl.html) works directly on this chapter's code. This tree already carries its hooks, all behind `LAB_PGTBL`; `vmprint()` is also compiled under `SOL_MMAP` and `SOL_COW`:

| Hook in this tree                                                | What the lab uses it for                                |
| ---------------------------------------------------------------- | ------------------------------------------------------- |
| **`vmprint()`** in `kernel/vm.c`, an empty stub                  | Printing a page table; Lecture 4 prints one in its demo |
| **`pgpte()`** in `kernel/vm.c`                                   | A test hook that returns `walk(pagetable, va, 0)`       |
| **`PTE_LEAF()`** in `kernel/riscv.h` and `walk()`'s early return | Recognising a leaf above level 0                        |
| **`SUPERPGSIZE`** and its rounding macros                        | 2 MiB pages, which are leaves at level 1                |

No derivation note exists for this lab yet; one would go under [`docs/labs/`](../labs/README.md).

[ostep-multilevel]: ../../../operating-system/Paging.md#20-multi-level-page-tables-203
[ostep-levels]: ../../../operating-system/Paging.md#more-than-two-levels
[ostep-tlb-switch]: ../../../operating-system/Paging.md#13-tlb-issue-context-switches-195
[ostep]: ../../../operating-system/Paging.md
