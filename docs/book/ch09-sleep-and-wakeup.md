# Chapter 9: Sleep and Wakeup

---

[toc]

---

> **Theory on loan.** [OSTEP — Condition Variables and Semaphores][ostep] is not written yet, so this note holds the concept itself for now. When that note is written, move the material there and replace this with a theory link — see [00-ostep-concordance.md](00-ostep-concordance.md).

> **Placeholder — not yet written.** Chapter source: `../../../xv6-riscv-book/sleep.tex`. Write it with the shape in [README.md](README.md#how-a-chapter-note-is-written), after checking [00-ostep-concordance.md](00-ostep-concordance.md) for what is already covered.

## What xv6 actually does

The current edition of this chapter has no figure. It teaches the same two-call protocol this tree uses, and the pipe reader is its running example. The gutter marks how long `pi->lock` is held:

```c
piperead(struct pipe *pi, ...) {
  acquire(&pi->lock);              // ┐ holding pi->lock
  while (n > 0 && pi->nread == pi->nwrite && pi->writeopen) {
    ...                            // │ returns -1 if killed(pr)
    sleep_prepare(&pi->nread);     // │ takes p->lock, sets p->chan, drops p->lock
    release(&pi->lock);            // ┘
    sleep();                       //   retakes p->lock; sleeps only if p->chan != 0
    acquire(&pi->lock);
  }
```

_`kernel/pipe.c` `piperead()` and `kernel/proc.c` `sleep_prepare()`, `sleep()`, `wakeup()`. The lost wakeup is closed by a recorded flag rather than by overlapping lock spans: `sleep_prepare()` publishes `p->chan` before `pi->lock` is dropped, `wakeup()` clears `p->chan` under `p->lock`, and `sleep()` re-checks it. A wakeup that arrives in the gap is therefore not missed but **found**, and `sleep()` returns without ever sleeping._

> [!NOTE]
> **Older editions differ.** Before upstream book commit `7270b9a` (2026-08-23), this chapter used `sleep(chan, lk)` and showed a TikZ figure, `fig:overlap`, where `p->lock` is taken before the condition lock is released. A copy of the book built before that date still teaches the overlap; this tree and the current edition both use `sleep_prepare()`.

## Divergences

## Code walked through

## Questions I had

## Lab connection

[ostep]: ../../../operating-system/Condition_Variables_And_Semaphores.md
