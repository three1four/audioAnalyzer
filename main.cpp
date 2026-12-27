#include <iostream>
#include "SpectralAnalysis.h"
#include "AudioAnalysis.h"
#include "WavReader.h"
#include "benchmark.h"
#include <fstream>
#include <Qapplication>
#include <QWidget>
#include <QPushButton>
#include <QLabel>
#include <QVBoxLayout>
#include <QFileDialog>
#include <QString>
#include <QComboBox>
#include "SpectrogramWidget.h"
#include "SpectrumWidget.h"


bool exportSpectrogram(const stftData& data, const std::string& filePath) {
    if (data.amplitudes.empty() || data.frequencies.empty() ||data.times.size()!= data.amplitudes.size() ) {
        return false;
    }
    std::ofstream file(filePath);
    if (!file.is_open()) {
        return false;
    }
    file<<"Frequency";
    for (double time: data.times) {
        file<<","<<time;
    }
    file<<"\n";
    for (std::size_t i = 0; i < data.frequencies.size();i++) {
        file<<data.frequencies[i];

        for (std::size_t k = 0; k < data.times.size();k++) {
            file<<","<<amplitudeToDb(data.amplitudes[k][i], -120.0);

        }
        file<<"\n";
    }

    file.close();
    return !file.fail();
}

void analyzeAudio(const std::string& filePath, bool useWindow) {
    std::optional<wavData> data = readWav(filePath);
    if (!data) {
        return;
    }

    std::optional <spectrumData> specter{};


    auto result = stft(data->samples[0], data->format.sampleRate, 1024, 512);

    if (!exportSpectrogram(*result, "chimes.csv")) {
        std::cerr << "Spectrogram export failed\n";
    }



    std::cout<<"===========Audio Information==========="
            <<"\nSample Rate: "<<data -> format.sampleRate
            <<"\nChannel Count: "<<data -> format.channels
            <<"\nDuration: " <<duration(data->samples[0].size(), data->format.sampleRate) <<" seconds\n";


    for (int i = 0; i < data->format.channels;i++) {
        specter = analyzeSpectrum(data->samples[i], data->format.sampleRate, useWindow);
        if (!specter) {
            return;
        }

        auto peaks = detectPeaks(*specter, -60.0);

        std::cout << "\nDetected Peaks: " << peaks.size();

        for (const auto& p : peaks) {
            std::cout << "\nFrequency: " << p.frequency
                      << " Hz | Amplitude: " << p.amplitude
                      << " | dBFS: " << p.db;
        }

        std::cout<<"\n\n===========Channel "<< i+1<<"==========="
        <<"\nMean: "<<mean(data->samples[i])
        <<"\nRMS: "<<rms(data->samples[i])
        <<"\nPeak: "<<peak(data->samples[i])
        <<"\nDominant Frequency: "<<specter->dominantFrequency
        <<"\nPeak Spectral Amplitude: "<<peak(specter->amplitudes)
        <<"\nOriginal Size: "<<specter->originalSize
        <<"\nFFT size: "<<specter->fftSize
        <<"\nFrequency Bins: "<<specter->frequencies.size();



    }
}




int main(int argc, char* argv[]) {
    QApplication app(argc, argv);

    QWidget window;
    auto* draw = new SpectrumWidget(&window);
    auto* gradient = new SpectrogramWidget(&window);

    std::optional <wavData> audio;
    std::optional <spectrumData> specter;

    auto* button = new QPushButton("Open WAV File");
    auto* label = new QLabel("No audio file loaded");
    auto* layout = new QVBoxLayout(&window);

    auto* sampleRateLabel = new QLabel("Sample Rate: --");
    auto* channelsLabel = new QLabel("Channels: --");
    auto* durationLabel = new QLabel("Duration: --");

    auto* channelSelector = new QComboBox();
    channelSelector->setEnabled(false);
    auto* meanLabel = new QLabel("Mean: ");
    auto* rmsLabel = new QLabel("RMS: ");
    auto* peakLabel  = new QLabel("Peak: ");
    auto* dominantFrequencyLabel = new QLabel("Dominant Frequency ");




    layout -> addWidget(button);
    layout -> addWidget(label);

    layout ->addWidget(sampleRateLabel);
    layout -> addWidget(channelsLabel);
    layout -> addWidget(durationLabel);

    layout ->addWidget(channelSelector);

    layout ->addWidget(meanLabel);
    layout ->addWidget(rmsLabel);
    layout ->addWidget(peakLabel);
    layout ->addWidget(dominantFrequencyLabel);

    layout -> addWidget(draw);


    layout -> addWidget(gradient);





    QObject::connect(button, &QPushButton::clicked, &window, [&window, &audio, label, sampleRateLabel, channelsLabel, durationLabel, channelSelector]{

        QString filePath = QFileDialog::getOpenFileName(&window,
        "Open Audio File", "", "WAV Files (*.wav)");

        if (filePath.isEmpty()) {
            return;
        }
            auto tempAudio = readWav(filePath.toStdString());
            if (!tempAudio) {
                return;
            }
            audio = std::move(tempAudio);
            label ->setText(filePath);


            channelSelector -> clear();
            if (audio->format.channels != 1) {
                channelSelector->addItem("Left");
                channelSelector->addItem("Right");
            } else {
                channelSelector ->addItem("Mono");
            }
            channelSelector ->setEnabled(true);

            sampleRateLabel->setText(QString("Sample Rate: %1 Hz").arg(audio->format.sampleRate));
            channelsLabel ->setText(QString("Channels: %1").arg(audio->format.channels));
            durationLabel ->setText(QString("Duration: %1 seconds").arg(duration(audio->samples[0].size(),audio->format.sampleRate)));
    });

    QObject::connect(channelSelector, &QComboBox::currentIndexChanged, &window, [&, meanLabel, rmsLabel, peakLabel](int index ) {
        if (!audio || index < 0 || static_cast<std::size_t> (index) >= audio->samples.size()) {
            return;
        }

        specter = analyzeSpectrum(audio->samples[index], audio->format.sampleRate, true);
        auto spectroData = stft(audio -> samples[index],audio -> format.sampleRate, 1024,512);
        if (spectroData) {
            gradient -> setSpectrogram(*spectroData);
        }
        if (!specter) {
            return;
        }

        draw->setSpectrum(specter->frequencies, specter->amplitudes);
        meanLabel->setText(QString("Mean: %1").arg(mean(audio->samples[index])));
        rmsLabel -> setText(QString("RMS: %1").arg(rms(audio->samples[index])));
        peakLabel-> setText(QString("Peak: %1").arg(peak(audio->samples[index])));
        dominantFrequencyLabel->setText(QString("Dominant Frequency: %1 Hz").arg(specter->dominantFrequency));


    });



    window.setWindowTitle("Audio Analyzer");
    window.resize(1000,700);
    window.show();

    return app.exec();


    //analyzeAudio("chimes.wav", true);


}

