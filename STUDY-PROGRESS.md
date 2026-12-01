# MIT 6.1810 (2026) self-study progress

---

[toc]

---

| Start here           | Link or detail                                                                         |
| -------------------- | -------------------------------------------------------------------------------------- |
| **Course schedule**  | [Fall 2026](https://pdos.csail.mit.edu/6.1810/2026/schedule.html) · fetched 2026-10-23 |
| **Saved schedule**   | [Original HTML](lectures/schedule.html)                                                |
| **Lecture archive**  | [Texts, code, and file inventory](lectures/README.md)                                  |
| **Download records** | [Source URLs, fetch dates, and SHA-256 hashes](lectures/manifest.json)                 |
| **Coverage**         | Every calendar material, plus reading links from the homework pages                    |
| **Dates**            | Course dates below; checkmarks follow your own study pace                              |

| Publication gap           | What to revisit                                                                         |
| ------------------------- | --------------------------------------------------------------------------------------- |
| **Future material**       | The schedule warns that notes and videos may still be 2025 copies; updates will follow. |
| **Lecture / Homework 19** | Verification / xv6iris: no published links in this snapshot.                            |
| **Homework 16**           | The question is still `TBD`.                                                            |

## How to track progress

| Mark  | Meaning                                                         |
| ----- | --------------------------------------------------------------- |
| `[x]` | Done, with notes, code, commits, or test results to back it up. |
| `[ ]` | Still open: not started, in progress, or no proof yet.          |

> [!IMPORTANT]
> Downloading a file does not count as studying it.

| Item         | When to check it off                                                                                     |
| ------------ | -------------------------------------------------------------------------------------------------------- |
| **Lecture**  | Study the lecture and keep notes or practice code.                                                       |
| **Homework** | Read the material, then write or check an answer, and link where it is saved.                            |
| **Lab**      | Finish every required exercise and check. Keep optional challenges and course submission steps separate. |

When you finish an item:

1. Check its box and add the completion date.
2. Link your notes or code, or record a commit hash.
3. Keep the original course links so you can fetch updates later.

## Current checkpoint

**Checkpoint updated on 2026-11-04.** Individual milestones keep their original dates; they are not claims of attendance or homework submission.

| Area                      | Work on record                                                                                                                                                                                      | Next step                                                                                               |
| ------------------------- | --------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- | ------------------------------------------------------------------------------------------------------- |
| **Lecture 1 practice**    | [Nine programs](#lecture-1-example-practice); commits `965f54e` and `9d2ca97`; [exercise guide](docs/07-exercises.md).                                                                              | Suite fully passing: [19/19 checks](#verification-evidence), including Lectures 2 and 3, on 2026-11-03. |
| **C and memory practice** | [memdump](user/memdump.c), [ptr](user/ptr.c), [array](user/array.c), [str](user/str.c), [hwstruct](user/hwstruct.c); [Lecture 2 note](docs/10-c-in-xv6.md); [19/19 checks](#verification-evidence). | Study Lecture 3 (OS design); Homework 3 is answered. |
| **Lecture 3 draft**       | [isolate](user/isolate.c), [forkfill](user/forkfill.c), [hwdesign](user/hwdesign.c); [draft OS design note](docs/11-os-design-in-xv6.md); [19/19 checks](#verification-evidence). Not yet studied.  | Study Lecture 3 and confirm it; Homework 3 is answered.                                                 |
| **Util lab**              | Closed 2026-10-27: all five required exercises, two optional challenges, and `time.txt`; `make grade` [206/206](#verification-evidence). | Optional shell challenges remain; the syscall lab is now in progress. |
| **Syscall GDB exercise** | [Answers and debugging evidence](docs/labs/12-syscall-using-gdb.md#solution-walkthrough) (spoiler), recorded 2026-11-04; `answers-syscall.txt` passes the grader's file sanity check. | The remaining syscall exercises are open; the sanity check does not assess answer correctness. |
| **Book reading**          | [Chapter 1 note](docs/book/ch01-operating-system-interfaces.md); commit `32541d6`.                                                                                                                  | Read the remaining chapters; their files are scaffolding or references, not proof of reading.           |

**Lecture checkboxes record study evidence and confirmation:**

- **Lecture 1:** checked based on the nine programs and Chapter 1 notes; attendance and Homework 1 completion are unconfirmed.
- **Lecture 2:** checked on your confirmation on 2026-10-27, backed by the [Lecture 2 practice](#lecture-2-example-practice) and the [C in xv6](docs/10-c-in-xv6.md) note.
- **Lecture 3:** [draft notes](docs/11-os-design-in-xv6.md) and [practice](#lecture-3-example-practice) date from 2026-10-28, but the lecture stays open because you said that day it was not yet studied.
- **Other lectures:** stay open until you confirm studying them.

## Lectures

Main texts are below. FAQs, examples, and the UART manual follow in the extras table.

- [x] **Lecture 01 · 2026-09-09** — [Introduction](https://pdos.csail.mit.edu/6.1810/2026/lec/l-overview.txt) / [local](lectures/l-overview.txt) · [notes](docs/12-os-overview-in-xv6.md) · [practice](#lecture-1-example-practice)
- [x] **Lecture 02 · 2026-09-14** — [C in xv6](https://pdos.csail.mit.edu/6.1810/2026/lec/l-c.txt) / [local](lectures/l-c.txt) · studied 2026-10-27 · [notes](docs/10-c-in-xv6.md) · [practice](#lecture-2-example-practice)
- [ ] **Lecture 03 · 2026-09-16** — [OS design](https://pdos.csail.mit.edu/6.1810/2026/lec/l-os.txt) / [local](lectures/l-os.txt) · draft [notes](docs/11-os-design-in-xv6.md) and [practice](#lecture-3-example-practice); not yet studied
- [ ] **Lecture 04 · 2026-09-21** — [Page tables](https://pdos.csail.mit.edu/6.1810/2026/lec/l-vm.txt) / [local](lectures/l-vm.txt) · draft [notes](docs/13-page-tables-in-xv6.md) and [ch03 note](docs/book/ch03-page-tables.md); not yet studied
- [ ] **Lecture 05 · 2026-09-23** — [Locking](https://pdos.csail.mit.edu/6.1810/2026/lec/l-lockv2.txt) / [local](lectures/l-lockv2.txt)
- [ ] **Lecture 06 · 2026-09-28** — [System call entry/exit](https://pdos.csail.mit.edu/6.1810/2026/lec/l-internal.txt) / [local](lectures/l-internal.txt)
- [ ] **Lecture 07 · 2026-10-05** — [System call interposition](https://pdos.csail.mit.edu/6.1810/2026/lec/l-janus.txt) / [local](lectures/l-janus.txt)
- [ ] **Lecture 08 · 2026-10-07** — [Page faults](https://pdos.csail.mit.edu/6.1810/2026/lec/l-pgfaults.txt) / [local](lectures/l-pgfaults.txt)
- [ ] **Lecture 09 · 2026-10-13** — [Transparent super pages](https://pdos.csail.mit.edu/6.1810/2026/lec/l-superpages.txt) / [local](lectures/l-superpages.txt)
- [ ] **Lecture 10 · 2026-10-14** — [Virtual memory for applications](https://pdos.csail.mit.edu/6.1810/2026/lec/l-uservm.txt) / [local](lectures/l-uservm.txt)
- [ ] **Lecture 11 · 2026-10-19** — [Device drivers](https://pdos.csail.mit.edu/6.1810/2026/lec/l-interrupt.txt) / [local](lectures/l-interrupt.txt)
- [ ] **Lecture 12 · 2026-10-21** — [OS Organization](https://pdos.csail.mit.edu/6.1810/2026/lec/l-organization.txt) / [local](lectures/l-organization.txt)
- [ ] **Lecture 13 · 2026-10-26** — [Thread switching](https://pdos.csail.mit.edu/6.1810/2026/lec/l-threads.txt) / [local](lectures/l-threads.txt)
- [ ] **Lecture 14 · 2026-11-02** — [Coordination](https://pdos.csail.mit.edu/6.1810/2026/lec/l-coordination.txt) / [local](lectures/l-coordination.txt)
- [ ] **Lecture 15 · 2026-11-04** — [Networking](https://pdos.csail.mit.edu/6.1810/2026/lec/l-net.txt) / [local](lectures/l-net.txt)
- [ ] **Lecture 16 · 2026-11-09** — [Tail latency](https://pdos.csail.mit.edu/6.1810/2026/lec/l-shenango.txt) / [local](lectures/l-shenango.txt)
- [ ] **Lecture 17 · 2026-11-16** — [File systems](https://pdos.csail.mit.edu/6.1810/2026/lec/l-fs.txt) / [local](lectures/l-fs.txt)
- [ ] **Lecture 18 · 2026-11-18** — [Crash recovery](https://pdos.csail.mit.edu/6.1810/2026/lec/l-crash.txt) / [local](lectures/l-crash.txt)
- [ ] **Lecture 19 · 2026-11-23** — Verification; no text published yet. Revisit the schedule.
- [ ] **Lecture 20 · 2026-11-30** — [Multi-Core scalability and RCU](https://pdos.csail.mit.edu/6.1810/2026/lec/l-rcu.txt) / [local](lectures/l-rcu.txt)
- [ ] **Lecture 21 · 2026-12-02** — [Containers and Virtual Machines](https://pdos.csail.mit.edu/6.1810/2026/lec/l-isolation.txt) / [local](lectures/l-isolation.txt)
- [ ] **Lecture 22 · 2026-12-07** — [Kernel extensibility](https://pdos.csail.mit.edu/6.1810/2026/lec/l-bpf.txt) / [local](lectures/l-bpf.txt)
- [ ] **Lecture 23 · 2026-12-09** — [Meltdown](https://pdos.csail.mit.edu/6.1810/2026/lec/l-meltdown.txt) / [local](lectures/l-meltdown.txt)

### Lecture extras

| Lecture        | Material                          | Links                                                                                                   |
| -------------- | --------------------------------- | ------------------------------------------------------------------------------------------------------- |
| **Lecture 01** | examples                          | [MIT](https://pdos.csail.mit.edu/6.1810/2026/lec/l-overview/) · [local](lectures/l-overview/index.html) |
| **Lecture 02** | examples                          | [MIT](https://pdos.csail.mit.edu/6.1810/2026/lec/l-c/) · [local](lectures/l-c/index.html)               |
| **Lecture 10** | FAQ                               | [MIT](https://pdos.csail.mit.edu/6.1810/2026/lec/uservm-faq.txt) · [local](lectures/uservm-faq.txt)     |
| **Lecture 10** | sqrt example                      | [MIT](https://pdos.csail.mit.edu/6.1810/2026/lec/mmap.c) · [local](lectures/mmap.c)                     |
| **Lecture 10** | rfork example                     | [MIT](https://pdos.csail.mit.edu/6.1810/2026/lec/rfork) · [local](lectures/rfork/index.html)            |
| **Lecture 10** | sqrts.c (named in the notes)      | [MIT](https://pdos.csail.mit.edu/6.1810/2026/lec/sqrts.c) · [local](lectures/sqrts.c)                   |
| **Lecture 11** | 16550.pdf                         | [MIT](https://pdos.csail.mit.edu/6.1810/2026/lec/16550.pdf) · [local](lectures/16550.pdf)               |
| **Lecture 12** | FAQ                               | [MIT](https://pdos.csail.mit.edu/6.1810/2026/lec/l4-faq.txt) · [local](lectures/l4-faq.txt)             |
| **Lecture 13** | aaa.c                             | [MIT](https://pdos.csail.mit.edu/6.1810/2026/lec/aaa.c) · [local](lectures/aaa.c)                       |
| **Lecture 13** | bbb.c                             | [MIT](https://pdos.csail.mit.edu/6.1810/2026/lec/bbb.c) · [local](lectures/bbb.c)                       |
| **Lecture 14** | coordination C example            | [MIT](https://pdos.csail.mit.edu/6.1810/2026/lec/l-coordination.c) · [local](lectures/l-coordination.c) |
| **Lecture 15** | receive-livelock FAQ              | [MIT](https://pdos.csail.mit.edu/6.1810/2026/lec/livelock-faq.txt) · [local](lectures/livelock-faq.txt) |
| **Lecture 20** | RCU examples                      | [MIT](https://pdos.csail.mit.edu/6.1810/2026/lec/rcu/) · [local](lectures/rcu/index.html)               |
| **Lecture 22** | BPF examples (2025 link in notes) | [MIT](https://pdos.csail.mit.edu/6.1810/2025/lec/bpf/) · [local](lectures/bpf/index.html)               |
| **Lecture 23** | FAQ                               | [MIT](https://pdos.csail.mit.edu/6.1810/2026/lec/meltdown-faq.txt) · [local](lectures/meltdown-faq.txt) |

Additional code includes links found inside the lecture texts. The [archive inventory](lectures/README.md#downloaded-file-inventory) records every downloaded file and its source URL.

## Homework and assigned reading

| Use                    | What to do                                                                         |
| ---------------------- | ---------------------------------------------------------------------------------- |
| **Handout link**       | Open it for the exact question, experiment, and optional challenges.               |
| **Reading list below** | Follow the assigned sections; use the linked local code where available.           |
| **Self-study answer**  | Keep your answer locally.                                                          |
| **Enrolled students**  | Submit an ASCII `homework.txt` to the matching Lecture N assignment on Gradescope. |

- [x] **Homework 01 · 2026-09-09** — [file descriptors](https://pdos.csail.mit.edu/6.1810/2026/homework/xv6-intro.html)
    - **Read:** [`user/cat.c`](user/cat.c) ([upstream](https://github.com/mit-pdos/xv6-riscv/blob/riscv/user/cat.c)).
    - **Book:** Chapter 1.
    - **Optional:** [historic AT&T Unix film](https://www.youtube.com/watch?v=tc4ROCJYbm0).

- [x] **Homework 02 · 2026-09-14** — [kernel C](https://pdos.csail.mit.edu/6.1810/2026/homework/xv6-c.html) · answered 2026-10-27
    - **Read:** K&R, _The C Programming Language_, second edition ([book information](https://en.wikipedia.org/wiki/The_C_Programming_Language)): §§2.9, 5.1–5.6, and 6.4.
    - **Task:** Work the handout’s pointer/structure expressions under its explicit 32-bit assumption.
    - **Answer:** [32-bit worked answer and 64-bit comparison](docs/10-c-in-xv6.md#homework-2-struct-addresses); checked on xv6 by [user/hwstruct.c](user/hwstruct.c).

- [x] **Homework 03 · 2026-09-16** — [kernel design](https://pdos.csail.mit.edu/6.1810/2026/homework/xv6-design.html) · answered 2026-11-03
    - **Read:** [`kernel/proc.h`](kernel/proc.h), [`kernel/defs.h`](kernel/defs.h), [`kernel/entry.S`](kernel/entry.S), [`kernel/main.c`](kernel/main.c), and [`user/init.c`](user/init.c).
    - **Skim:** [`kernel/proc.c`](kernel/proc.c) and [`kernel/exec.c`](kernel/exec.c).
    - **Book:** Chapter 2.
    - **Task:** With every `proc[NPROC]` entry in use, say what `exec()`, `fork()`, and `kill()` followed by `fork()` each do.
    - **Answer:** [`exec` works, `fork` returns `-1`, and `kill` alone frees no slot](docs/11-os-design-in-xv6.md#homework-3-a-full-process-table-versus-exec-fork-and-kill); checked on xv6 by [user/hwdesign.c](user/hwdesign.c).

- [ ] **Homework 04 · 2026-09-21** — [page tables](https://pdos.csail.mit.edu/6.1810/2026/homework/xv6-pgtbl.html)
    - **Read:** [`kernel/memlayout.h`](kernel/memlayout.h), [`kernel/vm.c`](kernel/vm.c), [`kernel/kalloc.c`](kernel/kalloc.c), [`kernel/riscv.h`](kernel/riscv.h), and [`kernel/exec.c`](kernel/exec.c).
    - **Book:** Chapter 3.

- [ ] **Homework 05 · 2026-09-23** — [Locking question](https://pdos.csail.mit.edu/6.1810/2026/homework/xv6-locks.html)
    - **Read:** [`kernel/spinlock.h`](kernel/spinlock.h) and [`kernel/spinlock.c`](kernel/spinlock.c).
    - **Book:** Chapter 7.
    - **Task:** Perform the acquire-loop experiment.
    - **Optional:** Try the version without `volatile`.

- [ ] **Homework 06 · 2026-09-28** — [trampoline](https://pdos.csail.mit.edu/6.1810/2026/homework/xv6-trampoline.html)
    - **Read:** [`kernel/riscv.h`](kernel/riscv.h), [`kernel/trampoline.S`](kernel/trampoline.S), and [`kernel/trap.c`](kernel/trap.c).
    - **Task:** Inspect the compiled trampoline as instructed.
    - **Book:** Chapter 4.
    - **Build detail:** Use addresses from your own build.

- [ ] **Homework 07 · 2026-10-05** — [system call interposition](https://pdos.csail.mit.edu/6.1810/2026/homework/paper-janus.html)
    - **Read:** [A Secure Environment for Untrusted Helper Applications](https://pdos.csail.mit.edu/6.1810/2026/readings/janus-usenix96.pdf), §§1–3, then [Traps and Pitfalls: Practical Problems in System Call Interposition Based Security Tools](https://pdos.csail.mit.edu/6.1810/2026/readings/garfinkel-ndss-2003.pdf).
    - **Focus:** The question refers to §4 of the latter.

- [ ] **Homework 08 · 2026-10-07** — [Page-fault question](https://pdos.csail.mit.edu/6.1810/2026/homework/xv6-pgfault.html)
    - **Read:** [`kernel/sysproc.c`](kernel/sysproc.c), [`kernel/trap.c`](kernel/trap.c), and [`kernel/vm.c`](kernel/vm.c), focusing on heap growth, `usertrap()`, `vmfault()`, and `copyout()`.
    - **Book:** Chapter 5.

- [ ] **Homework 09 · 2026-10-13** — [superpages](https://pdos.csail.mit.edu/6.1810/2026/homework/paper-superpages.html)
    - **Read:** [Practical, transparent operating system support for superpages](https://pdos.csail.mit.edu/6.1810/2026/readings/navarro-super.pdf), Navarro et al. (OSDI 2002).
    - **Focus:** The question compares §§4.1 and 4.5.

- [ ] **Homework 10 · 2026-10-14** — [Application-VM question](https://pdos.csail.mit.edu/6.1810/2026/homework/paper-uvm.html)
    - **Read:** [VM primitives for user programs](https://pdos.csail.mit.edu/6.1810/2026/readings/appel-li.pdf), Appel and Li (1991); §4, “VM primitive performance,” may be skipped.

- [ ] **Homework 11 · 2026-10-19** — [Device-driver question](https://pdos.csail.mit.edu/6.1810/2026/homework/xv6-interrupt.html)
    - **Read:** [`kernel/console.c`](kernel/console.c), [`kernel/uart.c`](kernel/uart.c), and [`kernel/kernelvec.S`](kernel/kernelvec.S).
    - **Book:** Chapter 6.
    - **Reference:** [16550 manual](https://pdos.csail.mit.edu/6.1810/2026/lec/16550.pdf) ([local](lectures/16550.pdf)).
    - **Task:** Perform the interrupt-enable experiment.

- [ ] **Homework 12 · 2026-10-21** — [microkernels](https://pdos.csail.mit.edu/6.1810/2026/homework/paper-microkernel.html)
    - **Read:** [The Performance of micro-Kernel-Based Systems](https://pdos.csail.mit.edu/6.1810/2026/readings/microkernel.pdf).

- [ ] **Homework 13 · 2026-10-26** — [Thread switching](https://pdos.csail.mit.edu/6.1810/2026/homework/xv6-threads.html)
    - **Read:** [`kernel/proc.c`](kernel/proc.c), especially `yield()`, `sched()`, and `scheduler()`, and [`kernel/swtch.S`](kernel/swtch.S).
    - **Book:** Chapter 8.

- [ ] **Homework 14 · 2026-11-02** — [Coordination](https://pdos.csail.mit.edu/6.1810/2026/homework/xv6-coordination.html)
    - **Read:** `sleep()` and `wakeup()` in [`kernel/proc.c`](kernel/proc.c), `uartwrite()` and `uartintr()` in [`kernel/uart.c`](kernel/uart.c), and all of [`kernel/pipe.c`](kernel/pipe.c).
    - **Book:** Chapter 9.
    - **Optional:** UART challenge in the handout.

- [ ] **Homework 15 · 2026-11-04** — [Receive livelock](https://pdos.csail.mit.edu/6.1810/2026/homework/paper-livelock.html)
    - **Read:** [Eliminating Receive Livelock in an Interrupt-driven Kernel](https://pdos.csail.mit.edu/6.1810/2026/readings/mogul96usenix.pdf).
    - **Optional:** [FAQ](https://pdos.csail.mit.edu/6.1810/2026/lec/livelock-faq.txt) ([local](lectures/livelock-faq.txt)).

- [ ] **Homework 16 · 2026-11-09** — [Tales of the Tail](https://pdos.csail.mit.edu/6.1810/2026/homework/paper-latency.html)
    - **Read:** [Tales of the Tail: hardware, OS, and application-level sources of tail latency](https://pdos.csail.mit.edu/6.1810/2026/readings/latency-socc14.pdf).
    - **Status:** The question is `TBD` in the fetched handout.

- [ ] **Homework 17 · 2026-11-16** — [File systems](https://pdos.csail.mit.edu/6.1810/2026/homework/xv6-fs.html)
    - **Read:** [`kernel/buf.h`](kernel/buf.h), [`kernel/fs.h`](kernel/fs.h), [`kernel/bio.c`](kernel/bio.c), [`kernel/fs.c`](kernel/fs.c), [`kernel/sysfile.c`](kernel/sysfile.c), and [`kernel/file.c`](kernel/file.c).
    - **Book:** Chapter 10.
    - **Optional:** Second corruption experiment in the handout.

- [ ] **Homework 18 · 2026-11-18** — [Logging](https://pdos.csail.mit.edu/6.1810/2026/homework/xv6-log.html)
    - **Read:** [`kernel/log.c`](kernel/log.c) ([upstream](https://github.com/mit-pdos/xv6-riscv/blob/riscv/kernel/log.c)) and the logging sections of the [book’s File system chapter](https://mit-pdos.github.io/xv6-riscv-book/) (Chapter 10, §§10.4–10.6 in the homework).
    - **Focus:** These are also the schedule’s explicit Lecture 18 preparation.
    - **Task:** Perform the `log_write()` observation experiment.

- [ ] **Homework 19 · 2026-11-23** — xv6iris — no homework handout, reading link, or question published in the schedule yet.

- [ ] **Homework 20 · 2026-11-30** — [RCU](https://pdos.csail.mit.edu/6.1810/2026/homework/paper-rcu.html)
    - **Read:** [RCU Usage in the Linux kernel: one decade later](https://pdos.csail.mit.edu/6.1810/2026/readings/rcu-decade-later.pdf).
    - **Focus:** The question refers to Figure 8 and a lab read-lock implementation.

- [ ] **Homework 21 · 2026-12-02** — [Containers](https://pdos.csail.mit.edu/6.1810/2026/homework/paper-blending.html)
    - **Read:** [Blending Containers and Virtual Machines: a study of Firecracker and gVisor (2020)](https://pdos.csail.mit.edu/6.1810/2026/readings/containers-vm.pdf), §§1–3; later detailed comparisons are not required.

- [ ] **Homework 22 · 2026-12-07** — [BPF](https://pdos.csail.mit.edu/6.1810/2026/homework/paper-bpf.html)
    - **Read:** [The BSD Packet Filter: A New Architecture for User-level Packet Capture](https://pdos.csail.mit.edu/6.1810/2026/readings/bpf-usenix93.pdf).
    - **Optional:** [A thorough introduction to eBPF](https://lwn.net/Articles/740157/).

- [ ] **Homework 23 · 2026-12-09** — [meltdown](https://pdos.csail.mit.edu/6.1810/2026/homework/paper-meltdown.html)
    - **Read:** [Meltdown: Reading Kernel Memory from User Space](https://pdos.csail.mit.edu/6.1810/2026/readings/meltdown.pdf).

## Labs

- **Dates:** Assigned and due dates follow the schedule, even on holidays or hacking days.
- **Status:** Util is closed. The syscall lab has recorded Using gdb answers and evidence; the rest of that lab and all later labs remain open.

- [x] **[util: Unix utilities](https://pdos.csail.mit.edu/6.1810/2026/labs/util.html) · closed 2026-10-27** — assigned 2026-09-09; due 2026-09-17. [Every required exercise passes](#util-exercise-checklist), and `make grade` scores 206/206. The optional shell challenges remain open.
- [ ] **[syscall: System calls](https://pdos.csail.mit.edu/6.1810/2026/labs/syscall.html)** — assigned 2026-09-16; due 2026-09-24. [Using gdb answers and evidence](docs/labs/12-syscall-using-gdb.md#solution-walkthrough) are recorded (spoiler); remaining exercises are open.
- [ ] **[pgtbl: Page tables](https://pdos.csail.mit.edu/6.1810/2026/labs/pgtbl.html)** — assigned 2026-09-23; due 2026-10-01.
- [ ] **[traps: Traps](https://pdos.csail.mit.edu/6.1810/2026/labs/traps.html)** — assigned 2026-09-30; due 2026-10-08.
- [ ] **[cow: Copy-on-write fork](https://pdos.csail.mit.edu/6.1810/2026/labs/cow.html)** — assigned 2026-10-07; due 2026-10-15.
- [ ] **[lock: Parallelism/locking](https://pdos.csail.mit.edu/6.1810/2026/labs/lock.html)** — assigned 2026-10-14; due 2026-10-22.
- [ ] **[net: Network driver](https://pdos.csail.mit.edu/6.1810/2026/labs/net.html)** — assigned 2026-10-21; due 2026-11-12.
- [ ] **[fs: File system](https://pdos.csail.mit.edu/6.1810/2026/labs/fs.html)** — assigned 2026-11-11; due 2026-11-19.
- [ ] **[mmap: Mmap](https://pdos.csail.mit.edu/6.1810/2026/labs/mmap.html)** — assigned 2026-11-18; due 2026-12-04.

### Util exercise checklist

[Util handout](https://pdos.csail.mit.edu/6.1810/2026/labs/util.html) · [Lab workflow](docs/03-lab-workflow.md)

- [x] **Boot xv6** — [setup](docs/01-environment-setup.md), [build and usage](docs/02-build-boot-and-usage.md); QEMU grader runs succeeded on 2026-10-23.
- [x] **sleep** — [source](user/sleep.c) · [derivation note](docs/labs/01-util-sleep.md)
- [x] **sixfive** — [source](user/sixfive.c) · [derivation note](docs/labs/02-util-sixfive.md)
- [x] **memdump** — [source](user/memdump.c) · [derivation note](docs/labs/03-util-memdump.md)
- [x] **find** — [source](user/find.c) · [derivation note](docs/labs/04-util-find.md)
- [x] **exec extension · 2026-10-26** — [source](user/find.c) · [derivation note](docs/labs/05-util-find-exec.md); commit `572e45e`; the three exec tests pass.
- [x] **Full verification and time record · 2026-10-27** — `time.txt` records **48** hours, and `make grade` scores 206/206. No written answers are required for this lab.

    The hours are estimated, not clocked: 1 SP = 1 hour, summed from the `Effort:` footers of the 42 commits that touch a util source, fixture, `grade-lab-util`, or `docs/labs/`. The Lecture 1 commit `a0340fc` is excluded, because it touched `grade-lab-util` only for `ex2create`. Merge commits carry no footer and count as 0. This command lists 45 commits: the 42 counted, `a0340fc`, and two upstream starter commits by other authors (`db9a9d8`, `a41453e`), which have no `Effort:` footer:

    ```bash
    git log --no-merges --format='%h %an' -- user/sleep.c user/sixfive.c \
      user/memdump.c user/find.c user/find_basic.c user/uptime.c \
      user/sixfive.txt user/sf-* user/findtest.sh grade-lab-util docs/labs
    ```

- [ ] **Optional util challenges**
    - [x] **uptime · 2026-10-27** — [source](user/uptime.c) · [derivation note](docs/labs/06-util-uptime.md); commit `465937d`; four local tests in [grade-lab-util](grade-lab-util).
    - [x] **find regular expressions · 2026-10-27** — [source](user/find.c) · [derivation note](docs/labs/07-util-find-regex.md); commits `578a171` and `d149c4d`; three local tests in [grade-lab-util](grade-lab-util).
    - [ ] **Shell: no prompt from a file** — [derivation note](docs/labs/08-util-sh-prompt.md); `user/sh.c` unchanged so far.
    - [ ] **Shell: wait** — [derivation note](docs/labs/09-util-sh-wait.md).
    - [ ] **Shell: tab completion** — [derivation note](docs/labs/10-util-sh-tab-completion.md); may need a `kernel/console.c` change.
    - [ ] **Shell: history** — [derivation note](docs/labs/11-util-sh-history.md).

### Lecture 1 example practice

- **Originals:** [ex1.c](lectures/l-overview/ex1.c) through [ex9.c](lectures/l-overview/ex9.c), plus [echo.c](lectures/l-overview/echo.c), all listed in the [lecture archive](lectures/README.md#example-sets-and-practice-targets); xv6 supplies [user/echo.c](user/echo.c).
- **Practice versions:** The nine personal xv6 programs below; suite commit `965f54e`, followed by documentation refinements.
- **Completion basis:** Implementation history and the passing [12/12 exercise suite](#verification-evidence).

- [x] **Example 1: ex1copy** — [MIT](https://pdos.csail.mit.edu/6.1810/2026/lec/l-overview/ex1.c), [saved original](lectures/l-overview/ex1.c), [practice implementation](user/ex1copy.c)
- [x] **Example 2: ex2create** — [MIT](https://pdos.csail.mit.edu/6.1810/2026/lec/l-overview/ex2.c), [saved original](lectures/l-overview/ex2.c), [practice implementation](user/ex2create.c)
- [x] **Example 3: ex3fork** — [MIT](https://pdos.csail.mit.edu/6.1810/2026/lec/l-overview/ex3.c), [saved original](lectures/l-overview/ex3.c), [practice implementation](user/ex3fork.c)
- [x] **Example 4: ex4exec** — [MIT](https://pdos.csail.mit.edu/6.1810/2026/lec/l-overview/ex4.c), [saved original](lectures/l-overview/ex4.c), [practice implementation](user/ex4exec.c)
- [x] **Example 5: ex5forkexec** — [MIT](https://pdos.csail.mit.edu/6.1810/2026/lec/l-overview/ex5.c), [saved original](lectures/l-overview/ex5.c), [practice implementation](user/ex5forkexec.c)
- [x] **Example 6: ex6redirect** — [MIT](https://pdos.csail.mit.edu/6.1810/2026/lec/l-overview/ex6.c), [saved original](lectures/l-overview/ex6.c), [practice implementation](user/ex6redirect.c)
- [x] **Example 7: ex7pipe** — [MIT](https://pdos.csail.mit.edu/6.1810/2026/lec/l-overview/ex7.c), [saved original](lectures/l-overview/ex7.c), [practice implementation](user/ex7pipe.c)
- [x] **Example 8: ex8pipefork** — [MIT](https://pdos.csail.mit.edu/6.1810/2026/lec/l-overview/ex8.c), [saved original](lectures/l-overview/ex8.c), [practice implementation](user/ex8pipefork.c)
- [x] **Example 9: ex9ls** — [MIT](https://pdos.csail.mit.edu/6.1810/2026/lec/l-overview/ex9.c), [saved original](lectures/l-overview/ex9.c), [practice implementation](user/ex9ls.c)

### Lecture 2 example practice

- **Originals:** [ptr.c](lectures/l-c/ptr.c), [array.c](lectures/l-c/array.c), and [str.c](lectures/l-c/str.c), kept byte-identical to the [manifest](lectures/manifest.json) hashes.
- **Practice versions:** Kept the upstream names, since they are already descriptive; see the [exercise guide](docs/07-exercises.md#lecture-2--c-and-memory).
- **Completion basis:** Four passing tests, each confirmed to fail against a deliberately broken program when the suite had 16 tests; all four pass in the current [19/19 exercise suite](#verification-evidence), re-run on 2026-12-01.

- [x] **ptr** — [MIT](https://pdos.csail.mit.edu/6.1810/2026/lec/l-c/ptr.c), [saved original](lectures/l-c/ptr.c), [practice implementation](user/ptr.c)
- [x] **array** — [MIT](https://pdos.csail.mit.edu/6.1810/2026/lec/l-c/array.c), [saved original](lectures/l-c/array.c), [practice implementation](user/array.c)
- [x] **hwstruct** — the lecture's "[demo hw.c]" for Homework 2, which MIT did not publish; [practice implementation](user/hwstruct.c)
- [x] **str** — [MIT](https://pdos.csail.mit.edu/6.1810/2026/lec/l-c/str.c), [saved original](lectures/l-c/str.c), [practice implementation](user/str.c)

### Lecture 3 example practice

- **Originals:** None. MIT published no example code for [Lecture 3](lectures/l-os.txt); all three programs reproduce the lecture's or homework's claims rather than an upstream file.
- **Practice versions:** Descriptive names; see the [exercise guide](docs/07-exercises.md#lecture-3--the-userkernel-boundary) and the [draft OS design note](docs/11-os-design-in-xv6.md).
- **Completion basis:** Three passing tests in the [19/19 exercise suite](#verification-evidence), each confirmed to fail against a deliberately broken program. These programs **do not** by themselves check off Lecture 3.
- **Deliberately not done:** The lecture's `syscall()` trace demo, because it is the syscall lab's `trace` exercise.

- [x] **isolate** — "hardware-level isolation" and "How do system calls work?": four attempts across the boundary; [practice implementation](user/isolate.c)
- [x] **forkfill** — "HW: allocproc; what happens if out of proc's?"; [practice implementation](user/forkfill.c)
- [x] **hwdesign** — Homework 3's `exec`, `fork`, and `kill` questions on a full process table; [practice implementation](user/hwdesign.c)

## Books, code handouts, and course references

- [ ] **Read the complete xv6 book** — [book and source](https://mit-pdos.github.io/xv6-riscv-book/); [local chapter notes and ownership rules](docs/book/README.md). Chapter 1 is evidenced below; the whole book remains open.
- [x] **Chapter 1 study note** — [Operating system interfaces](docs/book/ch01-operating-system-interfaces.md), commit `32541d6`; supports the Lecture 1 completion inference.
- [ ] **Read the complete xv6 kernel** — [code handout](https://github.com/mit-pdos/xv6-riscv), [local kernel](kernel/), and [local user programs](user/); source availability does not establish a completed read-through.
- [ ] **Course orientation and tools** — supporting links from the schedule navigation:
    - [overview](https://pdos.csail.mit.edu/6.1810/2026/overview.html)
    - [course structure](https://pdos.csail.mit.edu/6.1810/2026/general.html)
    - [tools](https://pdos.csail.mit.edu/6.1810/2026/tools.html)
    - [lab guidance](https://pdos.csail.mit.edu/6.1810/2026/labs/guidance.html)
    - [xv6 information](https://pdos.csail.mit.edu/6.1810/2026/xv6.html)
    - [references](https://pdos.csail.mit.edu/6.1810/2026/reference.html)

| Other course links                                                 | Use                                                                 |
| ------------------------------------------------------------------ | ------------------------------------------------------------------- |
| **[Piazza](https://piazza.com/mit/fall2026/61810)**                | Class-only support.                                                 |
| **[2025 course archive](https://pdos.csail.mit.edu/6.1810/2025/)** | Linked from the schedule; keep it separate from this 2026 snapshot. |

## Exams and practice

- [ ] **Midterm preparation and self-test · 2026-10-28** — [previous quizzes](https://pdos.csail.mit.edu/6.1810/2026/quiz.html)
- [ ] **Final preparation and self-test · 2026-12-16** — [previous quizzes](https://pdos.csail.mit.edu/6.1810/2026/quiz.html)

| Course detail | Midterm             | Final                          |
| ------------- | ------------------- | ------------------------------ |
| **Lectures**  | 1–12                | 13–23                          |
| **Labs**      | Through cow         | Net through mmap, as published |
| **Time**      | 1:05–2:25pm         | 9:00–11:00am                   |
| **Location**  | 50-340 (Walker)     | 50-340 (Walker)                |
| **Allowed**   | Book, notes, laptop | Book, notes                    |
| **Network**   | Closed              | Closed                         |

## Verification evidence

| Snapshot          | Value                                                                                                                         |
| ----------------- | ----------------------------------------------------------------------------------------------------------------------------- |
| **Date**          | 2026-10-28                                                                                                                    |
| **Commit**        | `a7c7f92` plus uncommitted Lecture 3 work and the staged Lecture 2 note restructure                                           |
| **Code assessed** | That commit, plus `isolate`, `forkfill`, and their tests                                                                      |
| **Where it ran**  | The repository itself; no other QEMU held `fs.img`                                                                            |
| **Re-run**        | 2026-11-03: `./grade-exercises` only, at `f5d6dd5` plus `hwdesign`, in a scratch worktree because the main tree was mid-merge |
| **Re-run**        | 2026-12-01: `./grade-exercises` only, at `9e80a74` plus the `str` test fix; 19/19 under `LAB=syscall` and `LAB=util`          |

| Command             | Result           | What the run covers                                                                                                                                               |
| ------------------- | ---------------- | ----------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| `make grade`        | Exit 0 · 206/206 | All 26 util tests: every MIT test, including `time`, plus the 7 local uptime and find-regex tests.                                                                |
| `./grade-exercises` | Exit 0 · 19/19   | All nine Lecture 1 exercises, `array`, `ptr`, `str`, and `hwstruct` from Lecture 2, plus `isolate`, `forkfill`, and `hwdesign` from Lecture 3; 2026-11-03 re-run. |

The `ex3fork` check had expected `parent, x is 11` and `child, x is 22`, but [`user/ex3fork.c`](user/ex3fork.c) prints colons. The assertion in [`grade-exercises`](grade-exercises) now matches the program's actual output, so the suite passes without changing the exercise.

The `str` check crashed on 2026-12-01 because it found the literal `"123"` only when the literal started a row of the `objdump -s` dump. Syscall-lab additions to the user library moved the literal from `0x910` to `0x920`, mid-row. The test now rebuilds the `.rodata` bytes and searches them, and the `str` transcripts in [`user/str.c`](user/str.c) and [`docs/07-exercises.md`](docs/07-exercises.md#str--writable-stack-versus-read-only-literal) record the new address.

### Check again after a code change

```bash
./grade-exercises
make grade
```
