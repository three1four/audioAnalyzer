#include <iostream>
#include "WavReader.h"
#include "AudioAnalysis.h"
#include "spectralAnalysis.h"
#include <complex>




int main() {
    std::vector<double> samples = {0, 0.5, 0, -0.5};


    auto coefficients = dft(samples);
    auto amplitudes = amplitudeSpectrum(coefficients);
    auto frequencies = frequencyAxis(samples.size(), 8000);

    for (std::size_t i = 0; i < amplitudes.size(); i++) {
        std::cout << frequencies[i] << " Hz: "
                  << amplitudes[i] << "\n";
    }

    std::cout << "Dominant frequency: "
              << dominantFrequency(amplitudes, frequencies)
              << " Hz\n";





















    /*auto data = readWav("chimes.wav");
    if (!data.has_value()) {
        return 1;
    }
    std::cout<<"\nChannel 1: \n";
    std::cout<<"Mean: "<<mean(data.value().samples[0])<<"\n";
    std::cout<<"Peak: "<<peak(data -> samples[0])<<"\n";
    std::cout<<"RMS: "<<rms(data -> samples[0])<<"\n\n";

    std::cout<<"Channel 2: \n";
    std::cout<<"Mean: "<<mean(data.value().samples[1])<<"\n";
    std::cout<<"Peak: "<<peak(data -> samples[1])<<"\n";
    std::cout<<"RMS: "<<rms(data -> samples[1])<<"\n";
    std::cout<<"\nDuration: "<<duration(data -> samples[1].size(), data -> format.sampleRate) <<" seconds\n";
    */

    return 0;
}

