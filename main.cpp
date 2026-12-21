#include <iostream>
#include "SpectralAnalysis.h"
#include "AudioAnalysis.h"
#include "WavReader.h"
#include "benchmark.h"
#include <fstream>


bool exportSpectrogram(const stftData& data, const std::string& filePath) {
    if (data.amplitudes.empty() || data.frequencies.empty() ||data.times.size()!= data.amplitudes.size() ) {
        return false;
    }
    std::ofstream file(filePath);
    if (!file.is_open()) {
        return false;
    }
    file<<"Frequency";
    for (double time: data.times) {
        file<<","<<time;
    }
    file<<"\n";
    for (std::size_t i = 0; i < data.frequencies.size();i++) {
        file<<data.frequencies[i];

        for (std::size_t k = 0; k < data.times.size();k++) {
            file<<","<<amplitudeToDb(data.amplitudes[k][i], -120.0);

        }
        file<<"\n";
    }

    file.close();
    return !file.fail();
}

void analyzeAudio(const std::string& filePath, bool useWindow) {
    std::optional<wavData> data = readWav(filePath);
    if (!data) {
        return;
    }

    std::optional <spectrumData> specter{};


    auto result = stft(data->samples[0], data->format.sampleRate, 1024, 512);

    if (!exportSpectrogram(*result, "chimes.csv")) {
        std::cerr << "Spectrogram export failed\n";
    }



    std::cout<<"===========Audio Information==========="
            <<"\nSample Rate: "<<data -> format.sampleRate
            <<"\nChannel Count: "<<data -> format.channels
            <<"\nDuration: " <<duration(data->samples[0].size(), data->format.sampleRate) <<" seconds\n";


    for (int i = 0; i < data->format.channels;i++) {
        specter = analyzeSpectrum(data->samples[i], data->format.sampleRate, useWindow);
        if (!specter) {
            return;
        }

        auto peaks = detectPeaks(*specter, -60.0);

        std::cout << "\nDetected Peaks: " << peaks.size();

        for (const auto& p : peaks) {
            std::cout << "\nFrequency: " << p.frequency
                      << " Hz | Amplitude: " << p.amplitude
                      << " | dBFS: " << p.db;
        }

        std::cout<<"\n\n===========Channel "<< i+1<<"==========="
        <<"\nMean: "<<mean(data->samples[i])
        <<"\nRMS: "<<rms(data->samples[i])
        <<"\nPeak: "<<peak(data->samples[i])
        <<"\nDominant Frequency: "<<specter->dominantFrequency
        <<"\nPeak Spectral Amplitude: "<<peak(specter->amplitudes)
        <<"\nOriginal Size: "<<specter->originalSize
        <<"\nFFT size: "<<specter->fftSize
        <<"\nFrequency Bins: "<<specter->frequencies.size();



    }
}




int main() {
    analyzeAudio("chimes.wav", true);


}

