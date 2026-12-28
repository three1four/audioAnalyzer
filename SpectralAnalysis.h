#pragma once
#include <vector>
#include <cstdint>
#include <complex>
#include <optional>

struct spectrumData{
        std::vector<double>frequencies;
        std::vector<double>amplitudes;
        double dominantFrequency = 0.0;
        std::size_t originalSize = 0;
        std::size_t fftSize = 0;
};

struct spectralPeak {
        double frequency;
        double amplitude;
        double db;
};

struct stftData {
        std::vector<double> times;
        std::vector<double> frequencies;
        std::vector<std::vector<double>>amplitudes;
        std::size_t frameSize;
        std::size_t hopSize;
};





std::vector<double> amplitudeSpectrum(const std::vector<std::complex<double>>& coefficients, std::size_t originalSize, double gain = 1.0 );
std::vector <std::complex<double>> dft (const std::vector<double>& samples);
std::vector<double> frequencyAxis(std::size_t N, uint32_t sampleRate);
double dominantFrequency(const std::vector<double>& amplitude, const std::vector<double>& frequency);
std::vector<double> hannWindow(std::size_t N);
std::vector<double>applyWindow(const std::vector<double>& samples, const std::vector<double>& window);
std::vector<std::complex<double>> fft(const std::vector<std::complex<double>>& samples);
std::vector<std::complex<double>> prepareFftInput(const std::vector<double>& samples);
std::optional<spectrumData> analyzeSpectrum(const std::vector<double>& samples,uint32_t sampleRate,bool useWindow);
std::vector<double> decibelSpectrum(const std::vector<double>& amplitudes, double floorDb = -120);
std::vector<spectralPeak> detectPeaks(const spectrumData& data, double thresholdDb);
double amplitudeToDb(double amplitude, double floorDb);
std::optional <stftData> stft( const std::vector<double>& samples, uint32_t sampleRate, std::size_t frameSize, std::size_t hopSize );