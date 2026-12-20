#include "SpectralAnalysis.h"

std::vector<double> amplitudeSpectrum(const std::vector<std::complex<double>>& coefficients, double gain) {
        if (coefficients.empty() || gain <=0) {
            return {};
        }
        std::vector<double>amp;



        std::size_t N = coefficients.size();
        std::size_t retain = N / 2 + 1;
        amp.resize(retain);
        size_t nyquist = N / 2;


        for (std::size_t i = 0;i<retain;i++) {
            bool isNyquist =(N % 2 == 0 && i == nyquist);

            amp[i] = (std::abs(coefficients[i])/coefficients.size())/gain ;
            if (i!=0 && !isNyquist) {
                amp[i] = 2*amp[i];
            }
        }


        return amp;
}




std::vector<double> magnitudeSpectrum (const std::vector<std::complex<double>>& coefficients) {
    std::vector<double>mag;
    mag.resize(coefficients.size());


    for (std::size_t i = 0; i < coefficients.size();i++) {
        mag[i] = std::abs(coefficients[i]);
    }
    return mag;
}


std::complex <double> dftBin (const std::vector<double>& samples, std::size_t k) {
    std::complex<double> acc = std::complex<double>(0,0);
        for (std::size_t n  = 0; n < samples.size();n++) {
            double euler = (2*std::numbers::pi*k*n)/samples.size();
            std::complex rotation(std::cos(euler), - std::sin(euler));
            acc += samples[n] * (rotation);
        }

    return acc;
}


std::vector <std::complex<double>> dft (const std::vector<double>& samples) {

    std::vector<std::complex<double>> results;
    results.resize(samples.size());

    for (std::size_t k = 0; k<samples.size();k++) {
        results[k] = dftBin(samples, k);
    }



    return results;



}
std::vector<double> frequencyAxis(std::size_t N, uint32_t sampleRate) {
    if (sampleRate == 0 || N == 0) {
        return {};
    }
    std::size_t retain = N / 2 + 1;
    std::vector<double>freq;
    freq.resize(retain);
    double resolution = static_cast<double> (sampleRate)/N;

    for (size_t i = 0;i<retain;i++) {

        freq[i] =resolution * i;

    }

    return freq;
}

double dominantFrequency(const std::vector<double>& amplitude, const std::vector<double>& frequency) {
    if (amplitude.size()<2 ||
        amplitude.size()!= frequency.size()) {
        return 0.0;
        }
    std::size_t maxIndex = 1;

    for (int i = 1;i<amplitude.size();i++) {
        if (amplitude[i] > amplitude[maxIndex]) {
            maxIndex = i;
        }
    }
    if (frequency[maxIndex] < 1e-10) {
        return 0.0;
    }
    return frequency[maxIndex];

}


std::vector<double> hannWindow(std::size_t N) { //hannes :(
    if (N == 0) {
        return {};
    }
    if (N ==1) {
        return {1.0};
    }

    std::vector <double> hannes;
    hannes.resize(N);
    double pi = std::numbers::pi;

    for (size_t i = 0; i < N ;i++) {
        hannes[i] = 0.5 * (1 - std::cos(2*pi*i/(N-1)) );

    }
    return hannes;

}

std::vector<double>applyWindow(const std::vector<double>& samples, const std::vector<double>& window) {

    if (samples.size()!= window.size() ) {
        return {};
    }
    std::vector<double> applied;
    applied.resize(samples.size());

    for (std::size_t i=0;i<samples.size();i++) {

        applied[i] = samples[i] * window[i];
    }
    return applied;
}