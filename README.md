<<<<<<< HEAD
# Advanced System Monitor

A Linux-based desktop application developed using **C++17 and Qt 6** to monitor system resources and manage running processes through a graphical user interface.

## Overview

Advanced System Monitor provides a centralized dashboard for viewing real-time system information, including CPU utilization, memory consumption, disk usage, and running processes.

The application collects system information through Linux interfaces such as `/proc/stat`, `/proc/meminfo`, `/proc` filesystem, and `statvfs()`.

It is designed to make system monitoring easier by presenting important operating system statistics in one graphical application.

## Features

- **Dashboard:** Displays CPU, memory, disk and process summaries.
- **CPU Monitoring:** Shows overall CPU utilization and individual core usage.
- **Memory Monitoring:** Displays memory consumption and available memory.
- **Performance Charts:** Visualizes CPU and memory usage history.
- **Process Management:** Displays running processes with PID, name, state, CPU and memory usage.
- **Process Search:** Search processes by PID or process name.
- **Process Termination:** Provides a confirmation-based process termination option using SIGTERM.
- **Storage Monitoring:** Displays root filesystem capacity, used space and available space.
- **System Information:** Shows operating system, kernel, hostname, architecture and uptime.
- **About Page:** Provides project information, features and team details.

## Technology Stack

| Technology | Purpose |
|---|---|
| C++17 | Application logic |
| Qt 6 Widgets | Graphical user interface |
| Qt 6 Charts | Performance charts |
| CMake | Build configuration |
| Ninja | Build system |
| GCC/G++ | Compilation |
| GDB | Debugging |
| Ubuntu Linux | Runtime environment |
| WSL2 | Windows/Linux development environment |
| Git & GitHub | Version control |

## Project Architecture

The application consists of the following main modules:

1. **CPU Monitor:** Collects CPU statistics from `/proc/stat`.
2. **Memory Monitor:** Reads memory information from `/proc/meminfo`.
3. **Disk Monitor:** Retrieves filesystem statistics using `statvfs()`.
4. **Process Monitor:** Reads running process information from the Linux `/proc` filesystem.
5. **Process Manager:** Handles validated process termination requests.
6. **GUI Components:** Provides dashboard, performance, processes, storage, system information and About pages.

## Linux Interfaces Used

| Interface | Function |
|---|---|
| `/proc/stat` | CPU statistics |
| `/proc/meminfo` | Memory information |
| `/proc/[pid]/stat` | Process information |
| `/proc/[pid]/status` | Process status and memory |
| `statvfs()` | Filesystem statistics |
| `kill()` | Sends process signals |
| `SIGTERM` | Requests process termination |

## Installation and Setup

### Prerequisites

- Ubuntu Linux 64-bit or WSL2 with WSLg.
- GCC/G++ compiler.
- CMake.
- Ninja build system.
- Qt 6 Widgets.
- Qt 6 Charts.
- GDB.

### Step 1: Clone the Repository

```bash
git clone YOUR_REPOSITORY_URL
```

Navigate to the project directory:

```bash
cd AdvancedSystemMonitor
```

### Step 2: Run Setup Script

Give execution permission to the setup script:

```bash
chmod +x setup.sh
```

Run the setup script:

```bash
./setup.sh
```

### Step 3: Configure the Project

```bash
cmake -S . -B build -G Ninja
```

### Step 4: Build the Application

```bash
cmake --build build
```

### Step 5: Run the Application

```bash
./build/AdvancedSystemMonitor
```

## Application Pages

| Page | Description |
|---|---|
| Dashboard | Overall system resource overview |
| Performance | CPU and memory usage charts |
| Processes | Running process monitoring and management |
| Storage | Disk capacity and utilization |
| System Information | Operating system and hardware details |
| About | Project and team information |

## Current Limitations

- Total memory displayed on the System Information page requires correction.
- Storage monitoring currently focuses on the root filesystem.
- Application performance overhead has not yet been benchmarked.
- Some process search, sorting and termination tests require further verification.
- Process monitoring currently uses the GUI event flow rather than a separate worker thread.

## Future Improvements

- Improve memory reporting accuracy.
- Add monitoring for multiple filesystem mount points.
- Introduce background worker threads for resource monitoring.
- Add exportable system monitoring logs.
- Provide configurable refresh intervals.
- Improve error handling and performance testing.

## Team Members

| Name | Contribution |
|---|---|
| Fatima | GUI development, dashboard, navigation and project integration |
| Faiza Ashraf | CPU, memory and disk monitoring |
| Ammar Javed | Process monitoring, process management and documentation |

## Development Environment

- Operating System: Ubuntu 26.04.1 LTS
- Environment: WSL2
- Architecture: x86_64
- Language: C++17
- Framework: Qt 6

## Academic Project

**Course:** Operating System Lab (CSC-321)  
**Department:** Computer Science  
**University:** Bahria University, Islamabad

---

=======
# Advanced System Monitor

