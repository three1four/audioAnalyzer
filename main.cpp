#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>
#include <fstream>
#include <cstdint>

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

struct wavFormat{
    uint16_t audioFormat;
    uint16_t channels;
    uint32_t sampleRate;
    uint32_t byteRate;
    uint16_t blockAlign;
    uint16_t bitsPerSample;
};

void readWav(const std::string& filename) {
    std::ifstream file (filename, std::ios::binary);

    if (!file.is_open()) {
        std::cout << "File failed to open!\n";
        return;
    }
    char buffer [4];

    if (!file.read(buffer, 4)) {
        return;
    }
    std::string chunkID(buffer, 4);

    if (chunkID != "RIFF") {
        std::cout <<"Invalid chunk identifier:";
        return;
    }

    std::cout <<"Chunk ID: "<<chunkID<<"\n";




    uint32_t chunkSize;

    if (!file.read(reinterpret_cast<char*>(&chunkSize), 4)) {
        std::cout<<"File failed to read\n";
        return;
    }

    std::cout <<"Chunk Size: " << chunkSize<<"\n";






    if (!file.read(buffer, 4)) {
        std::cout << "Failed to read\n";
       return;
    }
    std::string format(buffer, 4);

    if (format != "WAVE") {
        std::cout<<"Invalid format\n";
        return;
    }

        std::cout<<"Format: " << format<<"\n";




    wavFormat audio{};
    std::vector<double>samples;
    bool dataLoaded = false;

    while (file.read(buffer, 4)) {
        chunkID = std::string (buffer,4);
        std::cout <<"Found Chunk: "<<chunkID;

        if (!file.read(reinterpret_cast<char*>(& chunkSize), 4)) {
            std::cout<<"\nFailed to read\n";
            return;
        }
        std::cout<<" ("<<chunkSize<<" bytes)\n";

        if (chunkID == "fmt ") {
            if (chunkSize < 16) {
                std::cout<<"Invalid chunk size\n";
                return;
            }
            if (!file.read(reinterpret_cast<char*>(&audio.audioFormat), 2)) {
                std::cout<<"Failed to read";
                return;
            }
            std::cout<<"Audio Format: " <<audio.audioFormat<<"\n";


            if (!file.read(reinterpret_cast<char*>(&audio.channels), 2)) {
                std::cout<<"Failed to read";
                return;
            }
            std::cout<<"Channels: " <<audio.channels<<"\n";

            if (!file.read(reinterpret_cast<char*>(&audio.sampleRate), 4)) {
                std::cout<<"Failed to read";
                return;
            }
            std::cout<<"Sample Rate: "<<audio.sampleRate<<"\n";


            if (!file.read(reinterpret_cast<char*>(&audio.byteRate), 4)) {
                std::cout<<"Failed to read";
                return;
            }
            std::cout<<"Byte Rate: " << audio.byteRate<<"\n";


            if (!file.read(reinterpret_cast<char*>(&audio.blockAlign), 2)) {
                std::cout<<"Failed to read";
                return;
            }
            std::cout<<"Block Alignment: "<<audio.blockAlign<<"\n";


            if (!file.read(reinterpret_cast<char*>(&audio.bitsPerSample), 2)) {
                std::cout<<"Failed to read";
                return;
            }
            std::cout<<"Bits Per Sample: "<<audio.bitsPerSample<<"\n";

            if (!file.seekg(chunkSize - 16 +(chunkSize%2), std::ios::cur)) {
                std::cout<<"Failed to skip\n";
                return;
            }
        } else if (chunkID == "data") {
            if (audio.audioFormat == 1 && audio.bitsPerSample == 16 && audio.channels == 1 && audio.sampleRate != 0 && audio.blockAlign ==2 && chunkSize %2 ==0) {
                int32_t sampleCount = chunkSize / 2;
                samples.reserve(sampleCount);
                int16_t sample;

                for (int i = 0; i <sampleCount;i++) {
                    if (!file.read(reinterpret_cast<char*>(&sample), 2)) {
                        std::cout<<"Failed to read\n";
                        return;
                    }
                    double normalized = sample /32768.0;
                    samples.push_back(normalized);
                }
                dataLoaded = true;
                break;
            }
                std::cout<<"Unsupported audio format\n";
                return;

            }
        else {
            if (!file.seekg(chunkSize+(chunkSize%2), std::ios::cur) ){
                std::cout<<"Failed to skip chunk\n";
                return;
        }

        }
    }
    if (!dataLoaded) {
        std::cout<<"No audio data found\n";
        return;
    }
    std::cout<<"Mean: "<<mean(samples)<<"\n";
    std::cout<<"Peak: "<<peak(samples)<<"\n";
    std::cout<<"RMS: "<<rms(samples)<<"\n";
    std::cout<<"Duration: "<<duration(samples.size(), audio.sampleRate)<<" seconds\n";


    }



int main() {
    readWav("test.wav");
    return 0;
}
