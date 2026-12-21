USE schedlab;

INSERT INTO users (name, email, password_hash)
VALUES ('Demo Student', 'demo@schedlab.local', 'demo_hashed_password')
ON DUPLICATE KEY UPDATE name = VALUES(name);

INSERT INTO scenarios (user_id, title, algorithm, time_quantum, processes_json)
VALUES (
    1,
    'Round Robin Demo Workload',
    'rr',
    2,
    '[{"id":1,"arrivalTime":0,"burstTime":5,"priority":1},{"id":2,"arrivalTime":1,"burstTime":3,"priority":2}]'
);

INSERT INTO results (scenario_id, avg_waiting_time, avg_turnaround_time, avg_response_time, raw_output_json)
VALUES (
    1,
    3.00,
    7.00,
    0.50,
    '{"algorithm":"rr","avgWaitingTime":3.00,"avgTurnaroundTime":7.00,"avgResponseTime":0.50}'
);
