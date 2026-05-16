# C++ Load Balancer Simulator

A small, beginner-friendly C++ project that simulates distributing requests across servers.

## Features
- Algorithms:
  - **Round Robin** (`rr`)
  - **Least Loaded** (`least`)
- Optional: mark specific servers as **down** (inactive)
- Clean output: per-request routing + final server status
- Modern C++ (no raw `new`/`delete`)

## Build & Run (CMake)

```powershell
cd cpp-load-balancer
cmake -S . -B build
cmake --build build
.\build\load-balancer.exe --algo rr --servers 3 --requests 10
```

## Usage

```text
load-balancer.exe [--algo rr|least] [--servers N] [--requests N] [--down list]
```

Examples:

```powershell
.\build\load-balancer.exe --algo rr --servers 3 --requests 10
.\build\load-balancer.exe --algo least --servers 4 --requests 12
.\build\load-balancer.exe --algo rr --servers 3 --requests 10 --down 2
```

`--down` uses 1-based server numbers. Example `--down 2,4` marks server 2 and 4 inactive.

