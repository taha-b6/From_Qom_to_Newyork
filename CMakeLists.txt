cmake_minimum_required(VERSION 3.10)

project(QomMetro)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(include)

set(SOURCES
    src/Graph.cpp
    src/NetworkAlgorithms.cpp
    src/NetworkAnalyzer.cpp
    src/Operations.cpp
    main.cpp
)

add_executable(qom_metro ${SOURCES})
