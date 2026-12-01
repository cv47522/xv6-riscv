# Page Tables in xv6: Lecture 4 demos, measurements, and differences

**How does one physical memory hold many isolated address spaces?** This companion to Lecture 4, [_Virtual memory/Page tables_](../lectures/l-vm.txt), checks the lecture's GDB arithmetic and QEMU demo against this tree and answers its in-class questions. The Sv39 formats, the code walk, and a full worked translation live in the [Chapter 3 note](book/ch03-page-tables.md), which is the book reading for [Homework 4](https://pdos.csail.mit.edu/6.1810/2026/homework/xv6-pgtbl.html).

---

[toc]

---

> [!IMPORTANT]
> **Status: draft study notes.** Lecture 4 is not yet marked studied in [STUDY-PROGRESS.md](../STUDY-PROGRESS.md#lectures). Measurements below come from commit `9e80a74` with `LAB=syscall`, run under `make qemu-gdb CPUS=1` on 2026-12-01.

## Page tables at a glance

- **The MMU translates every load, store, and fetch:** software issues only virtual addresses, and the page table the kernel wrote decides which physical address each one reaches.
- **`satp` selects the address space:** the kernel switches processes' memory by writing a different root page number into it.
- **Sv39 is a three-level tree:** 9 index bits per level keep each page-table page at exactly 4 KiB, and 27 / 9 gives three levels.
- **Flags enforce isolation:** a missing `PTE_V`, or an access the `R`, `W`, `X`, and `U` bits forbid, raises a page fault that traps into the kernel.
- **The kernel maps itself too:** mostly identity mappings, so a physical address is directly usable as a kernel pointer, plus the trampoline and guarded kernel stacks at the top.

### Concept ownership: where each explanation lives

| Explanation                                                        | Owning note                                                                                                                                                 |
| ------------------------------------------------------------------ | ----------------------------------------------------------------------------------------------------------------------------------------------------------- |
| **Why paging, why multi-level tables, and TLBs in general**        | [OSTEP — Paging](../../operating-system/Paging.md), Chapters 18–20                                                                                          |
| **Sv39 bit layouts, `walk()`, `kvmmake()`, and `satp` in this tree** | [Chapter 3 note](book/ch03-page-tables.md#what-xv6-actually-does)                                                                                         |
| **Physical memory map of the QEMU `virt` board**                   | [OS design note](11-os-design-in-xv6.md#qemu-machine-configuration-and-physical-memory-map)                                                                 |
| **User layout: text, data, guard, stack, and heap**                | [C in xv6](10-c-in-xv6.md#user-address-space-text-data-guard-stack-and-heap)                                                                                |
| **How the kernel reads a user pointer**                            | [OS design note](11-os-design-in-xv6.md#user-address-translation-checks-and-kernel-access)                                                                  |
| **Lecture 4's demos, questions, and differences**                  | This note                                                                                                                                                   |

## Lecture 4 topic map

| Lecture topic                                      | Generic concept (read when needed)                                                                                     | xv6-specific explanation                                                                                                                    |
| -------------------------------------------------- | ---------------------------------------------------------------------------------------------------------------------- | ------------------------------------------------------------------------------------------------------------------------------------------- |
| **Isolated address spaces**                        | [Address Spaces and Translation](../../operating-system/Address_Spaces_And_Translation.md)                             | [Program isolation](11-os-design-in-xv6.md#program-isolation-hardware-faults-and-kernel-checks)                                             |
| **MMU, VA to PA, page table in memory**            | [A simple paging example](../../operating-system/Paging.md#2-a-simple-example-and-overview-181)                                         | [Worked translation](book/ch03-page-tables.md#worked-translation-uart0-through-the-measured-kernel-tree)                                    |
| **`satp`**                                         | [Q17: one register per tree](../../operating-system/Paging.md#q17--how-many-registers-does-hardware-need-for-a-two-level-table-a-three-level-one) | [`satp` format](book/ch03-page-tables.md#satp-paging-mode-and-root-page-number)                                       |
| **4 KiB pages, Sv39's 39 bits, PTE format**        | [What is in a PTE](../../operating-system/Paging.md#4-whats-actually-in-the-page-table-183)                            | [Address fields](book/ch03-page-tables.md#sv39-virtual-address-index-fields-and-offset), [PTE bits](book/ch03-page-tables.md#sv39-page-table-entry-ppn-and-flag-bits) |
| **Flat table versus three levels; why 9 bits**     | [Multi-level page tables](../../operating-system/Paging.md#20-multi-level-page-tables-203)                             | [Sv39 arithmetic](book/ch03-page-tables.md#why-three-levels-sv39-arithmetic)                                                                |
| **TLB, `sfence.vma`, `PTE_G`, ASIDs, superpages**  | [TLBs and context switches](../../operating-system/Paging.md#13-tlb-issue-context-switches-195)                        | [TLB questions](#tlb-questions-full-flushes-global-pages-and-asids)                                                                                |
| **Page faults from `V` or `W`**                    | [Page fault](../../operating-system/Paging.md#page-fault)                                                              | [`vmfault()`](11-os-design-in-xv6.md#vmfault-lazy-allocation-during-user-memory-copies); [ch05](book/ch05-page-faults.md), when written      |
| **Kernel page table (book `fig:xv6_layout`)**      | —                                                                                                                      | [`kvmmake()` mappings](book/ch03-page-tables.md#kernel-address-space-built-by-kvmmake), [`info mem` demo](#qemu-info-mem-the-whole-kernel-page-table) |
| **Per-process tables (book `fig:processlayout`)**  | [Q6: why per-process](../../operating-system/Paging.md#q6--why-is-the-page-table-per-process-rather-than-per-machine)   | [First process's table](book/ch03-page-tables.md#user-address-space-for-the-first-process)                                                 |
| **`kvmmap()`, `mappages()`, `walk()`**             | —                                                                                                                      | [Code walked through](book/ch03-page-tables.md#code-walked-through)                                                                         |
| **`kvminithart()` and the TLB flush**              | —                                                                                                                      | [Every `satp` write](book/ch03-page-tables.md#switching-page-tables-every-satp-write)                                                       |
| **The UART0 GDB arithmetic**                       | —                                                                                                                      | [The lecture's index arithmetic](#the-lectures-gdb-index-arithmetic-for-uart0)                                                             |
| **`kexec()` building a user table**                | [`exec()`](../../operating-system/The_Process_Abstraction.md#73-exec--become-a-different-program-53)                   | [Hostile ELF checks](11-os-design-in-xv6.md#exec-hostile-elf-checks-and-failure-cleanup)                                                    |

No practice program exists for this lecture yet. Lecture 4's own demo, `vmprint()`, is the [pgtbl lab](book/ch03-page-tables.md#lab-connection)'s first exercise, so this note does not supply one.

## The lecture's GDB index arithmetic for UART0

**The lecture splits `UART0` (`0x10000000`) into indices with shifts in GDB; this build gives the same indices, and its leaf PTE has flags the lecture leaves as a question.**

![A virtual address bar above three chained page tables, with a bit-level PTE diagram below](book/fig/riscv_pagetable.svg)

_“RISC-V address translation details.” — [book figure](book/fig/README.md), `mem.tex` `fig:riscv_pagetable`. The virtual address is split into **L2**, **L1**, and **L0** indices and an **Offset**; three page-table pages chain from `satp` to the physical page, and the PTE is drawn bit by bit below. For this lecture, the three shifts below compute exactly the three boxes labelled L2, L1, and L0 for UART0. In this tree those boxes resolve to measured page-table pages at `0x87fff000`, `0x87ffe000`, and `0x87ffd000`._

An excerpt of the lecture's commands from `lectures/l-vm.txt`, with index labels added:

```text
(gdb) p/x 0x10000000 >> 12 >> 9 >> 9            # L2 index
$1 = 0x0
(gdb) p/x 0x10000000 >> 12 >> 9                 # L1 index
$2 = 0x80
(gdb) p/x (0x10000000 >> 12) & 0x1ff            # L0 index
$4 = 0x0
(gdb) p/x 0x10000000 & 0xfff                    # offset
$5 = 0x0
(gdb) print/x (0x4000000 >> 10) << 12           # PPN back to an address
$2 = 0x10000000
```

| Step                    | Lecture's expression            | Equivalent in `kernel/riscv.h` | Value in this build                        |
| ----------------------- | ------------------------------- | ------------------------------ | ------------------------------------------ |
| **L2 index**            | `va >> 12 >> 9 >> 9`            | `PX(2, va)`                    | `0`                                        |
| **L1 index**            | `va >> 12 >> 9`                 | `PX(1, va)`                    | `0x80` (128)                               |
| **L0 index**            | `(va >> 12) & 0x1ff`            | `PX(0, va)`                    | `0`                                        |
| **Leaf PTE**            | shown as `0x4000000`            | `*walk(kernel_pagetable, va, 0)` | `0x4000007`                              |
| **PTE back to address** | `(pte >> 10) << 12`             | `PTE2PA(pte)`                  | `0x10000000`                               |

Two points the lecture leaves open:

- **The L1 expression has no `& 0x1ff`.** It is right only because `0x10000000` has no bits above bit 29. For an address like `0x3ffffff000`, `va >> 21` is `0x1ffff`, while `PX(1, va)` is `0x1ff`; always mask.
- **"What's the 7 in the low bits of the PTE?"** It is `V | R | W`: valid, readable, writable, and not executable or user-accessible. `PTE2PA()` shifts the flags away, which is why the lecture's flagless `0x4000000` gives the same address.

The full walk, with every intermediate PTE read from memory, is the [worked translation in Chapter 3](book/ch03-page-tables.md#worked-translation-uart0-through-the-measured-kernel-tree).

> [!NOTE]
> The lecture notes that the page-directory pages came from `kalloc()` in sequence "due to the way `kinit()` worked". In this build they count **down** from `0x87fff000`, because `kfree()` pushes onto the head of a list that `freerange()` filled in ascending order; [Chapter 3](book/ch03-page-tables.md#kvminit-and-kvminithart-building-then-enabling) explains the order.

## QEMU `info mem`: the whole kernel page table

**`info mem` prints the table that the current hart's `satp` names, so it shows the kernel table or a user table depending on where the hart stopped.** The monitor is reached with `Ctrl-a c`, as [the debugging guide](09-debugging-xv6.md#inspect-the-machine-through-the-qemu-monitor) explains. To stop at a known point instead, run it through GDB:

```text
$ make CPUS=1 qemu-gdb                   # terminal 1
$ gdb-multiarch -x .gdbinit kernel/kernel  # terminal 2
(gdb) break kvminithart
(gdb) continue
(gdb) finish                             # satp now holds the kernel table
(gdb) monitor info mem
```

Measured excerpt for the kernel table, with the 64 MiB of PLIC rows and most RAM rows left out:

```text
vaddr            paddr            size             attr
---------------- ---------------- ---------------- -------
000000000c000000 000000000c000000 0000000000200000 rw-----
0000000010000000 0000000010000000 0000000000002000 rw-----
0000000080000000 0000000080000000 0000000000001000 r-x--a-
0000000080001000 0000000080001000 0000000000006000 r-x----
0000000080007000 0000000080007000 0000000000017000 rw-----
0000000080200000 0000000080200000 0000000000200000 rw-----
0000003fffffb000 0000000087f98000 0000000000001000 rw-----
0000003fffffd000 0000000087f99000 0000000000001000 rw-----
0000003ffffff000 0000000080006000 0000000000001000 r-x----
```

| What the lecture says to note        | Where it shows in the output                                                                                         |
| ------------------------------------ | -------------------------------------------------------------------------------------------------------------------- |
| **UART**                             | `0x10000000`, size `0x2000`: UART0 and the virtio disk merged into one row because they are adjacent with equal attributes. |
| **RAM, direct-mapped**               | `vaddr` equals `paddr` from `0x80000000`; text is `r-x`, everything from `etext` (`0x80007000`) is `rw-`.             |
| **Trampoline at the very top**       | `0x3ffffff000` maps to `0x80006000`, a page that also appears in the identity-mapped text.                            |
| **Kernel stacks**                    | 64 one-page rows every `0x2000` below the trampoline; the skipped pages are the unmapped guards.                       |

`info mem` merges runs of pages with identical attributes, so a `0x200000` row is **not** a superpage: `kvmmake()` maps every page at level 0. The `a` on the first text page is the accessed bit, which QEMU set when the hart fetched from it after paging came on.

![Two tall columns, kernel virtual on the left and physical on the right, joined by dotted lines](book/fig/xv6_layout.svg)

_“On the left, xv6's kernel virtual address space. RWX refer to PTE read, write, and execute permissions. On the right, the RISC-V physical address space that xv6 expects to see.” — [book figure](book/fig/README.md), `mem.tex` `fig:xv6_layout`. The left column stacks devices, kernel text, kernel data, and free memory at their physical addresses, with the trampoline and guard-separated kernel stacks at the top. For this lecture, every band on the left is one or more rows of the `info mem` output above, and the dotted lines are the rows whose `vaddr` equals `paddr`. The drawing shows two kernel stacks; `NPROC` gives this tree 64, or 10 under `LAB_FS`._

## Lecture 4 questions answered from this tree

### Could the kernel run with paging off?

**It already does, briefly, at every boot.** `start()` in `kernel/start.c` writes `0` to `satp`, which is Bare mode, and `main()` runs `kinit()` and `kvminit()` with physical addresses before `kvminithart()` turns paging on. xv6 keeps paging on afterwards for the lecture's two reasons:

- **Crossing to and from user code:** the trampoline must stay mapped at the same address while `uservec` and `userret` swap `satp`.
- **Catching kernel bugs:** text is mapped without `W`, and data without `X`, as the `info mem` rows show.

### TLB questions: full flushes, global pages, and ASIDs

| Lecture question                                        | Answer in this tree                                                                                                                                                                       |
| ------------------------------------------------------- | ----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| **Why flush the whole TLB on user/kernel transitions?** | `MAKE_SATP()` leaves the ASID at `0`, so TLB entries are not tagged by address space. After `satp` changes, a cached entry for the same virtual address would belong to the other tree.  |
| **What page could use `PTE_G`?**                        | The trampoline: it has the same virtual and physical address (`0x3ffffff000` to `0x80006000`) in the kernel table and in every user table measured. xv6 sets `G` nowhere.                |
| **What would ASIDs buy?**                               | A `satp` write could keep other address spaces' entries, and `sfence.vma` could flush one ASID. xv6 uses neither feature.                                                                 |
| **Superpages?**                                         | 2 MiB leaves at level 1, or 1 GiB at level 2. The base kernel has none; the pgtbl lab adds `SUPERPGSIZE` and `PTE_LEAF()`.                                                                |

Where the flushes happen is listed in [every `satp` write](book/ch03-page-tables.md#switching-page-tables-every-satp-write).

### Is the address in `satp` virtual or physical?

**Physical, as the lecture's question expects.** The MMU must find the root before any translation exists. The measured kernel value `0x8000000000087fff` decodes to mode 8 and root page `0x87fff000`; the [`satp` section](book/ch03-page-tables.md#satp-paging-mode-and-root-page-number) shows the calculation.

## Lecture 4 differences from this tree

| Lecture 4 says                                                                 | This tree                                                                                                                                                         |
| ------------------------------------------------------------------------------ | ----------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| **Fault message `usertrap(): unexpected scause ... pid=... sepc=... stval=...`** | `usertrap()` in `kernel/trap.c` prints two lines: `scause` and `pid` first, then `sepc` and `stval`.                                                            |
| **Zeroed heap memory is not allocated until accessed**                         | True only for `sbrklazy()`; `sbrk()` allocates eagerly. See the [Chapter 3 divergences](book/ch03-page-tables.md#divergences).                                   |
| **"Let's `vmprint()` the resulting page table"**                               | `vmprint()` is an empty stub compiled only under `LAB_PGTBL`, `SOL_MMAP`, or `SOL_COW`; this checkout's `conf/lab.mk` selects `LAB=syscall`, so the demo needs the pgtbl lab and your code. |
| **The UART0 leaf PTE is shown as `0x4000000`**                                 | The measured PTE is `0x4000007`; the low `7` is `V R W`.                                                                                                          |
| **xv6 assumes 128 MB of RAM**                                                  | Same: `PHYSTOP` is `KERNBASE + 128 * 1024 * 1024`, and the Makefile passes `-m 128M`.                                                                            |
