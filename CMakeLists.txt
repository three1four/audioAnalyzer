cmake_minimum_required(VERSION 4.4)
project(audioAnalyzer)

set(CMAKE_CXX_STANDARD 20)


find_package(Qt6 REQUIRED COMPONENTS Widgets)


set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)



add_executable(audioAnalyzer main.cpp
        WavReader.cpp
        WavReader.h
        AudioAnalysis.cpp
        AudioAnalysis.h
        spectralAnalysis.cpp
        spectralAnalysis.h
        benchmark.cpp
        benchmark.h
        spectrumWidget.cpp
        spectrumWidget.h
        SpectrogramWidget.cpp
        SpectrogramWidget.h
        ConsoleAnalysis.cpp
        ConsoleAnalysis.h
        ExportCsv.cpp
        ExportCsv.h
        MainWindow.cpp
        MainWindow.h)

target_link_libraries(audioAnalyzer PRIVATE Qt6::Widgets)