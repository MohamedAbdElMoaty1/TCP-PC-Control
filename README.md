# 📌 TCP Command Server (C++)

## 📖 Overview
This is a **TCP Server** written in C++ that allows you to control your computer remotely using commands sent from any **TCP Client** (e.g., a mobile app such as *Simple TCP Socket Tester*).  

The server listens on a port (default `8080`) and accepts incoming connections.  
Once a client connects, it can send commands such as:
- Open **YouTube / Google / GitHub**
- Open **Calculator**
- Show directory contents (`ls`)
- Show client identity (`whoami`)
- Check server status
- Shutdown the computer ⚠️
- Disconnect (`exit`)

The server is **multi-threaded**, meaning each client connection is handled in a separate thread.

---

## ⚙️ How It Works
1. **Socket Creation**
   - The server creates a TCP socket using `socket()`.
   - Binds it to the chosen port with `bind()`.
   - Starts listening for incoming connections with `listen()`.

2. **Client Connections**
   - When a client connects, the server accepts the connection (`accept()`).
   - A new thread is created for each client using `std::thread`.

3. **Command Handling**
   - The server waits for commands from the client (`recv()`).
   - Messages are processed (lowercased and trimmed).
   - Supported commands:
     - `status` → responds with server status
     - `ls` → lists directory contents
     - `whoami` → shows client identity
     - `calculator` → opens calculator
     - `youtube` → opens YouTube in browser
     - `google` → opens Google in browser
     - `github` → opens GitHub in browser
     - `shutdown` → shuts down the computer
     - `exit` / `quit` → closes the client connection
   - If the command is unknown, the server responds with: `Unknown command`.

4. **Server Shutdown**
   - From the server terminal, you can type `exit` or `quit` to stop the server gracefully.
   - All client connections will be closed.

---

## 🖥️ Example Commands
Once connected from the mobile app (*Simple TCP Socket Tester*), try commands such as:

```
status
ls
whoami
calculator
youtube
google
github
shutdown
exit
```

---

## 📋 Sample Output

### Server startup:
```
==============================================
            TCP Command Server Started        
==============================================

   Server is running on port 8080
   Type 'quit' or 'exit' here to stop the server.

   You can also send commands from a TCP client (phone app)
   to control this server remotely.

   Example commands you can send from the phone:
   ├─ status
   ├─ ls
   ├─ whoami
   ├─ shutdown
   ├─ calculator
   ├─ youtube
   ├─ google
   └─ github
----------------------------------------------
```

### When a client connects:
```
Client connected from 192.168.1.10
User authenticated: client192.168.1.10
Received from client192.168.1.10: status
```

---

## 🚀 How to Run

### 1. Compile
```bash
g++ server_pc_control.cpp -o server
```

### 2. Run the server
```bash
./server
```

### 3. Connect from a mobile app
- Download and open **Simple TCP Socket Tester** on your phone.  
- Enter your **Server IP** and port (default `8080`).  
- Connect and start sending commands.  

---

## ⚠️ Notes
- The `shutdown` command will immediately turn off your machine – use with caution.
- You can change the port by editing `int port = 8080;` in `main()`.
- Supports **multiple clients simultaneously** using threads.
