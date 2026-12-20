cmake_minimum_required(VERSION 4.4)
project(audioAnalyzer)

set(CMAKE_CXX_STANDARD 20)

add_executable(audioAnalyzer main.cpp
        WavReader.cpp
        WavReader.h
        AudioAnalysis.cpp
        AudioAnalysis.h
        spectralAnalysis.cpp
        spectralAnalysis.h
        benchmark.cpp
        benchmark.h)
