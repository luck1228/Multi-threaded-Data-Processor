#include "Server.hpp"
#include <sys/socket.h>
#include <unistd.h>
#include <cstring>
#include <stdexcept>
#include <netinet/in.h>

Server::Server(int port) : port_(port), running_(false), server_fd_(-1)
{
    setup_socket();
}

Server::~Server()
{
    stop();
    if (server_fd_ >= 0) {
        close(server_fd_);
}
}

void Server::start()
{
    running_ = true;
    sockaddr_in client_address;
    socklen_t client_address_len = sizeof(client_address);
    std::cout << "Server started on port " << port_ << std::endl;

    while (running_) {
        int client_socket = accept(server_fd_, (struct sockaddr *)&client_address, &client_address_len);
        if (client_socket < 0) {
            if (running_) {
                std::cerr << "Accept failed: " << strerror(errno) << std::endl;
            }
            continue;
        }
        std::cout << "New client connected: " << client_socket << std::endl;    

        client_threads_.emplace_back(&Server::handle_client, this, client_socket);
    }
}

void Server::stop()
{
    running_ = false;
    if (server_fd_ >= 0) {
        close(server_fd_);
        server_fd_ = -1;
    }

    for (auto &thread : client_threads_) {
        if (thread.joinable()) {
            thread.join();
        }
    }
    client_threads_.clear();
    std::cout << "Server stopped." << std::endl;
}

void Server::setup_socket()
{
    // Create socket
    server_fd_ = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd_ < 0) {
        throw std::runtime_error("Failed to create socket: " + std::string(strerror(errno)));
    }

    // Set socket options
    int opt = 1;
    if (setsockopt(server_fd_, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt)) < 0) {
        throw std::runtime_error("Failed to set socket options: " + std::string(strerror(errno)));
    }

    // Set up address structure
    sockaddr_in address;
    memset(&address, 0, sizeof(address));
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(port_);

    // Bind socket to address
    if (bind(server_fd_, (struct sockaddr *)&address, sizeof(address)) < 0) {
        throw std::runtime_error("Failed to bind socket: " + std::string(strerror(errno)));
    }

    // Start listening for connections
    if (listen(server_fd_, 3) < 0) {
        throw std::runtime_error("Failed to listen on socket: " + std::string(strerror(errno)));
    }
}

void Server::handle_client(int client_socket)
{
    char buffer[1024] = {0};

    std::cout << "Client connected: " << client_socket << std::endl;
    while (running_) {
        ssize_t bytes_recived = recv(client_socket, buffer, sizeof(buffer), 0);
        
        if (bytes_recived <= 0) {
            std::cout << "Client " << client_socket << " disconnected or error occurred." << std::endl;
            break;
        }

        std::cout << "Received from client " << client_socket << ": " << buffer << std::endl;
        
        send(client_socket, buffer, bytes_recived, 0); // Echo back the message
        
        memset(buffer, 0, sizeof(buffer)); // Clear buffer for next message 
    }
    
    close(client_socket);
}