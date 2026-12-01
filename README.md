# This project was developed for educational and academic purposes.

# POSIX FIFO-Based Multi-Threaded Messaging Application


## 1. Project Overview

This project is a Linux-based console messaging application developed in C that enables bidirectional communication between two independent participants using **POSIX FIFO (Named Pipes)**.

The application allows two users, identified as **A** and **B**, to exchange messages simultaneously through separate terminals or processes.

It demonstrates fundamental Operating Systems concepts, including Inter-Process Communication (IPC), POSIX Threads (Pthreads), process management, concurrent execution, and named pipes.

## 2. Key Features

- **Bidirectional Communication:** Enables two participants (A and B) to send and receive messages simultaneously.
- **POSIX FIFO (Named Pipes):** Uses named pipes as the primary IPC mechanism for communication between processes.
- **Multi-Threading:** Uses multiple threads to handle different application tasks concurrently.
- **Console Input:** Reads and processes user messages from the terminal.
- **Communication Management:** Handles message transmission and reception through FIFO channels.
- **Message Display:** Displays incoming messages in real time.
- **Message Statistics:** Tracks the number of sent and received messages.
- **Command Support:** Provides special commands for managing the messaging session.

## 3. Technologies and Tools

| Technology | Purpose |
|---|---|
| C | Main programming language |
| Linux | Target operating system |
| POSIX FIFO | Inter-Process Communication |
| POSIX Threads (Pthreads) | Concurrent task execution |
| GCC | C compiler |
| GNU Make | Build automation |
| Docker | Application containerization |
| Docker Compose | Multi-container orchestration |

## 4. Application Architecture

The application consists of two independent messaging participants:

- **Participant A:** First messaging endpoint.
- **Participant B:** Second messaging endpoint.

Each participant runs three main threads:

1. **Console Input Thread:** Reads messages entered by the user.
2. **Communication Thread:** Manages message transmission and reception through FIFO channels.
3. **Display Thread:** Displays incoming messages on the terminal.

Two separate FIFO channels are used to enable bidirectional communication between participants.

### Communication Model

- Participant A writes messages to the FIFO channel read by B.
- Participant B writes messages to the FIFO channel read by A.
- Both participants can send and receive messages independently.

## 5. Building and Running on Linux

### Prerequisites

Make sure the following tools are installed:

- GCC compiler
- GNU Make
- POSIX Threads support
- Linux operating system

### Step 1: Clone the Repository

```bash
git clone <REPOSITORY_URL>
cd <PROJECT_DIRECTORY>
```

### Step 2: Compile the Project

```bash
make
```

This command executes the build instructions defined in the Makefile and generates the executable application.

### Step 3: Start Participant A

Open the first terminal and execute:

```bash
./sohbet A
```

### Step 4: Start Participant B

Open a second terminal and execute:

```bash
./sohbet B
```

Both participants are now ready to exchange messages.

## 6. Available Commands

The application supports the following special commands:

| Command | Description |
|---|---|
| `/stats` | Displays the total number of sent and received messages. |
| `/quit` | Exits the messaging session. |

## 7. Running with Docker

The application can also be built and executed using Docker and Docker Compose.

Docker provides isolated environments for both participants, allowing A and B to run in separate containers.

A shared Docker volume is configured to provide access to the FIFO files required for inter-container communication.

### Prerequisites

- Docker Desktop or Docker Engine
- Docker Compose

### Step 1: Build and Start the Containers

From the project root directory, execute:

```bash
docker compose up -d --build
```

This command:

- Builds the required Docker images.
- Compiles the C application using GCC.
- Creates the `sohbet-a` and `sohbet-b` containers.
- Creates and mounts a shared Docker volume for FIFO communication.
- Starts both services in detached mode.

### Step 2: Check Running Containers

```bash
docker compose ps
```

### Step 3: View Container Logs

```bash
docker compose logs
```

To follow the logs in real time:

```bash
docker compose logs -f
```

### Step 4: Stop the Containers

```bash
docker compose down
```

**Note:** Interactive messaging requires appropriate terminal attachment and input handling. The Docker Compose configuration enables standard input and pseudo-terminal allocation for both services.

## 8. Learning Objectives

This project provides practical experience with fundamental Operating Systems concepts:

- Inter-Process Communication (IPC)
- POSIX FIFO (Named Pipes)
- Multi-threaded programming
- POSIX Threads (Pthreads)
- Process synchronization and concurrency
- Linux system calls and file operations
- Concurrent message handling
- Docker containerization and orchestration

## 9. Project Purpose

The primary objective of this project is to demonstrate how independent processes can communicate through POSIX FIFO mechanisms while using multi-threading to handle concurrent input, communication, and message display operations.

Additionally, Docker and Docker Compose are used to explore containerized execution and communication between isolated application environments.

