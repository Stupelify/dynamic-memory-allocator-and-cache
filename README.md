# Dynamic Memory Allocator & Cache Simulator

[![C](https://img.shields.io/badge/C-99-blue?style=flat-square&logo=c)](https://en.wikipedia.org/wiki/C_(programming_language)) [![GDB](https://img.shields.io/badge/Debug-GDB%20%2F%20Valgrind-lightgrey?style=flat-square)](https://sourceware.org/gdb/) [![POSIX](https://img.shields.io/badge/Platform-Unix-black?style=flat-square)](https://en.wikipedia.org/wiki/POSIX)

> **Custom Unix heap allocator (segregated free lists, boundary-tag coalescing) and multi-level CPU cache simulator in C**

---

## 🚀 Overview
Low-level Unix systems software including a dynamic heap memory allocator (`malloc`/`free`) and a hardware cache hierarchy simulator.

## 🏗️ Key Components
- **Dynamic Heap Allocator**:
  - Implements 8-byte aligned payload allocation with boundary-tag footer coalescing ($O(1)$ block deallocation).
  - Explicit segregated free-list structure minimizing external fragmentation and heap expansion requests (`sbrk`).
- **Cache Hierarchy Simulator**:
  - Simulates direct-mapped, set-associative, and fully associative CPU data caches.
  - Implements LRU (Least Recently Used) line replacement policies with hit/miss latency accounting.
- **Signal Handling Subsystems**: Real-time signal interception (`SIGFPE`, `SIGINT`, `SIGALRM`) for robust runtime exception handling.

```mermaid
graph TD
    AllocReq[malloc / free Request] --> Allocator[Dynamic Memory Allocator]
    Allocator -->|Find Fit| SegList[Segregated Free List]
    Allocator -->|Coalesce| Tag[Boundary-Tag Coalescing Engine]
    Allocator -->|Expand| OSHeap[Unix Virtual Heap / sbrk]
```

---

## 🛠️ Tech Stack & Dependencies
- **Primary Language & Frameworks**: See repository root files
- **Testing & Quality Assurance**: Automated unit tests and modular benchmarks included
- **Author**: Harshit Goyal ([@Stupelify](https://github.com/Stupelify))

---

## 📄 License
This project is licensed under the [MIT License](LICENSE).
