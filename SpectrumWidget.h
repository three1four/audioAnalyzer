#pragma once
#include <QWidget>
#include <vector>
#include <QPainter>
#include <algorithm>
#include <cmath>


class SpectrumWidget : public QWidget {
public:
    explicit SpectrumWidget(QWidget* parent = nullptr);

    void setSpectrum(const std::vector<double>& frequencies,const std::vector<double>& amplitudes);


protected:
    void paintEvent(QPaintEvent* event)override;



private:
    std::vector<double> frequencies;
    std::vector<double>amplitudes;


};
