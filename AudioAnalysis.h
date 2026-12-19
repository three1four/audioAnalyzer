#pragma once
#include <vector>

double mean(const std::vector<double> &samples);
double meansq(const std::vector<double> &samples);
double peak(const std::vector<double> &samples);
double rms(const std::vector<double> &samples);
double duration (int sampleCount, int sampleRate);