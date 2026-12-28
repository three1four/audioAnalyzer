#include "benchmark.h"
#include "SpectralAnalysis.h"



std::optional <double> maxCoefficientError(const std::vector<std::complex<double>>& fftResults, //measures error when comparing fft and dft
                            const std::vector<std::complex<double>>& dftResults) {
    if (fftResults.size() != dftResults.size() || fftResults.empty()) {
        return std::nullopt;
    }
    double maxError = 0;
    std::complex<double>difference;

    for (std::size_t i = 0;i < fftResults.size();i++ ) {
        difference = fftResults[i] - dftResults[i];


        maxError = std::max(maxError, std::abs(difference));

    }
    return maxError;
}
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
void test(std::size_t N) {
    auto samples = generateSine(440,0.5,8192,N); //example
    auto prepared = prepareFftInput(samples);


    auto start = std::chrono::steady_clock::now();
    auto dftResults = dft(samples);
    auto end = std::chrono::steady_clock::now();

    std::chrono::duration<double, std::milli> duration1= end - start;


    start = std::chrono::steady_clock::now();
    auto fftResults = fft(prepared);
    end = std::chrono::steady_clock::now();

    std::chrono::duration<double, std::milli> duration2 = end - start;

    auto maxError = maxCoefficientError(fftResults, dftResults);

    if (maxError) {
        std::cout<<"Sample Count: " << samples.size() << "\n"
                << "DFT execution time: " << duration1.count() << " ms\n"
                <<"FFT execution time: " << duration2.count() << " ms\n"
                <<"Speedup: " << duration1.count() / duration2.count() << "x\n";

        std::cout<<"Maximum Error: " << *maxError<<"\n\n";
    } else {
        std::cout<<"Invalid\n";
    }
}
void benchmark() {
    for (int i = 256; i <= 8192; i*=2) {
        test(i);
    }

}