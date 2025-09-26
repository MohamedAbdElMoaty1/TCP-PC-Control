#include <cstring>
#include <iostream>
#include <arpa/inet.h>
#include <thread>
#include <vector>
#include <ostream>
#include <string>
#include <algorithm>
#include <unistd.h>
#include <sys/socket.h>
#include <iterator>
#include <fstream>

class SocketServer
{
private:
    int socketserver;
    struct sockaddr_in server_address;
    int port;
    int is_connected;

public:
    SocketServer(int port) : port(port), is_connected(false) { socketserver = -1; }
    ~SocketServer() { stop_server(); }
    bool start_server()
    {
        // create a socket
        socketserver = socket(AF_INET, SOCK_STREAM, 0);
        if (socketserver == -1)
        {
            std::cerr << "Socket creation failed!" << std::endl;
            return false;
        }

        int opt = 1;
        if (setsockopt(socketserver, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0)
        {
            std::cerr << "setsockopt failed!" << std::endl;
            close(socketserver);
            return false;
        }

        // configure server address structure
        server_address.sin_family = AF_INET;
        server_address.sin_addr.s_addr = INADDR_ANY;
        server_address.sin_port = htons(port);

        // blind the socket to the specified port
        if (bind(socketserver, (struct sockaddr *)&server_address, sizeof(server_address)) < 0)
        {
            std::cerr << "Bind failed!" << std::endl;
            close(socketserver);
            return false;
        }

        // listen for incoming connections
        if (listen(socketserver, 5) < 0)
        {
            std::cerr << "Listen failed!" << std::endl;
            close(socketserver);
            return false;
        }

        is_connected = true;
        std::cout << "Server started on port " << port << " ...\n";
        return true;
    }

    void stop_server()
    {
        if (is_connected)
        {
            is_connected = false;
            if (socketserver != -1)
            {
                close(socketserver);
                socketserver = -1;
            }
            std::cout << "Server stopped." << std::endl;
        }
    }

    void handle_TCP_thread_client(int client_socket, const std::string &client_ip)
    {
        std::cout << "Client connected from " << client_ip << std::endl;
        // Handle client communication here
        // For example, read data from the client and respond
        char buffer[1024] = {0};
        std::string clint_info = "client" + client_ip;
        std::cout << clint_info << "connected" << std::endl;

        // send welcome message
        std::string welcome = "Welcome to the server!\n";
        send(client_socket, welcome.c_str(), welcome.size(), 0);
        std::cout << "User authenticated: " << clint_info << "\n";

        while (is_connected)
        {
            memset(buffer, 0, sizeof(buffer));
            int bytes_read = recv(client_socket, buffer, sizeof(buffer) - 1, 0);
            if (bytes_read <= 0)
            {
                std::cout << "Client disconnected.\n";
                break;
            }
            std::string message(buffer);
            message.erase(std::remove_if(message.begin(), message.end(), ::isspace), message.end());
            std::transform(message.begin(), message.end(), message.begin(), ::tolower);

            std::cout << "Received from " << clint_info << ": " << message << std::endl;
            std::string response = "Echo: " + std::string(buffer);
            send(client_socket, response.c_str(), response.size(), 0);

            if (message == "exit" || message == "quit")
            {
                std::string reply = "Goodbye!\n";
                send(client_socket, reply.c_str(), reply.size(), 0);
                break;
            }
            else if (message == "status")
            {
                std::string reply = "Server is running\n";
                send(client_socket, reply.c_str(), reply.size(), 0);
            }
            else if (message == "calculator")
            {
                system("gnome-calculator &");
                std::string reply = "Calculator opened!\n";
                send(client_socket, reply.c_str(), reply.size(), 0);
            }
            else if (message == "youtube")
            {
                system("xdg-open https://www.youtube.com &");
                std::string reply = "YouTube opened!\n";
                send(client_socket, reply.c_str(), reply.size(), 0);
            }
            else if (message == "shutdown")
            {
                system("shutdown now");
                std::string reply = "Shutting down!\n";
                send(client_socket, reply.c_str(), reply.size(), 0);
            }
            else if (message == "github")
            {
                system("xdg-open https://www.github.com &");
                std::string reply = "GitHub opened!\n";
                send(client_socket, reply.c_str(), reply.size(), 0);
            }
            else if (message == "ls")
            {
                std::string cmd = "ls > temp.txt";
                system(cmd.c_str());

                std::ifstream file("temp.txt");
                if (file)
                {
                    std::string file_content((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
                    file.close();
                    system("rm temp.txt");

                    std::string reply = "Directory listing:\n" + file_content + "\n";
                    send(client_socket, reply.c_str(), reply.size(), 0);
                }
                else
                {
                    std::string reply = "Failed to list directory.\n";
                    send(client_socket, reply.c_str(), reply.size(), 0);
                }
            }
            else if(message == "google")
            {
                system("xdg-open https://www.google.com &");
                std::string reply = "Google opened!\n";
                send(client_socket, reply.c_str(), reply.size(), 0);
            }
            else if (message == "whoami")
            {
                std::string reply = "\nYou are " + clint_info + "\n"; 
                send(client_socket, reply.c_str(), reply.size(), 0);
            }
            else if (message.empty())
            {
                std::string reply = "No command received.\n";
                send(client_socket, reply.c_str(), reply.size(), 0);
            }
            else
            {
                std::string reply = "Unknown command: " + message + "\n";
                send(client_socket, reply.c_str(), reply.size(), 0);
            }

            // else
            // {
            //     std::string cmd = message + " &";
            //     int result = system(cmd.c_str());
            //     std::string reply = "Command executed: " + message + "\n";
            //     send(client_socket, reply.c_str(), reply.size(), 0);
            // }

        }
        close(client_socket);
        std::cout << "Connection with " << clint_info << " closed." << std::endl;
    }

    void run()
    {
        if (!start_server())
        {
            std::cerr << "Server is not started. Call start_server() first." << std::endl;
            return;
        }
        std::vector<std::thread> clientThreads;

        while (is_connected)
        {
            struct sockaddr_in client_address;
            socklen_t client_len = sizeof(client_address);

            int client_socket = accept(socketserver, (struct sockaddr *)&client_address, &client_len);

            if (client_socket < 0)
            {
                if (is_connected) // Only log error if server is still supposed to be running
                {
                    std::cerr << "Accept failed!" << std::endl;
                }
                continue;
            }

            std::string client_ip = inet_ntoa(client_address.sin_addr);

            clientThreads.emplace_back(&SocketServer::handle_TCP_thread_client, this, client_socket, client_ip);
        }
        for (auto &t : clientThreads)
        {
            if (t.joinable())
            {
                t.join();
            }
        }
    }
};

int main()
{
    int port = 8080; // specify your port here
    SocketServer server(port);
    // handel ctrl+c signal to stop the server gracefully
    std::thread serverThread(&SocketServer::run, &server);
    std::cout << "==============================================\n";
    std::cout << "            TCP Command Server Started        \n";
    std::cout << "==============================================\n\n";

    std::cout << "   Server is running on port " << port << "\n";
    std::cout << "   Type 'quit' or 'exit' here to stop the server.\n\n";

    std::cout << "   You can also send commands from a TCP client (phone app)\n";
    std::cout << "   to control this server remotely.\n\n";

    std::cout << "   Example commands you can send from the phone:\n";
    std::cout << "   ├─ status\n";
    std::cout << "   ├─ ls\n";
    std::cout << "   ├─ whoami\n";
    std::cout << "   ├─ shutdown\n";
    std::cout << "   ├─ calculator\n";
    std::cout << "   ├─ youtube\n";
    std::cout << "   ├─ google\n";
    std::cout << "   └─ github\n";
    std::cout << "----------------------------------------------\n\n";

    std::string input;
    while(std::getline(std::cin , input))
    {
        std::transform(input.begin(), input.end(), input.begin(), ::tolower);
        if (input == "quit" || input == "exit")
        {
            std::cout << "Stopping server...\n";
            server.stop_server();
            break;
        }
    }

    if (serverThread.joinable())
    {
        serverThread.join();
    }

    return 0;
}