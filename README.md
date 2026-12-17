# CS330: Operating Systems (2026 Odd Semester)

This repository contains the complete coursework, practice labs, assignments, revision exercises, lab examinations, and **xv6** kernel modifications completed for **CS330 (Operating Systems)** at the Indian Institute of Technology Kanpur during the 2026 Odd Semester.

## Repository Overview

The repository is organized chronologically across the semester, progressing from UNIX process management and inter-process communication to CPU scheduling, POSIX multithreading, synchronization primitives, file I/O benchmarking, and x86 kernel engineering in **xv6**.

### Key Technical Highlights

* **Process Lifecycle & UNIX IPC:** Process creation (`fork`), execution (`execvp`), process trees, unidirectional/chained pipes, and `dup2`-based command pipelines (`cat | grep | wc -l`).
* **CPU Scheduling Simulations:** Implementations of **FCFS** (with idle, turnaround, and waiting time tracking), **Round-Robin**, **Lottery**, and **Stride** scheduling (with `stridelen = ln / tickets` and minimum-pass initialization for newly arriving jobs).
* **Concurrency & Synchronization:** POSIX threads (`pthread`), mutexes, condition variables, semaphores, bounded-wait CAS turn-taking, Producer–Consumer, parallel reader/writer aggregations, Dining Philosophers, and hybrid `fork` + `pthread` matrix computations.
* **File I/O & Performance Analysis:** Text vs. binary matrix serialization (`A.mat`, `B.mat`, `C.mat`), semaphore-ordered concurrent file writes, and sequential vs. random `fseek`/`fread` benchmarking.
* **x86 Kernel Engineering (`xv6-public`):** End-to-end kernel system call implementations (`get_year`, `get_ppid`, `memory`, `childmemory`) wired across the trap/syscall interface, process table locking (`ptable.lock`), user-space memory allocator tuning (`umalloc.c`), and custom user utilities.

---

## Directory Structure

### 1. Lab Examinations

| Folder | Source Files | Implemented Solutions |
| :--- | :--- | :--- |
| `230618_fabf5803-6dae-465d-b850-da399aa1d853/230618/` | `q1.c`, `q2.c` | **Exam 1:** Multi-process line sorting using `fork` and `qsort` into PID-named output files (`q1.c`), and a **Stride Scheduler** simulator tracking `stridelen` and `curpass` with minimum-pass initialization for newly arriving jobs (`q2.c`). |
| `230618_a27c4657-304d-4aaa-bb39-2dd8836d4c99 (2)/230618/` | `p1.c`, `p2.c` | **Exam 2:** Multithreaded binary matrix multiplication (`A.mat` $\times$ `B.mat` $\to$ `C.mat`) with semaphore-chained ordered file writes (`p1.c`), and a hybrid `fork` + `pthread` matrix row-sum engine using per-row semaphores and positioned `fseek`/`fwrite` output to `rowsums` (`p2.c`). |

---

### 2. Practice, Assignment & Revision Labs

