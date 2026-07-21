cmake_minimum_required(VERSION 3.10)
project(Lab3_Pipeline_Sirota LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(pipeline_app
    src/main.cpp
    src/Pipe.cpp
    src/CompressorStation.cpp
    src/Logger.cpp
    src/PipelineRepository.cpp
    src/NetworkGraph.cpp
    src/InputUtils.cpp
)

target_include_directories(pipeline_app PRIVATE include)
