#include <iostream>
#include "WavReader.h"
#include "AudioAnalysis.h"




int main() {

    auto data = readWav("chimes.wav");
    if (!data.has_value()) {
        return 1;
    }
    std::cout<<"\nChannel 1: \n";
    std::cout<<"Mean: "<<mean(data.value().samples[0])<<"\n";
    std::cout<<"Peak: "<<peak(data -> samples[0])<<"\n";
    std::cout<<"RMS: "<<rms(data -> samples[0])<<"\n\n";

    std::cout<<"Channel 2: \n";
    std::cout<<"Mean: "<<mean(data.value().samples[1])<<"\n";
    std::cout<<"Peak: "<<peak(data -> samples[1])<<"\n";
    std::cout<<"RMS: "<<rms(data -> samples[1])<<"\n";
    std::cout<<"\nDuration: "<<duration(data -> samples[1].size(), data -> format.sampleRate) <<" seconds\n";


    return 0;
}

