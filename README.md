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
