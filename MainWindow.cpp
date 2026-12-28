#include "MainWindow.h"
#include <QComboBox>
#include <QFileDialog>
#include <QVBoxLayout>
#include <QLabel>
#include <QFileInfo>
#include "AudioAnalysis.h"


MainWindow::MainWindow(QWidget *parent)
    :QWidget(parent) {
        setupUI();
        connectSignals();
        setWindowTitle("Audio Analyzer");
        resize(1000,700);



    }

void MainWindow::setupUI() {
    spectrumWidget = new SpectrumWidget(this);
    spectrogramWidget = new SpectrogramWidget(this);

    openButton = new QPushButton("Open WAV File");
    filePathLabel  = new QLabel("No audio file loaded");
    auto* layout = new QVBoxLayout(this);

    sampleRateLabel = new QLabel("Sample Rate: --");
    channelsLabel = new QLabel("Channels: --");
    durationLabel = new QLabel("Duration: --");

    channelSelector = new QComboBox();
    channelSelector->setEnabled(false);
    meanLabel = new QLabel("Mean: ");
    rmsLabel = new QLabel("RMS: ");
    peakLabel  = new QLabel("Peak: ");
    dominantFrequencyLabel = new QLabel("Dominant Frequency ");


    layout -> addWidget(openButton);
    layout -> addWidget(filePathLabel);

    layout ->addWidget(sampleRateLabel);
    layout -> addWidget(channelsLabel);
    layout -> addWidget(durationLabel);

    layout ->addWidget(channelSelector);

    layout ->addWidget(meanLabel);
    layout ->addWidget(rmsLabel);
    layout ->addWidget(peakLabel);
    layout ->addWidget(dominantFrequencyLabel);

    layout -> addWidget(spectrumWidget);


    layout -> addWidget(spectrogramWidget);
}


void MainWindow::openFile() {
    QString filePath = QFileDialog::getOpenFileName(this,
        "Open Audio File", "", "WAV Files (*.wav)");

    if (filePath.isEmpty()) {
        return;
    }
    auto tempAudio = readWav(filePath.toStdString());
    if (!tempAudio) {
        return;
    }
    audio = std::move(tempAudio);
    filePathLabel ->setText(QFileInfo(filePath).fileName());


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
}

void MainWindow::updateChannel(int index) {
    if (!audio || index < 0 || static_cast<std::size_t> (index) >= audio->samples.size()) {
        return;
    }
    const auto& samples = audio->samples[index];
    const auto sampleRate = audio->format.sampleRate;
    auto spectrum = analyzeSpectrum(samples, sampleRate, true);
    if (!spectrum) {
        spectrumWidget -> setSpectrum({},{});
        dominantFrequencyLabel->setText("Dominant Frequency: --");
        return;
    }

    auto spectroData = stft(samples,sampleRate, 1024,512);
    if (spectroData) {
        spectrogramWidget -> setSpectrogram(*spectroData);
    } else {
        spectrogramWidget -> setSpectrogram(stftData{});

    }
    spectrumWidget->setSpectrum(spectrum->frequencies, spectrum->amplitudes);

    meanLabel->setText(QString("Mean: %1").arg(mean(samples)) );
    rmsLabel -> setText(QString("RMS: %1").arg(rms(samples)) );
    peakLabel-> setText(QString("Peak: %1").arg(peak(samples)));
    dominantFrequencyLabel->setText(QString("Dominant Frequency: %1 Hz").arg(spectrum->dominantFrequency));






}
void MainWindow::connectSignals() {
    connect(openButton, &QPushButton::clicked, this, &MainWindow::openFile);


    connect(channelSelector, &QComboBox::currentIndexChanged, this, &MainWindow::updateChannel );
}
