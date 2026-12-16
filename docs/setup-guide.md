
# SchedLab - Ubuntu Development Setup

## 1. Project Requirements
- Ubuntu Linux
- GCC / G++
- Make
- Git
- Valgrind
- GDB
- CMake (optional)

## 2. Install Development Tools

Run:

```bash
sudo apt update
sudo apt upgrade -y
sudo apt install build-essential gcc g++ make git valgrind gdb cmake tree -y
```

## 3. Configure Git

```bash
git config --global user.name "Your Name"
git config --global user.email "your-email@example.com"
```

## 4. Create Workspace

```bash
mkdir -p ~/Projects
cd ~/Projects
```

## 5. Verify Installation

```bash
g++ --version
make --version
git --version
valgrind --version
```

## 6. Clone SchedLab

```bash
cd ~/Projects
git clone https://github.com/YOUR-ORG/SchedLab.git
cd SchedLab
```

## 7. Build and Run

After the project Makefile and source code are added:

```bash
make
```

Run the executable using the command documented by the team.
