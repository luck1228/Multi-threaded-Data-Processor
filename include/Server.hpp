#ifndef SERVER_HPP
#define SERVER_HPP

#include <iostream>
#include <vector>
#include <thread>
#include <atomic>
#include <netinet/in.h> 

class Server
{
public:
    Server(int port);
    ~Server();

    void start(); 
    void stop();  

private:
    int port_;
    int server_fd_; // descriptor
    std::atomic<bool> running_;
    std::vector<std::thread> client_threads_;

    void setup_socket();
    void handle_client(int client_socket);
};

#endif