A Linux-based desktop application developed using **C++17 and Qt 6** to monitor system resources and manage running processes through a graphical user interface.

## Overview

Advanced System Monitor provides a centralized dashboard for viewing real-time system information, including CPU utilization, memory consumption, disk usage, and running processes.

The application collects system information through Linux interfaces such as `/proc/stat`, `/proc/meminfo`, `/proc` filesystem, and `statvfs()`.

It is designed to make system monitoring easier by presenting important operating system statistics in one graphical application.

## Features

- **Dashboard:** Displays CPU, memory, disk and process summaries.
- **CPU Monitoring:** Shows overall CPU utilization and individual core usage.
- **Memory Monitoring:** Displays memory consumption and available memory.
- **Performance Charts:** Visualizes CPU and memory usage history.
- **Process Management:** Displays running processes with PID, name, state, CPU and memory usage.
- **Process Search:** Search processes by PID or process name.
- **Process Termination:** Provides a confirmation-based process termination option using SIGTERM.
- **Storage Monitoring:** Displays root filesystem capacity, used space and available space.
- **System Information:** Shows operating system, kernel, hostname, architecture and uptime.
- **About Page:** Provides project information, features and team details.

## Technology Stack

| Technology | Purpose |
|---|---|
| C++17 | Application logic |
| Qt 6 Widgets | Graphical user interface |
| Qt 6 Charts | Performance charts |
| CMake | Build configuration |
| Ninja | Build system |
| GCC/G++ | Compilation |
| GDB | Debugging |
| Ubuntu Linux | Runtime environment |
| WSL2 | Windows/Linux development environment |
| Git & GitHub | Version control |

## Project Architecture

The application consists of the following main modules:

1. **CPU Monitor:** Collects CPU statistics from `/proc/stat`.
2. **Memory Monitor:** Reads memory information from `/proc/meminfo`.
3. **Disk Monitor:** Retrieves filesystem statistics using `statvfs()`.
4. **Process Monitor:** Reads running process information from the Linux `/proc` filesystem.
5. **Process Manager:** Handles validated process termination requests.
6. **GUI Components:** Provides dashboard, performance, processes, storage, system information and About pages.

## Linux Interfaces Used

| Interface | Function |
|---|---|
| `/proc/stat` | CPU statistics |
| `/proc/meminfo` | Memory information |
| `/proc/[pid]/stat` | Process information |
| `/proc/[pid]/status` | Process status and memory |
| `statvfs()` | Filesystem statistics |
| `kill()` | Sends process signals |
| `SIGTERM` | Requests process termination |

## Installation and Setup

### Prerequisites

- Ubuntu Linux 64-bit or WSL2 with WSLg.
- GCC/G++ compiler.
- CMake.
- Ninja build system.
- Qt 6 Widgets.
- Qt 6 Charts.
- GDB.

### Step 1: Clone the Repository

```bash
git clone YOUR_REPOSITORY_URL
```

Navigate to the project directory:

```bash
cd AdvancedSystemMonitor
```

### Step 2: Run Setup Script

Give execution permission to the setup script:

```bash
chmod +x setup.sh
```

Run the setup script:

```bash
./setup.sh
```

### Step 3: Configure the Project

```bash
cmake -S . -B build -G Ninja
```

### Step 4: Build the Application

```bash
cmake --build build
```

### Step 5: Run the Application

```bash
./build/AdvancedSystemMonitor
```

## Application Pages

| Page | Description |
|---|---|
| Dashboard | Overall system resource overview |
| Performance | CPU and memory usage charts |
| Processes | Running process monitoring and management |
| Storage | Disk capacity and utilization |
| System Information | Operating system and hardware details |
| About | Project and team information |

## Current Limitations

- Total memory displayed on the System Information page requires correction.
- Storage monitoring currently focuses on the root filesystem.
- Application performance overhead has not yet been benchmarked.
- Some process search, sorting and termination tests require further verification.
- Process monitoring currently uses the GUI event flow rather than a separate worker thread.

## Future Improvements

- Improve memory reporting accuracy.
- Add monitoring for multiple filesystem mount points.
- Introduce background worker threads for resource monitoring.
- Add exportable system monitoring logs.
- Provide configurable refresh intervals.
- Improve error handling and performance testing.

## Team Members

| Name | Contribution |
|---|---|
| Fatima | GUI development, dashboard, navigation and project integration |
| Faiza Ashraf | CPU, memory and disk monitoring |
| Ammar Javed | Process monitoring, process management and documentation |

## Development Environment

- Operating System: Ubuntu 26.04.1 LTS
- Environment: WSL2
- Architecture: x86_64
- Language: C++17
- Framework: Qt 6

## Academic Project

**Course:** Operating System Lab (CSC-321)  
**Department:** Computer Science  
**University:** Bahria University, Islamabad

---

>>>>>>> d740603 (Updated Advanced System Monitor)
*Advanced System Monitor: A graphical approach to Linux system resource monitoring and process management.*