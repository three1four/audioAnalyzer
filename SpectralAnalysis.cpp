#include "SpectralAnalysis.h"

#include <algorithm>

#include "AudioAnalysis.h"

std::vector<double> amplitudeSpectrum(const std::vector<std::complex<double>>& coefficients, double gain, std::size_t originalSize) {
        if (coefficients.empty() || gain <=0) {
            return {};
        }
        if (originalSize > coefficients.size() || originalSize == 0) {
            return {};
        }
        std::vector<double>amp;



        std::size_t N = coefficients.size();
        std::size_t retain = N / 2 + 1;
        amp.resize(retain);
        size_t nyquist = N / 2;


        for (std::size_t i = 0;i<retain;i++) {
            bool isNyquist =(N % 2 == 0 && i == nyquist);

            amp[i] = (std::abs(coefficients[i])/originalSize)/gain ;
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

std::size_t nextPowerOfTwo(std::size_t N) {
    if (N==0) {
        return N;
    }
    std::size_t compare = 1;

    while (compare < N) {
        if (compare > std::numeric_limits<std::size_t>::max() / 2) { //max
            return 0;
        }
        compare <<= 1;



    }
    return compare;
}


std::vector<std::complex<double>> prepareFftInput(const std::vector<double>& samples) {
    std::size_t N = nextPowerOfTwo(samples.size());
    if (N == 0) {
        return {};
    }
    std::vector<std::complex<double>> valid;
    valid.resize(N);

    for (std::size_t i = 0;i<samples.size();i++) {
        valid[i] = std::complex<double>(samples[i], 0);
    }
    return valid;



}


bool isPowerOfTwo(std::size_t N) {
    return N!=0 && ( (N-1) & N ) == 0; //validate power of two. if power of two, (n-1) & n produces 0 (bitwise operation)
}



std::vector<std::complex<double>> fft(const std::vector<std::complex<double>>& samples) {
    std::size_t N = samples.size();
    if (!isPowerOfTwo(N)) {
        return {};
    }
    if (N == 1) {
        return samples;
    }
    std::vector<std::complex<double>> even;
    std::vector<std::complex<double>> odd;

    even.resize(N/2);
    odd.resize(N/2);

    for (std::size_t i = 0; i<N / 2;i++) {
        even[i] = samples[2*i];
        odd[i] = samples[2*i+1];
    }
    auto e = fft(even);

    auto o = fft(odd);


    std::vector<std::complex<double>> results;
    results.resize(N);
    double pi = std::numbers::pi;


    for (std::size_t k = 0; k< N / 2; k++) {
        double theta = 2*pi*k/N;
        std::complex twiddle (std::cos(theta), -std::sin(theta));

        auto t = twiddle * o[k];

        results[k] = e[k] + t;
        results[k + N / 2] = e[k] - t;

    }
    return results;

}

std::optional<spectrumData> analyzeSpectrum(const std::vector<double>& samples,uint32_t sampleRate,bool useWindow) {
    if (sampleRate == 0 || samples.empty()) {
        return std::nullopt;
    }
    spectrumData data {};

    double gain = 1;
    std::vector<double>applied = samples;
    if (useWindow) {
        auto window = hannWindow(applied.size());
        gain = mean(window);
        applied = applyWindow(samples, window);
    }
    if (gain <= 0 || applied.empty()) {
        return std::nullopt;
    }
    std::vector<std::complex<double>> fftCoefficients = prepareFftInput(applied);
    fftCoefficients = fft(fftCoefficients);

    if (fftCoefficients.empty()) {
        return std::nullopt;
    }



    data.originalSize = samples.size();
    data.fftSize = fftCoefficients.size();
    data.frequencies = frequencyAxis(fftCoefficients.size(), sampleRate);
    data.amplitudes = amplitudeSpectrum(fftCoefficients,gain, data.originalSize);

    if (data.amplitudes.size() != data.frequencies.size() || data.amplitudes.empty()) {
        return std::nullopt;
    }

    data.dominantFrequency = dominantFrequency(data.amplitudes, data.frequencies);



    return data;
}

double amplitudeToDb(double amplitude, double floorDb) {
        if (amplitude <= 0) {
            return floorDb;
        }
        double db = 20*std::log10(amplitude);
        return std::max(floorDb, db);
}

std::vector<double> decibelSpectrum(const std::vector<double>& amplitudes, double floorDb) {
std::vector<double> dbSpectrum(amplitudes.size());

    for (std::size_t i = 0;i<amplitudes.size();i++) {
        dbSpectrum[i] = amplitudeToDb(amplitudes[i], floorDb);
    }
        return dbSpectrum;
}

std::vector<spectralPeak> detectPeaks(const spectrumData& data, double thresholdDb) {

    if (data.frequencies.size() != data.amplitudes.size() || data.frequencies.size() < 3) {
        return {};
    }

    std::vector<spectralPeak> peak;

    for (std::size_t i = 1;i<data.amplitudes.size() - 1;i++) {
        if (data.amplitudes[i] > data.amplitudes[i-1] && data.amplitudes[i] > data.amplitudes[i+1]) {
            double db = amplitudeToDb(data.amplitudes[i], -120.0);
            if (db >= thresholdDb) {
                peak.push_back( {data.frequencies[i],data.amplitudes[i],db});
            }



        }


    }
    return peak;

}

std::vector<double> extractFrame(const std::vector<double>& samples, std::size_t start, std::size_t frameSize) {
    if (frameSize == 0 || start >= samples.size()) {
        return{};
    }


    std::vector<double>extract;
    extract.resize(frameSize);

    for (std::size_t i = 0 ;i < frameSize;i++) {
        if (i >= samples.size() - start) {
            break;
        }
        extract [i] = samples[start + i];

    }

    return extract;
}

std::optional <stftData> stft( const std::vector<double>& samples, uint32_t sampleRate, std::size_t frameSize, std::size_t hopSize ) {
        if (samples.empty() || sampleRate == 0 || frameSize == 0 || hopSize == 0 || hopSize > frameSize) {
            return std::nullopt;
        }

        stftData data {};
        data.frameSize = frameSize;
        data.hopSize = hopSize;

        for (std::size_t i = 0; i <samples.size(); i += hopSize) {
            std::vector<double> extract = extractFrame(samples, i, frameSize);
            std::optional<spectrumData> analyzed  = analyzeSpectrum(extract, sampleRate, true);
            if (!analyzed) {
                return std::nullopt;
            }
            if (i == 0) {
                data.frequencies = analyzed->frequencies;
            }
            double time = static_cast<double>(i)/sampleRate;

            data.times.push_back(time);
            data.amplitudes.push_back((analyzed->amplitudes));

        }
    return data;



}
