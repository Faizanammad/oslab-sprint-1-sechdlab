FROM python:3.11-slim

# Install g++ to compile the C++17 OS core
RUN apt-get update && apt-get install -y --no-install-recommends \
    g++ \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /app

# Copy project files
COPY core/ ./core/
COPY backend/ ./backend/
COPY frontend/ ./frontend/
COPY database/ ./database/

# Compile C++17 OS core binary
RUN g++ -std=c++17 -O2 -Icore/include core/src/*.cpp -o /app/schedlab_core && chmod +x /app/schedlab_core

# Install Python dependencies
RUN pip install --no-cache-dir -r backend/requirements.txt

EXPOSE 8005

CMD ["python3", "-m", "uvicorn", "backend.main:app", "--host", "0.0.0.0", "--port", "8005", "--loop", "asyncio"]
