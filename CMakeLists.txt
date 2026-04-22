cmake_minimum_required(VERSION 3.10.0)
project(Multi-threadedDataProcessor VERSION 0.1.0 LANGUAGES C CXX)

include(CTest)
enable_testing()

include_directories(include)

set(SOURCES 
    src/main.cpp 
    src/Server.cpp 
    src/ClientHandler.cpp 
    src/Packet.cpp
)

add_executable(Multi-threadedDataProcessor ${SOURCES})

find_package(Threads REQUIRED)
target_link_libraries(Multi-threadedDataProcessor PRIVATE Threads::Threads)