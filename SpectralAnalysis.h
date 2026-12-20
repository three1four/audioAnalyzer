#pragma once
#include <vector>
#include <cstdint>
#include <complex>


std::vector<double> amplitudeSpectrum(const std::vector<std::complex<double>>& coefficients, std::size_t originalSize, double gain = 1.0 );
std::vector <std::complex<double>> dft (const std::vector<double>& samples);
std::vector<double> frequencyAxis(std::size_t N, uint32_t sampleRate);
double dominantFrequency(const std::vector<double>& amplitude, const std::vector<double>& frequency);
std::vector<double> hannWindow(std::size_t N);
std::vector<double>applyWindow(const std::vector<double>& samples, const std::vector<double>& window);
std::vector<std::complex<double>> fft(const std::vector<std::complex<double>>& samples);
std::vector<std::complex<double>> prepareFftInput(const std::vector<double>& samples);