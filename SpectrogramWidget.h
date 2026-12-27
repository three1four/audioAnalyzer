#pragma once
#include <QWidget>
#include <QImage>
#include "SpectralAnalysis.h"

class SpectrogramWidget : public QWidget {

public:
    explicit SpectrogramWidget(QWidget* parent = nullptr);

    void setSpectrogram(const stftData& data);




protected:
    void paintEvent(QPaintEvent *event) override;

private:
    double maxFrequency = 0.0;
    double maxTime = 0.0;
    QImage image;
    QColor heatmapColor(double v)const;

};