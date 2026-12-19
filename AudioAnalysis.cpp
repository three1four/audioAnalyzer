#include <cmath>
#include <vector>
#include "AudioAnalysis.h"

double mean(const std::vector<double> &samples) {
    double sum = 0.0;
    if (samples.empty()) {
        return 0.0;
    }
    for (double sample : samples) {
        sum += sample;
    }

    return sum/samples.size();
}
double meansq(const std::vector<double> &samples) {
    double sum = 0.0;
    if (samples.empty()) {
        return 0.0;
    }
    for (double sample : samples) {
        sum += sample*sample;
    }

    return sum/samples.size();
}
double peak(const std::vector<double> &samples) {
    double max = 0.0;
    for (double sample: samples) {
        max = std::max(max, std::abs(sample));
    }

    return max;

}

double rms(const std::vector<double> &samples) {
    double rms = 0.0;
    rms = std::sqrt(meansq(samples));
    return rms;
}

double duration (int sampleCount, int sampleRate) {
    if (sampleRate <= 0 ) {
        return 0.0;
    }
    double duration = double(sampleCount)/sampleRate;

    return duration;
}