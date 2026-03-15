[![Language: C](https://img.shields.io/badge/language-C-00599C.svg)](https://en.wikipedia.org/wiki/C_(programming_language))
[![Build: passing](https://img.shields.io/badge/build-passing-brightgreen.svg)](#building-and-running)
[![License: MIT](https://img.shields.io/badge/license-MIT-yellow.svg)](./LICENSE)

# XINU Kernel Profiler

`XINU Kernel Profiler` is a kernel-level tracing and inspection utility built on top of the XINU execution model. The design is intentionally lightweight: it instruments selected syscall entry points, records per-process invocation counts and timing, and exposes stack-state introspection primitives that are useful when debugging scheduler behavior, IPC paths, and sleep/wakeup interactions.

The tracing model is inspired by tools such as LTTng: keep the data path small, measure inside the kernel, and emit summaries that are useful during low-level debugging without requiring a large runtime or post-processing pipeline.

## Core Features & OS Concepts

- Traces 27 kernel syscalls with per-process call counts and average execution time.
- Uses the kernel millisecond counter (`ctr1000`) to timestamp syscall activity with minimal instrumentation overhead.
- Supports dynamic process stack inspection with `printprocstks(priority)` to report live stack metadata for runnable tasks above a priority threshold.
- Supports frame-chain stack walking with `stacktrace(pid)` to inspect saved return addresses and frame pointers.
- Demonstrates direct stack pointer and frame pointer capture for the currently running process via inline assembly.
- Keeps profiling state in fixed kernel tables, making the profiler deterministic and allocator-free at runtime.

## Architecture

The profiler is split across three simple layers:

1. Instrumented syscall wrappers in [`sys/`](./sys) increment counters and accumulate elapsed time when tracing is enabled.
2. Shared profiling state is declared in [`h/profiler.h`](./h/profiler.h) and implemented in [`sys/printsyscallsummary.c`](./sys/printsyscallsummary.c).
3. Stack inspection paths in [`sys/printprocstks.c`](./sys/printprocstks.c) and [`sys/stacktrace.c`](./sys/stacktrace.c) read saved process context and walk frame data directly from kernel memory.

Operationally, tracing is gated by a global `track` flag. `syscallsummary_start()` clears counters and enables accounting. Each instrumented syscall stores entry time, executes its normal kernel path, and then accumulates elapsed time on exit. `printsyscallsummary()` emits the aggregated profile by process. Stack inspection uses either the saved `pesp` value from the process table or the live `ESP`/`EBP` registers for the currently executing task.

## Building and Running

Prerequisites:

- `gcc` with 32-bit output support
- `binutils`
- `qemu-system-i386`
- `gdb`

Build the kernel image:

```sh
cd compile
make
```

Run under QEMU:

```sh
make run
```

Start QEMU in a halted debug state:

```sh
make debug
```

Attach GDB from a second terminal:

```sh
cd compile
gdb ./xinu.elf
```

Then connect to the QEMU stub:

```gdb
target remote :1234
break main
continue
```

## Usage Example

The current demo path in [`sys/main.c`](./sys/main.c) enables tracing, creates a small set of processes, stops tracing, dumps stack metadata, and prints the syscall profile.

Example flow:

```c
syscallsummary_start();
sleep(10);
syscallsummary_stop();
printprocstks(25);
printsyscallsummary();
```

Representative output:

```text
Kernel profiler demo
Process proc X (pid=12)
    priority: 29
    stack base: 0x00123abc
    stack size: 2000
    stack limit: 0x00121abc
    stack pointer: 0x001229f0

System call profile
Process proc X (pid=12)
    sleep      calls=1 avg=10 ms
    resume     calls=1 avg=0 ms
```

## Notes

- The checked-in `compile/ctxsw.o` is the active context switch implementation used by the build.
- [`sys/ctxsw.S`](./sys/ctxsw.S) is kept as a documented placeholder in this tree.
- The profiler is designed for kernel debugging and observability work, not for production-grade event streaming.
