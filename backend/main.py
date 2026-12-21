import json
import os
import subprocess
from typing import List, Optional
from fastapi import FastAPI, HTTPException
from pydantic import BaseModel, Field

app = FastAPI(title="SchedLab API", version="0.2.0")

CORE_BINARY = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", "schedlab_core"))


class ProcessItem(BaseModel):
    id: int = Field(..., ge=1)
    arrivalTime: int = Field(..., ge=0)
    burstTime: int = Field(..., gt=0)
    priority: int = Field(default=0)


class SimulateRequest(BaseModel):
    algorithm: str = Field(..., description="fcfs, sjf, rr, priority, srtf, preemptive_priority")
    timeQuantum: Optional[int] = Field(default=2, gt=0)
    processes: List[ProcessItem] = Field(..., min_length=1)


class AuthRequest(BaseModel):
    email: str
    password: str
    name: Optional[str] = None


# Simple in-memory store for Sprint 2 smoke testing before connecting live MySQL
_users = {"demo@schedlab.local": {"name": "Demo Student", "password": "demo"}}


@app.get("/")
def health():
    return {"status": "ok", "service": "SchedLab FastAPI Backend"}


@app.post("/auth/register", status_code=201)
def register(req: AuthRequest):
    if req.email in _users:
        raise HTTPException(status_code=400, detail="Email already registered")
    _users[req.email] = {"name": req.name or "Student", "password": req.password}
    return {"message": "User registered", "email": req.email}


@app.post("/auth/login")
def login(req: AuthRequest):
    user = _users.get(req.email)
    if not user or user["password"] != req.password:
        raise HTTPException(status_code=401, detail="Invalid credentials")
    return {"message": "Login successful", "email": req.email, "name": user["name"]}


@app.post("/simulate")
def simulate(req: SimulateRequest):
    if not os.path.exists(CORE_BINARY):
        raise HTTPException(status_code=500, detail="C++ core binary not found. Compile schedlab_core first.")

    payload = req.model_dump()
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

    return result
