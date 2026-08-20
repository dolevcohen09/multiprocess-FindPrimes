# Multiprocess Prime Finder (Win32 API)

A C program demonstrating inter-process communication (IPC) and process synchronization in Windows using pure **Win32 API**.

The application distributes the task of finding prime numbers across multiple child processes running concurrently.

## Architecture & Features

- **Process Management:** The parent process spawns 4 worker child processes using `CreateProcessA`.
- **Shared Memory:** Data sharing is achieved via Memory-Mapped Files (`CreateFileMappingA`, `MapViewOfFile`).
- **Synchronization:** Thread-safe access to the shared memory array is enforced using a named Mutex (`CreateMutexA`, `WaitForSingleObject`, `ReleaseMutex`).
- **Workload Distribution:** Range of 1 to 1,000,000 is partitioned equally across the 4 processes.

## File Structure

- `divProc.c` - Parent process (initializes shared resources, launches children, collects and prints results).
- `primeFindChild.c` - Worker process (scans assigned range for primes and safely updates shared memory).

## How to Build and Run

1. Compile both source files:
   ```bash
   gcc divProc.c -o divProc.exe
   gcc primeFindChild.c -o SinglePhilosopher.exe
