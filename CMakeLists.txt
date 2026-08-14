cmake_minimum_required(VERSION 3.16)
project(BresenhamMidpoint CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

if(APPLE)
    add_compile_definitions(GL_SILENCE_DEPRECATION)
endif()

find_package(glfw3 REQUIRED)
find_package(OpenGL REQUIRED)

add_executable(BresenhamMidpoint
    main.cpp
)

target_include_directories(BresenhamMidpoint PRIVATE ${CMAKE_SOURCE_DIR})
target_link_libraries(BresenhamMidpoint PRIVATE glfw)

if(APPLE)
    target_link_libraries(BresenhamMidpoint PRIVATE "-framework OpenGL")
endif()
