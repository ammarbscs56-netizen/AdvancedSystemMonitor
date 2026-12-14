# Advanced System Monitor

A Linux-based desktop application developed using **C++17 and Qt 6** to monitor system resources and manage running processes through a graphical user interface.

## 1. Project Overview

Advanced System Monitor is a desktop system monitoring application designed for Linux.

The application aims to provide real-time information about system resource utilization, including:

- CPU utilization
- Memory (RAM) utilization
- Disk utilization
- Running processes
- Process CPU and memory consumption
- Controlled process management

## 2. Technology Stack

| Technology | Purpose |
|---|---|
| C++17 | Main programming language |
| Qt 6 Widgets | Graphical user interface |
| Qt 6 Charts | Resource monitoring charts |
| CMake | Build configuration |
| Ninja | Build system |
| GCC / G++ | C++ compiler |
| Git and GitHub | Version control and collaboration |
| GDB | Debugging |

## 3. Operating System Requirements

- Ubuntu Linux 64-bit
- Ubuntu through WSL2 or native Ubuntu installation
- Windows 11 with WSL2 and WSLg if developing on Windows

**Note:** WSLg is required to display the graphical Qt application through WSL2.

## 4. Project Structure

```text
OS Project/
│
├── CMakeLists.txt
├── README.md
├── requirements.txt
├── setup.sh
├── .gitignore
│
├── src/
│   ├── main.cpp
│   ├── mainwindow.cpp
│   └── mainwindow.h
│
├── monitors/
│   ├── cpu_monitor.cpp
│   ├── cpu_monitor.h
│   ├── memory_monitor.cpp
│   ├── memory_monitor.h
│   ├── disk_monitor.cpp
│   ├── disk_monitor.h
│   ├── process_monitor.cpp
│   └── process_monitor.h
│
├── managers/
│   ├── process_manager.cpp
│   └── process_manager.h
│
├── ui/
│   ├── dashboard.cpp
│   ├── dashboard.h
│   ├── process_page.cpp
│   └── process_page.h
│
├── resources/
│
└── tests/
```

## 5. Installation Guide

### Step 1: Install Ubuntu

Install Ubuntu through WSL2 or use a native Ubuntu installation.

For Windows users, make sure WSL2 and WSLg are working.

### Step 2: Install VS Code

Install Visual Studio Code.

For WSL2 users, also install the Microsoft WSL extension and open the project through the Ubuntu terminal.

### Step 3: Clone the Repository

After the GitHub repository is published, run:

```bash
git clone <repository-url>
```

Enter the cloned project directory.

```bash
cd <repository-folder>
```

### Step 4: Install Project Dependencies

Make the setup script executable:

```bash
chmod +x setup.sh
```

Run the installation script:

```bash
./setup.sh
```

The script installs the required Ubuntu development packages:

- build-essential
- CMake
- Ninja
- Git
- pkg-config
- Qt 6 Widgets
- Qt 6 Charts
- GDB

### Step 5: Verify Installation

Run:

```bash
g++ --version
cmake --version
ninja --version
git --version
gdb --version
pkg-config --modversion Qt6Widgets
pkg-config --modversion Qt6Charts
```

## 6. Build the Project

Configure the project:

```bash
cmake -S . -B build -G Ninja
```

Compile:

```bash
cmake --build build
```

## 7. Run the Application

```bash
./build/AdvancedSystemMonitor
```

## 8. Development Workflow

All team members should:

1. Clone the GitHub repository.
2. Install the required dependencies.
3. Build and test the application.
4. Create a separate feature branch.
5. Implement their assigned module.
6. Commit and push their changes.
7. Submit a Pull Request for review.

Avoid making direct changes to the main branch.

## 9. Initial Team Responsibilities

| Role | Responsibility |
|---|---|
| Project Lead | Architecture, dashboard, integration and coordination |
| Team Member 2 | CPU, memory and disk monitoring |
| Team Member 3 | Process monitoring and process management |

All members should participate in testing, documentation and integration.

## 10. Important Notes

- The project is developed for Linux.
- The application uses Linux system interfaces for monitoring.
- The current development environment is Ubuntu on WSL2.
- The application initially monitors processes visible inside its Linux environment.
- Python is not required for the current C++ application.
- Do not upload generated build directories to GitHub.

## 11. Project Status

**Current development stage:** Initial project setup and environment verification.

The initial Qt application has successfully configured, compiled and launched.

Further monitoring modules and dashboard functionality will be implemented incrementally.

---

**Advanced System Monitor**  
C++17 | Qt 6 | Ubuntu Linux