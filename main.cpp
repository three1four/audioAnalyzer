#include <iostream>
#include "WavReader.h"
#include "AudioAnalysis.h"




int main() {

    auto data = readWav("test.wav");
    if (!data.has_value()) {
        return 1;
    }
    std::cout<<"Mean: "<<mean(data.value().samples)<<"\n";
    std::cout<<"Peak: "<<peak(data -> samples)<<"\n";
    std::cout<<"RMS: "<<rms(data -> samples)<<"\n";
    std::cout<<"Duration: "<<duration(data -> samples.size(), data -> format.sampleRate) <<" seconds\n";

    return 0;
}

