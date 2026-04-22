#include "Server.hpp"
#include <iostream>

void start_server()
{
    const int PORT = 8080;
    Server server(PORT);

    std::cout << "Starting server on port " << PORT << "..." << std::endl;
    server.start();
}

int main()
{
    try
    {
        start_server();
    }
    catch (const std::exception &e)
    {
        std::cerr << "Critical error: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}