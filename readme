# Lab 6 - CPU Scheduling Policies

## Compile
    make

## Run
    ./lab6 < testcases/01a-input.txt
    cat testcases/01a-input.txt | ./lab6

Input: line 1 `trace` or `stats`; line 2 policies (1 FCFS, 2-q RR, 3 SPN, 4 SRT, 5 HRRN,
6 FB-1, 7 FB-2i, 8-q Aging); line 3 last instant; line 4 number of processes; then one process per line.

## Test
    make test            # runs every case in testcases/ and prints a score per policy list
    make test V=1        # also lists the failing cases
    make diff ID=07a     # shows expected (<) vs yours (>) for one case

## Files
common.h (shared types), main.cpp (input/output), scheduler.cpp (policy dispatch),
fcfs.cpp rr.cpp spn.cpp srt.cpp hrrn.cpp fb.cpp aging.cpp (one algorithm each)