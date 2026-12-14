cmake_minimum_required(VERSION 4.0)
project(Tech2_1)

set(CMAKE_CXX_STANDARD 20)

add_executable(Tech2_1 main.cpp
        Exception.h
        Publication.h
        Publication.cpp
        Poet.h
        Poet.cpp
        Novelist.h
        Novelist.cpp
        SciFiWriter.h
        SciFiWriter.cpp
        Keeper.h
        Keeper.cpp)
