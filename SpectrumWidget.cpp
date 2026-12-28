#include "SpectrumWidget.h"
#include "SpectralAnalysis.h"
#include <algorithm>
#include <cmath>
#include <QPainter>

SpectrumWidget::SpectrumWidget(QWidget* parent)
    : QWidget(parent) {
        setMinimumHeight(250);
    }

void SpectrumWidget::setSpectrum (const std::vector<double>& frequencies, const std::vector<double> &amplitudes) { //set values
    this -> frequencies = frequencies;
    this -> amplitudes = amplitudes;
    update();
}

void SpectrumWidget::paintEvent(QPaintEvent *event) {



    QPainter painter (this);
    painter.setRenderHint(QPainter::Antialiasing);

    painter.fillRect(rect(),QColor(20,20,25));

    if (frequencies.empty() || frequencies.size() != amplitudes.size() || frequencies.back() <= 0) {
        return;
    }

    const double maxF = frequencies.back();
    const double minF = 20.0;
    double left = 60;
    double right = 20;
    double top = 20;
    double bottom = 35;

    double W = width() - left - right;
    double H = height() - top - bottom;

    QPointF previousPoint;
    bool hasPrevious = false;
    if (maxF <= minF || W <= 0 || H <= 0) {
        return;
    }
    std::vector<double>ticks = {20,50,100,200,500,1000,2000,5000,10000,20000};
    painter.setPen(QColor(180, 180, 185));
    for (double f : ticks) {
        if (f < minF || f > maxF) {
            continue;
        }
        double x = ((std::log10(f / minF) / std::log10(maxF/minF)   ) * W) + left;
        painter.drawLine(x, top, x, height() - bottom  );

        if (f >= 1000) {
            f /= 1000;
            painter.drawText(x, H + bottom, QString::number(f) + "k");

        }else {
            painter.drawText(x, H + bottom, QString::number(f));
        }
    }
    for (int i = 0; i <= 120; i+=20) {
        double y = top + ((i / 120.0) * (H)) ;
        painter.drawLine(left, y, width() - right, y );
        painter.drawText( left - 30, y, i == 0 ? QString::number(i) : "-" + QString::number(i));
    }


    painter.setPen(Qt::cyan);





    for (std::size_t i = 0;i < frequencies.size();i++) {

        if (minF > frequencies[i]  ) {
            hasPrevious = false;
            continue;
        }

        double x = ((std::log10(frequencies[i] / minF) / std::log10(maxF/minF)   ) * W) + left ;
        double db = std::clamp( amplitudeToDb(amplitudes[i], -120), -120.0, 0.0);
        double y = ((-db/120.0) * H) + top;




        auto currentPoint = QPointF(x,y);

        if (hasPrevious) {
            painter.drawLine(previousPoint,currentPoint);


        }
        previousPoint = currentPoint;
        hasPrevious = true;
    }


}
