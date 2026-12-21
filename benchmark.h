#pragma once
#include <vector>
#include <optional>
#include <chrono>
#include <iostream>
#include "SpectralAnalysis.h"


std::optional <double> maxCoefficientError(const std::vector<std::complex<double>>& fftResults, //measures error when comparing fft and dft
                            const std::vector<std::complex<double>>& dftResults);
void benchmark(std::size_t N);
std::vector<double> generateSine(
    double frequency,
    double amplitude,
    uint32_t sampleRate,
    std::size_t N
);