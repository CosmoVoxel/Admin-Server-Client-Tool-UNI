cmake_minimum_required(VERSION 3.28)
project(Remote_Admin_Tool)

set(CMAKE_CXX_STANDARD 26)

# Enable testing
enable_testing()

# Define subdirectories for server and client
add_subdirectory(server)
add_subdirectory(client)
add_subdirectory(OSPlaygroundCode)

if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/GUI/CMakeLists.txt")
    add_subdirectory(GUI)
endif()

add_subdirectory(tests)
