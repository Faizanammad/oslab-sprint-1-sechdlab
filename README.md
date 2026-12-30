# SchedLab — CPU Scheduling Simulator

Operating Systems Lab Project implementing core CPU scheduling algorithms in C++17.

## Team
- Kashf
- Anoushay
- Faizan
- Hashir

## Algorithms Implemented
- FCFS (First-Come, First-Served) — core/src/fcfs.cpp
- SJF (Shortest Job First — Non-Preemptive) — core/src/sjf.cpp
- Round Robin (RR) — core/src/rr.cpp
- Priority Scheduling (Non-Preemptive) — core/src/priority.cpp
- SRTF (Shortest Remaining Time First — Preemptive) — core/src/srtf.cpp
- Preemptive Priority Scheduling — core/src/preemptive_priority.cpp

## How to Run Unit Tests
- FCFS: g++ -std=c++17 core/src/fcfs.cpp tests/test_fcfs.cpp -Icore/include -o test_fcfs && ./test_fcfs && rm test_fcfs
- SJF: g++ -std=c++17 core/src/sjf.cpp tests/test_sjf.cpp -Icore/include -o test_sjf && ./test_sjf && rm test_sjf
- Round Robin: g++ -std=c++17 core/src/rr.cpp tests/test_rr.cpp -Icore/include -o test_rr && ./test_rr && rm test_rr
- Priority: g++ -std=c++17 core/src/priority.cpp tests/test_priority.cpp -Icore/include -o test_priority && ./test_priority && rm test_priority
- SRTF: g++ -std=c++17 core/src/srtf.cpp tests/test_srtf.cpp -Icore/include -o test_srtf && ./test_srtf && rm test_srtf
- Preemptive Priority: g++ -std=c++17 core/src/preemptive_priority.cpp tests/test_preemptive_priority.cpp -Icore/include -o test_pp && ./test_pp && rm test_pp


## Full-Stack Run Guide (Backend + MySQL + Frontend)

### 1. Start MySQL
```bash
sudo systemctl start mysql
sudo mysql < database/schema.sql
sudo mysql < database/seed.sql

## Full-Stack Run Guide (Backend + MySQL + Frontend)

### 1. Start MySQL
```bash
sudo systemctl start mysql
sudo mysql < database/schema.sql
sudo mysql < database/seed.sql
## Full-Stack Run Guide (Backend + MySQL + Frontend)

## API Endpoints
- `GET /` — Health check
- `POST /auth/register` — Register a new user
- `POST /auth/login` — User login
- `POST /simulate` — Run CPU scheduling simulation via C++17 core and save results to MySQL
- `GET /results` — Fetch saved simulation history from MySQL

## Verification Report
See `backend_test_report.txt` for FastAPI `/simulate` verification across all 6 algorithms (FCFS, SJF, RR, Priority, SRTF, Preemptive Priority).

## Team Members
- Faizan Ammad
- Anoushay Rizwan
- Kashf Zaheer

# SchedLab — CPU Scheduling Simulator

**SchedLab** is an interactive Operating Systems CPU Scheduling simulator built with a **C++17 core engine**, **FastAPI backend**, **MySQL persistence**, and a **web-based frontend** with Gantt chart visualization and performance metrics.

---

## Features

- **6 CPU Scheduling Algorithms (C++17 Core):**
  - First-Come, First-Served (FCFS)
  - Shortest Job First (SJF)
  - Shortest Remaining Time First (SRTF)
  - Round Robin (RR)
  - Priority Scheduling (Non-Preemptive)
  - Preemptive Priority Scheduling
- **Interactive Frontend UI:** Visualize Gantt charts, Waiting Time (WT), Turnaround Time (TAT), and Response Time (RT).
- **MySQL Persistence:** Automatically stores and retrieves past simulation runs.
- **CI/CD & Container Ready:** Includes GitHub Actions CI workflow (`.github/workflows/ci.yml`), `Dockerfile`, and `docker-compose.yml`.

---

## Performance Verification: RR vs FCFS

Sample benchmark runs saved in MySQL (`Quantum = 2`):

| Workload | Algorithm | Quantum | Avg WT | Avg TAT | Avg RT |
| :--- | :--- | :---: | :---: | :---: | :---: |
| Lab Demo Run | **FCFS** | 2 | 1.5 | **5.0** | 1.5 |
| Round Robin Demo Workload | **RR** | 2 | 3.0 | 7.0 | **0.5** |

- **Response Time (RT):** Round Robin outperforms FCFS (`0.5` vs `1.5`) because processes receive CPU time earlier.
- **Turnaround Time (TAT):** FCFS outperforms Round Robin (`5.0` vs `7.0`) due to lower context-switching overhead.

---

## How to Run Locally (Ubuntu / Linux)

### 1. Start FastAPI Backend (Terminal 1)
```bash
cd ~/oslab-sprint-1-sechdlab
pip install -r backend/requirements.txt
python3 -m uvicorn backend.main:app --host 127.0.0.1 --port 8005
