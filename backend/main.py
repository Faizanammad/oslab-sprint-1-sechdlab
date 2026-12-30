import hashlib
import json
import os
import subprocess
from typing import List, Optional

import mysql.connector
from fastapi import FastAPI, HTTPException
from fastapi.middleware.cors import CORSMiddleware
from pydantic import BaseModel, Field

app = FastAPI(title="SchedLab API", version="0.3.0")

# Allow frontend running locally or from file:// to call the API
app.add_middleware(
    CORSMiddleware,
    allow_origins=["*"],
    allow_credentials=True,
    allow_methods=["*"],
    allow_headers=["*"],
)

CORE_BINARY = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", "schedlab_core"))

DB_CONFIG = {
    "host": os.environ.get("MYSQL_HOST", "127.0.0.1"),
    "user": os.environ.get("MYSQL_USER", "schedlab_user"),
    "password": os.environ.get("MYSQL_PASSWORD", "schedlab123"),
    "database": os.environ.get("MYSQL_DATABASE", "schedlab"),
}


def get_db():
    return mysql.connector.connect(**DB_CONFIG)


def hash_password(password: str) -> str:
    return hashlib.sha256(password.encode()).hexdigest()


class ProcessItem(BaseModel):
    id: int = Field(..., ge=1)
    arrivalTime: int = Field(..., ge=0)
    burstTime: int = Field(..., gt=0)
    priority: int = Field(default=0)


class SimulateRequest(BaseModel):
    algorithm: str = Field(..., description="fcfs, sjf, rr, priority, srtf, preemptive_priority")
    timeQuantum: Optional[int] = Field(default=2, gt=0)
    processes: List[ProcessItem] = Field(..., min_length=1)
    userId: Optional[int] = Field(default=None)
    title: Optional[str] = Field(default="Untitled Simulation")


class AuthRequest(BaseModel):
    email: str
    password: str
    name: Optional[str] = None


@app.get("/")
def health():
    return {"status": "ok", "service": "SchedLab FastAPI Backend"}


@app.post("/auth/register", status_code=201)
def register(req: AuthRequest):
    conn = get_db()
    cur = conn.cursor(dictionary=True)
    try:
        cur.execute("SELECT id FROM users WHERE email = %s", (req.email,))
        if cur.fetchone():
            raise HTTPException(status_code=400, detail="Email already registered")
        cur.execute(
            "INSERT INTO users (name, email, password_hash) VALUES (%s, %s, %s)",
            (req.name or "Student", req.email, hash_password(req.password)),
        )
        conn.commit()
        return {"message": "User registered", "id": cur.lastrowid, "email": req.email}
    finally:
        cur.close()
        conn.close()


@app.post("/auth/login")
def login(req: AuthRequest):
    conn = get_db()
    cur = conn.cursor(dictionary=True)
    try:
        cur.execute("SELECT id, name, email, password_hash FROM users WHERE email = %s", (req.email,))
        user = cur.fetchone()
        if not user or user["password_hash"] != hash_password(req.password):
            raise HTTPException(status_code=401, detail="Invalid credentials")
        return {"message": "Login successful", "id": user["id"], "email": user["email"], "name": user["name"]}
    finally:
        cur.close()
        conn.close()


@app.post("/simulate")
def simulate(req: SimulateRequest):
    if not os.path.exists(CORE_BINARY):
        raise HTTPException(status_code=500, detail="C++ core binary not found. Compile schedlab_core first.")

    payload = {
        "algorithm": req.algorithm,
        "timeQuantum": req.timeQuantum,
        "processes": [p.model_dump() for p in req.processes],
    }
    try:
        proc = subprocess.run(
            [CORE_BINARY],
            input=json.dumps(payload),
            text=True,
            capture_output=True,
            timeout=5,
        )
    except subprocess.TimeoutExpired:
        raise HTTPException(status_code=504, detail="OS core simulation timed out")
    except Exception as exc:
        raise HTTPException(status_code=500, detail=f"Failed to execute OS core: {exc}")

    try:
        result = json.loads(proc.stdout)
    except json.JSONDecodeError:
        raise HTTPException(status_code=500, detail="Invalid JSON returned by OS core")

    if proc.returncode != 0 or "error" in result:
        raise HTTPException(status_code=400, detail=result.get("error", "OS core error"))

    # Persist to MySQL if userId is provided (or fallback to first existing user)
    try:
        conn = get_db()
        cur = conn.cursor()
        user_id = req.userId
        if user_id is None:
            cur.execute("SELECT id FROM users ORDER BY id ASC LIMIT 1")
            row = cur.fetchone()
            user_id = row[0] if row else None

        if user_id is not None:
            cur.execute(
                """
                INSERT INTO scenarios (user_id, title, algorithm, time_quantum, processes_json)
                VALUES (%s, %s, %s, %s, %s)
                """,
                (
                    user_id,
                    req.title or f"{req.algorithm.upper()} Simulation",
                    req.algorithm,
                    req.timeQuantum,
                    json.dumps(payload["processes"]),
                ),
            )
            scenario_id = cur.lastrowid
            cur.execute(
                """
                INSERT INTO results (scenario_id, avg_waiting_time, avg_turnaround_time, avg_response_time, raw_output_json)
                VALUES (%s, %s, %s, %s, %s)
                """,
                (
                    scenario_id,
                    result.get("avgWaitingTime", 0),
                    result.get("avgTurnaroundTime", 0),
                    result.get("avgResponseTime", 0),
                    json.dumps(result),
                ),
            )
            conn.commit()
            result["savedScenarioId"] = scenario_id
        cur.close()
        conn.close()
    except Exception as db_exc:
        result["dbWarning"] = f"Simulation succeeded, but MySQL save failed: {db_exc}"

    return result


@app.get("/results")
def list_results(limit: int = 10):
    conn = get_db()
    cur = conn.cursor(dictionary=True)
    try:
        cur.execute(
            """
            SELECT r.id, s.title, s.algorithm, s.time_quantum,
                   r.avg_waiting_time, r.avg_turnaround_time, r.avg_response_time, r.executed_at
            FROM results r
            JOIN scenarios s ON r.scenario_id = s.id
            ORDER BY r.executed_at DESC
            LIMIT %s
            """,
            (limit,),
        )
        return cur.fetchall()
    finally:
        cur.close()
        conn.close()
