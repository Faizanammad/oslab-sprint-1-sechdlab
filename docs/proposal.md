# Proposal - SchedLab (OS Lab Semester Project)
Project: P3 · SchedLab (CPU Scheduling Simulator)
Members: Faizan Ammad, Anoushay Rizwan, Kashf Zaheer

## Problem and users
Operating Systems students struggle to visualize how CPU scheduling algorithms behave across different arrival times, burst times, and time quanta. SchedLab lets students build custom workloads, compare 6 scheduling policies side by side, and inspect Gantt charts and saved run history.

## OS core
- **Language:** C++17 (`core/src/*.cpp`, `core/include/*.h`)
- **Algorithms:** FCFS, SJF, Round Robin (RR), Priority Scheduling, SRTF, Preemptive Priority
- **IPC / Communication:** Child process via `subprocess` — FastAPI sends JSON on `stdin` and parses JSON from `stdout`.

## Architecture
Five layers: HTML/JS Frontend (`port 3000`) → FastAPI REST API (`port 8005`) → C++17 OS Core (`schedlab_core`) → MySQL Database (`schedlab`), orchestrated with Docker Compose and GitHub Actions CI.

## Stack and hosting
- **Frontend:** HTML/CSS/JS (lightweight, zero build step)
- **Backend:** FastAPI + Uvicorn (fast REST API with auto Swagger `/docs`)
- **Database:** MySQL 8.0 (`users`, `scenarios`, `results`)
- **OS Core:** C++17 compiled with `g++ -std=c++17 -O2`
- **Containerization:** Docker + Docker Compose
