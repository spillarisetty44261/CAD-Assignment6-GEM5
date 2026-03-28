CAD Assignment 6 — Exploring Thread-Level Parallelism Using GEM5
Overview
This repository contains the source code and configuration files for Assignment 6 of the Computer Architecture and Design course at the University of the Cumberlands. The assignment explores Thread-Level Parallelism (TLP) in shared-memory multiprocessor systems using the GEM5 computer architecture simulator.
Author
Sai Sravani Pillarisetty
University of the Cumberlands
Computer Architecture and Design
Professor: Dr. Sean Perryman
Date: March 28, 2026
Repository Contents
FileDescriptiondaxpy.cMulti-threaded Daxpy kernel implemented in C using pthreadshello.cSimple Hello World program used to verify GEM5 setupREADME.mdProject documentation
What is Daxpy?
Daxpy stands for Double-precision A times X Plus Y. It computes the operation y = a * x + y where a is a scalar constant and x and y are vectors of double-precision floating-point numbers. It is a standard benchmark from the BLAS (Basic Linear Algebra Subprograms) library used in scientific computing.
How the Code Works
The daxpy.c program creates 4 threads using POSIX pthreads. Each thread handles a portion of the 1024-element input vectors. The threads run concurrently across multiple CPU cores simulating Thread-Level Parallelism.
GEM5 Simulation Setup

GEM5 Version: 25.1.0.0
ISA: X86
CPU Model: X86MinorCPU
Number of CPUs: 4
Memory Size: 512MB
Caches: Enabled
OS: Ubuntu 22.04 inside Docker on macOS Apple Silicon

How to Compile
bashx86_64-linux-gnu-gcc -o hello hello.c -static
x86_64-linux-gnu-gcc -o daxpy daxpy.c -static -pthread
How to Run in GEM5
bash# Hello World
./build/X86/gem5.opt configs/deprecated/example/se.py --cmd=hello --cpu-type=TimingSimpleCPU --mem-size=512MB --num-cpus=1

# Daxpy
./build/X86/gem5.opt configs/deprecated/example/se.py --cmd=daxpy --cpu-type=X86MinorCPU --mem-size=512MB --num-cpus=4 --caches
FloatSimdFU Configurations Tested
All combinations where opLat + issueLat = 7 cycles were tested:
ConfigurationopLatissueLatConfig 116Config 225Config 334Config 443Config 552Config 661
Results
All six configurations produced identical performance metrics, with simulation ticks of 138,446,500, CPI of 7.034737, and IPC of 0.142152. This indicates the Daxpy workload is memory-bound rather than FloatSimd-bound.
Course
Computer Architecture and Design — University of the Cumberlands
