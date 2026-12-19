#include <fstream>
#include <iostream>
#include <cstdint>
#include "WavReader.h";



template <typename T>
bool readValue(std::ifstream& file, T& value) {
    return static_cast<bool> (file.read(reinterpret_cast<char*> (&value), sizeof(T)));
}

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
        return false;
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
                std::vector<std::vector<double>>&samples,
                const wavFormat& audio) {

        if (audio.audioFormat != 1 ||
                audio.bitsPerSample != 16 ||
                audio.channels != 1 &&
                audio.channels != 2 ||
                audio.sampleRate == 0 ||
                audio.blockAlign != audio.channels * (audio.bitsPerSample/8) ||
                chunkSize % audio.blockAlign !=0) {
        std::cout << "Unsupported audio format\n";
        return false;
                }
    samples.resize(audio.channels);
    int32_t sampleCount = chunkSize / (audio.bitsPerSample/8);
    int16_t sample;

    for (auto& channel: samples) {
        channel.reserve(sampleCount/audio.channels); //reserve frame count
    }

    for (int i = 0; i <sampleCount;i++) {
        int channel = i % audio.channels;
        if (!readValue(file, sample)) {
            std::cout<<"Failed to read\n";
            return false;
        }
        double normalized = sample /32768.0;
        samples[channel].push_back(normalized);
    }

    return true;
}



std::optional <wavData> readWav(const std::string& filename) {
    std::ifstream file (filename, std::ios::binary);
    if (!readHeader(file)) {
        std::cout<<"Failed to read\n";
        return std::nullopt;
    }
    char buffer [4];

    std::string chunkID;
    uint32_t chunkSize;
    wavData data{};

    bool dataLoaded = false;
    while (file.read(buffer, 4)) {
        chunkID = std::string (buffer,4);
        std::cout <<"Found Chunk: "<<chunkID;

        if (!readValue(file, chunkSize)) {
            std::cout<<"\nFailed to read\n";
            return std::nullopt;
        }
        std::cout<<" ("<<chunkSize<<" bytes)\n";

        if (chunkID == "fmt ") {
            if (chunkSize < 16) {
                std::cout<<"Invalid chunk size\n";
                return std::nullopt;
            }
            if (!readFmt(file, data.format)) {
                std::cout<<"Failed to read\n";
                return std::nullopt;
            }

            if (!file.seekg(chunkSize - 16 +(chunkSize%2), std::ios::cur)) {
                std::cout<<"Failed to skip\n";
                return std::nullopt;
            }
        } else if (chunkID == "data") {
            if (!readSample(file, chunkSize, data.samples, data.format )) {
                return std::nullopt;
            }
            dataLoaded = true;
            break;
        }
        else {
            if (!file.seekg(chunkSize+(chunkSize%2), std::ios::cur) ){
                std::cout<<"Failed to skip chunk\n";
                return std::nullopt;
            }

        }
    }
    if (!dataLoaded) {
        std::cout<<"No audio data found\n";
        return std::nullopt;

    }
    return data; //explicitly uses std::move() to "transfer ownership"

}