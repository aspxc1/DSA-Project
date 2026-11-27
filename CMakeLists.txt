cmake_minimum_required(VERSION 3.20)
project(DSA_Project)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(header)

add_executable(DSA_Project
        main/main.cpp
        main/Product.cpp
        main/Order.cpp
        main/Customer.cpp
        main/Admin.cpp
        main/FileManager.cpp
        main/User.cpp
)