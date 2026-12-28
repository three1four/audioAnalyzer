#pragma once
#include <QWidget>
#include <optional>
#include <QComboBox>
#include <QPushButton>
#include <QLabel>
#include <QVBoxLayout>

#include "SpectrumWidget.h"
#include "SpectrogramWidget.h"
#include "WavReader.h"

class MainWindow : public QWidget {
public:
    explicit MainWindow (QWidget* parent = nullptr);


private:
    std::optional <wavData> audio;

    QPushButton* openButton = nullptr;
    QLabel* filePathLabel = nullptr;
    QComboBox* channelSelector = nullptr;

    QLabel* sampleRateLabel = nullptr;
    QLabel* channelsLabel = nullptr;
    QLabel* durationLabel = nullptr;

    QLabel* meanLabel = nullptr;
    QLabel* rmsLabel = nullptr;
    QLabel* peakLabel  = nullptr;
    QLabel* dominantFrequencyLabel = nullptr;

    SpectrumWidget* spectrumWidget = nullptr;
    SpectrogramWidget* spectrogramWidget = nullptr;



    void setupUI();
    void connectSignals();
    void openFile();
    void updateChannel(int index);

};