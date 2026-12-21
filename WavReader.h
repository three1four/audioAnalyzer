#pragma once
#include <vector>
#include <cstdint>
#include <string>
#include <optional>
#include <fstream>
#include <iostream>





struct wavFormat{
    uint16_t audioFormat;
    uint16_t channels;
    uint32_t sampleRate;
    uint32_t byteRate;
    uint16_t blockAlign;
    uint16_t bitsPerSample;
};

struct wavData {
    wavFormat format;
    std::vector<std::vector<double>>samples; //2d Arr for stereo support
};


std::optional <wavData> readWav(const std::string& filename);