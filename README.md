# Santa Claus Synchronization Problem

An implementation of the classic **Santa Claus Problem** (introduced by John Trono in 1994) for the **IOS (Operating Systems)** course at **VUT FIT**. This project addresses complex concurrency and synchronization challenges in a **Linux environment** using **multiprocessing**, **POSIX semaphores**, and **shared memory**.

## Description
The project simulates the synchronization between Santa, his elves, and his reindeer using separate processes. Santa sleeps until he is awakened by either:
1. All reindeer returning from vacation (highest priority).
2. Exactly three elves needing help with toy-making.

The implementation ensures no deadlocks occur, shared memory is correctly protected via semaphores, and resources are cleaned up even if the program terminates unexpectedly.

## File Structure
- `main.c`: Entry point, process coordination, and resource initialization.
- `xmas.c` / `xmas.h`: Logic for Santa, Elf, and Reindeer behaviors.
- `general.c` / `general.h`: Helper functions for process creation, argument parsing, and cleanup.
- `common.h`: Shared constants, semaphores names, and data structures.
- `Makefile`: Script for compiling the project.

## Requirements
- GCC compiler
- POSIX-compliant operating system (Linux/Unix)
- `pthread` library (for semaphores)

## Compilation
To compile the project, simply run:
```bash
make
```
This will generate an executable named `main`.


## Usage
The program accepts 4 integer arguments:
```bash
./main NE NR TE TR
```
- NE: Number of elves (0 < NE < 1000)
- NR: Number of reindeer (0 < NR < 20)
- TE: Maximum time in milliseconds an elf works alone (0 <= TE <= 1000)
- TR: Maximum time in milliseconds a reindeer takes to return from vacation (0 <= TR <= 1000)

### Example:
Run the simulation with 10 elves with 50 ms work time and 9 reindeer with 100 ms return time:
```bash
./main 10 9 50 100
```

### Output
The program logs all actions to a file named logs.out (by default). Each line is prefixed with a unique message index for easy debugging and sequence verification.

Example output:
```
$ ./main 4 3 50 60 ; cat logs.out
1: Santa: going to sleep
2: Elf 3: started
3: Elf 4: started
4: RD 1: started
5: Elf 2: started
6: RD 2: started
7: Elf 1: started
8: RD 3: started
9: Elf 3: need help
10: Elf 2: need help
11: RD 2: return home
12: Elf 1: need help
13: Santa: helping elves
14: Elf 3: get help
15: Elf 2: get help
16: Elf 1: get help
17: Santa: going to sleep
18: Elf 4: need help
19: RD 1: return home
20: RD 3: return home
21: Santa: closing workshop
22: Elf 4: taking holidays
23: RD 1: get hitched
24: RD 2: get hitched
25: RD 3: get hitched
26: Santa: Christmas started
27: Elf 3: need help
28: Elf 3: taking holidays
29: Elf 1: need help
30: Elf 1: taking holidays
31: Elf 2: need help
32: Elf 2: taking holidays

```

### Author
David Kedra (xkedra00)
