cmake_minimum_required(VERSION 4.2.3)
project(collision_sim)

set(CMAKE_CXX_STANDARD 17)

add_subdirectory(glfw)

add_executable(collision_sim main.cpp)

target_link_libraries(collision_sim PRIVATE glfw GL GLEW)

target_include_directories(collision_sim PRIVATE glfw/include)