| Date / Module | Folder | Key Files | Focus & Implementation Details |
| :--- | :--- | :--- | :--- |
| **Aug 4** | `230618_230031_Aug4_.../230618_230031_Aug4/` | `1.cpu-print.c`, `2.cpu-print-pid.c`, `disk.c`, `memory.c`, `questions.txt`, `answers.txt` | Introductory OS experiments covering CPU execution, PIDs, memory virtualization, disk I/O, and process monitoring (`top`). |
| **Aug 7** | `54_230618_230719_Aug7_.../` | `pl2.c` | Practice Lab 2 systems programming exercise. |
| **Aug 11** | `Group54_230618_230719_5935f867.../Aug11/` | `disk.c`, `exec_fork.c`, `exec_twochildren.c`, `exec_wc.c`, `fork_for.c`, `fork_tree.c`, `questions.txt` | Process creation patterns, `fork`/`execvp` workflows, multi-child coordination, and process tree construction. |
| **Aug 14** | `Group54_230618_230719_Aug14_.../` | `diskQ2.c`, `part3.c`, `part4.c`, `pipe_child_parent.c` | Parent–child IPC over pipes, descriptor redirection, and structured disk/process exercises. |
| **Aug 21** | `Group54_230618_230719_0f874ff2.../Aug21/` | `assignment1.txt`, `q1.c`, `q2.c`, `q3.c`, `hp.txt`, `example` | **Assignment 1:** Multi-stage UNIX pipelines using `fork`, `execvp`, `pipe`, and `dup2` (including `cat \| grep \| wc -l` style command chaining). |
| **Aug 25** | `Group54_230618_230719_3c8b4010.../Aug25/` | `assignment2.txt`, `fcfs.c`, `pipe_argv.c` | **Assignment 2:** First-Come, First-Served (**FCFS**) CPU scheduler with idle, turnaround, and waiting time tracking, plus argument passing over pipes. |
| **Sep 1** | `Group54_230618_230719_d41a8581.../Sep1/` | `assignment3.txt`, `cpu-sched-lottery.pdf`, `q1.c`, `q2.c`, `uid.c`, `jobs.txt`, `lottery.txt` | **Assignment 3:** **Round-Robin** and **Lottery** CPU scheduling simulations on workload traces, along with user-ID inspection (`uid.c`). |
| **Sep 25** | `Group54_230618_230719_76e0c19a.../Sep25/` | `PL6_questions.txt`, `q1.c`–`q6.c`, `sum.png` | **Practice Lab 6:** POSIX multithreading (`pthread`) exercises covering parallel Fibonacci computation and sum-array vs. mutex synchronization benchmarks. |
| **Sep 29** | `Group54_230618_230719_2238fd31.../Sep29/` | `assignment.txt`, `q1.c`, `q2.c`, `numbers`, `n1`–`n3`, `n3_sorted`, `output` | **Assignment Lab:** Multithreaded parallel `qsort` and merge pipelines on numerical datasets. |
| **Oct 9** | `Group54_230618_230719_5d702a4e.../Oct9/` | `Lecture27.pdf`, `PL8_questions.txt`, `q1.c`, `test.c` | **Practice Lab 8:** Synchronization and concurrency primitives paired with Lecture 27 reference material. |
| **Oct 13** | `Group54_230618_230719_dfe6ff94.../Oct13/` | `Lecture28.pdf`, `PL9_questions.txt`, `p1.c`, `p2.c`, `boundedWait.png` | **Practice Lab 9:** Busy-wait and condition-variable **Producer–Consumer** implementations with bounded-wait CAS turn-taking and thread-ordering analysis. |
| **Oct 16** | `Group54_230618_230719_8dd8edd6.../Oct16/` | `questions.txt`, `p1.c` | **Practice / Revision Lab:** Parallel reader/writer synchronization computing head, tail, and total sums. |
| **Oct 27** | `Group54_230618_230719_7a237d82.../Oct27/` | `A6.txt`, `p1.c`, `input` | **Assignment 6:** Semaphore-based **Dining Philosophers** and multi-thread coordination. |
| **Nov 3** | `Group54_230618_230719_ef458370.../Nov3/` | `A7.txt`, `p1.c`, `p2.c` | **Assignment 7:** Text vs. binary matrix I/O and sequential vs. random `fseek`/`fread` disk access benchmarking. |
| **Group Revision** | `Group54_230618_230719_92bac09d.../Group54_230618_230719/` | `q1.c` | Additional group revision and systems programming exercise. |

---

### 3. xv6 Kernel Engineering & Custom System Calls

Two `xv6-public` kernel trees are included alongside lab documentation (`doc.txt`, `notes.txt`) and reference texts (`Lecture36.pdf`, `book-rev11.pdf`, `xv6-rev11.pdf`):

* **`Group54_230618_230719_b9c0a3c7-.../Nov6/xv6-public-master/`**
  * Implements custom system calls **`get_year()`** (reading the CMOS RTC) and **`get_ppid()`** (retrieving the parent process ID).
  * Wired end-to-end across `syscall.h`, `syscall.c`, `sysproc.c`, `usys.S`, `user.h`, `defs.h`, `proc.c`, and `Makefile`, with accompanying user-space utilities **`getyear.c`** and **`getppid.c`**.

* **`Group54_230618_230719_e7ae1683-.../xv6-public/`**
  * Implements custom system calls **`get_year()`**, **`memory()`**, and **`childmemory()`** (safely aggregating child process memory sizes `p->sz` under `ptable.lock`).
  * Includes user-space allocator customization in **`umalloc.c`** (`nbytes *= 2`) and custom user-space test programs **`getyear.c`** and **`getmem.c`**, integrated across `syscall.h`, `syscall.c`, `sysproc.c`, `usys.S`, `user.h`, `defs.h`, `proc.c`, and `Makefile`.

---

## Tech Stack & Environment

* **Languages:** C, x86 Assembly (`.S`), Perl (xv6 build scripts)
* **OS & Kernel:** Linux / POSIX APIs (`fork`, `execvp`, `pipe`, `dup2`, `pthread`, `semaphore.h`), MIT `xv6-public` (x86)
* **Tooling:** `gcc`, `make`, `gdb`, `qemu`

## Getting Started

### Compiling Standalone C Labs

Most practice, assignment, and exam programs are standalone C files and compile directly with `gcc`:

```bash
gcc <source_file>.c -o <output_binary>
./<output_binary>
```

For multithreaded and semaphore-based labs (e.g., `Sep25`, `Sep29`, `Oct13`, `Oct16`, `Oct27`, and Exam 2), link with `-pthread`:

```bash
gcc <source_file>.c -pthread -o <output_binary>
./<output_binary>
```

### Building & Running xv6

Navigate into either `xv6-public` directory and launch with `make`:

```bash
cd <path-to-xv6-directory>
make
make qemu-nox
```

## Course Reference

* **Course:** CS330 — Operating Systems
* **Term:** 2026 Odd Semester
* **Institute:** Indian Institute of Technology Kanpur
* **Collaborators:** Group 54 (`230618`, `230719`)
