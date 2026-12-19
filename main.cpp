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

template <typename T>
bool readValue(std::ifstream& file, T& value) {
    return static_cast<bool> (file.read(reinterpret_cast<char*> (&value), sizeof(T)));
}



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
    std::vector<double>samples;
};



bool readHeader(std::ifstream & file) {

    if (!file.is_open()) {
        std::cout << "File failed to open!\n";
        return false;;
    }
    char buffer [4];

    if (!file.read(buffer, 4)) {
        return false;;
    }
    std::string chunkID(buffer, 4);

    if (chunkID != "RIFF") {
        std::cout <<"Invalid chunk identifier:";
        return false;;
    }
    std::cout <<"Chunk ID: "<<chunkID<<"\n";



    uint32_t chunkSize;
    if (!readValue(file, chunkSize)) {
        std::cout<<"File failed to read\n";
        return false;
    }
    std::cout <<"Chunk Size: " << chunkSize<<"\n";



    if (!file.read(buffer, 4)) {
        std::cout << "Failed to read\n";
        return false;
    }
    std::string format(buffer, 4);

    if (format != "WAVE") {
        std::cout<<"Invalid format\n";
        return false;
    }
    std::cout<<"Format: " << format<<"\n";

    return true;
}

bool readFmt(std::ifstream &file, wavFormat& audio) {
    if (!readValue(file, audio.audioFormat)||
                !readValue(file, audio.channels) ||
                !readValue(file, audio.sampleRate) ||
                !readValue(file, audio.byteRate) ||
                !readValue(file, audio.blockAlign) ||
                !readValue(file, audio.bitsPerSample) ) {
        std::cout<<"Failed to read properties\n";
        return false;}

    std::cout<<"Audio Format: " <<audio.audioFormat<<"\n";
    std::cout<<"Channels: "<<audio.channels<<"\n";
    std::cout<<"Sample Rate: "<<audio.sampleRate<<"\n";
    std::cout<<"Byte Rate: " << audio.byteRate<<"\n";
    std::cout<<"Block Alignment: "<<audio.blockAlign<<"\n";
    std::cout<<"Bits Per Sample: "<<audio.bitsPerSample<<"\n";

    return true;
}

bool readSample(std::ifstream &file,
                uint32_t chunkSize,
                std::vector<double>&samples,
                const wavFormat& audio) {

    if (audio.audioFormat != 1 ||
                audio.bitsPerSample != 16 ||
                audio.channels != 1 ||
                audio.sampleRate == 0 ||
                audio.blockAlign !=2 ||
                chunkSize %2 !=0) {
        std::cout << "Unsupported audio format\n";
        return false;
                }

        int32_t sampleCount = chunkSize / 2;
        samples.reserve(sampleCount);
        int16_t sample;

        for (int i = 0; i <sampleCount;i++) {
            if (!readValue(file, sample)) {
                std::cout<<"Failed to read\n";
                return false;
            }

            double normalized = sample /32768.0;
            samples.push_back(normalized);
        }

    return true;
}


void readWav(const std::string& filename) {
    std::ifstream file (filename, std::ios::binary);
    if (!readHeader(file)) {
        std::cout<<"Failed to read\n";
        return;
    }
    char buffer [4];

    std::string chunkID;
    uint32_t chunkSize;

    //wavFormat audio{};
    wavData data{};
    bool dataLoaded = false;
    while (file.read(buffer, 4)) {
        chunkID = std::string (buffer,4);
        std::cout <<"Found Chunk: "<<chunkID;

        if (!readValue(file, chunkSize)) {
            std::cout<<"\nFailed to read\n";
            return;
        }
        std::cout<<" ("<<chunkSize<<" bytes)\n";

        if (chunkID == "fmt ") {
            if (chunkSize < 16) {
                std::cout<<"Invalid chunk size\n";
                return;
            }
            if (!readFmt(file, data.format)) {
                std::cout<<"Failed to read\n";
                return;
            }

            if (!file.seekg(chunkSize - 16 +(chunkSize%2), std::ios::cur)) {
                std::cout<<"Failed to skip\n";
                return;
            }
        } else if (chunkID == "data") {
            if (!readSample(file, chunkSize, data.samples, data.format )) {
                return;
            }
            dataLoaded = true;
            break;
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
    std::cout<<"Mean: "<<mean(data.samples)<<"\n";
    std::cout<<"Peak: "<<peak(data.samples)<<"\n";
    std::cout<<"RMS: "<<rms(data.samples)<<"\n";
    std::cout<<"Duration: "<<duration(data.samples.size(), data.format.sampleRate) <<" seconds\n";

    }



int main() {
    readWav("test.wav");

    return 0;
}

/*
 Expected Output:
 Property	Expected
Audio format	1
Channels	    1
Sample rate	  44100
Byte rate	88200
Block alignment	2
Bits per sample	16
Data chunk size	88200
Mean	0
Peak	0.5
RMS	≈ 0.353553
Duration	1 second
 */