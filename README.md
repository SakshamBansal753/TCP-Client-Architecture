# TCP Client-Server Communication using C++

## Overview

This project implements TCP-based client-server communication using C++ and the Windows Sockets API (Winsock2).

The client and server can exchange messages interactively. The client sends a message, the server receives it and sends a response, and this process continues until either side types `exit`.

## Features

- TCP connection using Winsock2.
- TCP Three-Way Handshake (SYN, SYN-ACK, ACK).
- Socket creation and configuration.
- Server binding and listening.
- Client connection using `connect()`.
- Connection acceptance using `accept()`.
- Two-way message communication.
- Sending and receiving messages using `send()` and `recv()`.
- Graceful socket cleanup.

## Technologies Used

- Language: C++
- Networking API: Winsock2
- Platform: Windows
- Compiler: MinGW (G++) or MSVC
- Protocol: TCP
- Port: 8080
- IP Address: 127.0.0.1 (Loopback)

## Project Structure

```text
TCP-Client-Server/
│
├── client.cpp
├── server.cpp
├── client.exe
├── server.exe
└── README.md
```

## How TCP Three-Way Handshake Works

TCP establishes a connection using three steps:

1. SYN: Client sends a connection request to the server.
2. SYN-ACK: Server acknowledges the client's request and sends its own synchronization request.
3. ACK: Client acknowledges the server's response.

After these three steps, the TCP connection is established.

**Note:** The Windows TCP/IP stack automatically handles the three-way handshake when the client calls `connect()`.

## How Communication Works

1. Server initializes Winsock using `WSAStartup()`.
2. Server creates a TCP socket using `socket()`.
3. Server binds the socket to port 8080 using `bind()`.
4. Server starts listening using `listen()`.
5. Client initializes Winsock and creates its socket.
6. Client connects to the server using `connect()`.
7. Server accepts the connection using `accept()`.
8. Client sends messages using `send()`.
9. Server receives messages using `recv()`.
10. Server sends responses using `send()`.
11. Client receives responses using `recv()`.
12. Communication continues until either side types `exit`.

## Compilation

Make sure MinGW G++ is installed and configured in your system PATH.

Compile the server:

```bash
g++ server.cpp -o server.exe -lws2_32
```

Compile the client:

```bash
g++ client.cpp -o client.exe -lws2_32
```

## Execution

### Step 1: Start the Server

Open the first terminal and execute:

```powershell
.\server.exe
```

Expected output:

```text
Server listening on port 8080...
Client connected!
```

### Step 2: Start the Client

Open another terminal and execute:

```powershell
.\client.exe
```

Expected output:

```text
Connected to server!
```

### Step 3: Exchange Messages

Client terminal:

```text
Client: Hello!
Server: Hi!
Client: How are you?
Server: I am fine!
Client: exit
```

Server terminal:

```text
Server listening on port 8080...
Client connected!

Client: Hello!
Server: Hi!
Client: How are you?
Server: I am fine!
```

## Important Winsock Functions

| Function | Purpose |
|---|---|
| `WSAStartup()` | Initializes Winsock |
| `socket()` | Creates a socket |
| `bind()` | Assigns an IP address and port |
| `listen()` | Waits for incoming connections |
| `accept()` | Accepts a client connection |
| `connect()` | Connects client to server |
| `send()` | Sends data |
| `recv()` | Receives data |
| `closesocket()` | Closes a socket |
| `WSACleanup()` | Releases Winsock resources |

## Important Concepts

- TCP is connection-oriented.
- TCP provides reliable, ordered byte-stream communication.
- TCP uses a three-way handshake to establish connections.
- `send()` and `recv()` do not necessarily transfer a complete application message in one call.
- This implementation uses newline-delimited messages to identify message boundaries.
- Communication is turn-based: the client sends first, followed by the server's response.

## Future Improvements

- Support multiple clients.
- Implement multithreaded communication.
- Enable simultaneous communication.
- Add error handling and connection management.
- Implement file transfer between client and server.

## Author

Developed as a learning project to understand TCP socket programming and client-server communication using C++ and Winsock2.
