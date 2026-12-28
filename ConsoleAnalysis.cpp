#include "ConsoleAnalysis.h"
#include <optional>
#include <iostream>
#include "AudioAnalysis.h"
#include "ExportCsv.h"
#include "SpectralAnalysis.h"
#include "WavReader.h"

void analyzeAudio(const std::string& filePath, bool useWindow) {
    std::optional<wavData> data = readWav(filePath);
    if (!data || data->samples.empty()) {
        return;
    }



    auto result = stft(data->samples[0], data->format.sampleRate, 1024, 512);

    if (!result || !exportSpectrogram(*result, "spectrogram.csv")) {
        std::cerr << "Spectrogram export failed\n";
    }



    std::cout<<"===========Audio Information==========="
            <<"\nSample Rate: "<<data -> format.sampleRate
            <<"\nChannel Count: "<<data -> format.channels
            <<"\nDuration: " <<duration(data->samples[0].size(), data->format.sampleRate) <<" seconds\n";


    for (int i = 0; i < data->format.channels;i++) {
        auto spectrum = analyzeSpectrum(data->samples[i], data->format.sampleRate, useWindow);
        if (!spectrum) {
            return;
        }

        auto peaks = detectPeaks(*spectrum, -60.0);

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
        <<"\nDominant Frequency: "<<spectrum->dominantFrequency
        <<"\nPeak Spectral Amplitude: "<<peak(spectrum->amplitudes)
        <<"\nOriginal Size: "<<spectrum->originalSize
        <<"\nFFT size: "<<spectrum->fftSize
        <<"\nFrequency Bins: "<<spectrum->frequencies.size();



    }
}
