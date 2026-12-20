#include <iostream>
#include "WavReader.h"
#include "AudioAnalysis.h"
#include "SpectralAnalysis.h"
#include <complex>


std::vector<double> generateSine(
    double frequency,
    double amplitude,
    uint32_t sampleRate,
    std::size_t N
){
    if (sampleRate == 0 || N == 0) {
        return {};
    }
    std::vector<double>gen;
    gen.resize(N);
    double pi = std::numbers::pi;

    for (size_t i = 0; i < N;i++) {
        gen[i] = amplitude*(std::sin( (2*pi*frequency*i)/sampleRate));
    }

    return gen;

}





int main() {
    auto samples = generateSine(440.0,0.5,8000,800); //example

    auto hann = hannWindow(samples.size());
    auto window = applyWindow(samples, hann);
    double gain = mean(hann);

    auto coefficients = dft(window);
    auto amplitudes = amplitudeSpectrum(coefficients, gain);
    auto frequencies = frequencyAxis(samples.size(), 8000);

    std::cout << "Dominant frequency: "
              << dominantFrequency(amplitudes, frequencies)
              << " Hz\n";


    std::cout<<"Peak spectral amplitude: "
             <<peak(amplitudes)
             <<"\n";

    std::cout<<"RMS: " << rms(samples) << "\n";






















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

