#include "SpectrogramWidget.h"

#include <QPainter>
#include <algorithm>

SpectrogramWidget::SpectrogramWidget(QWidget* parent)
    : QWidget(parent) {
    setMinimumHeight(250);
}

QColor SpectrogramWidget::heatmapColor(double v)const {
    v = std::clamp(v,0.0,1.0);
    //t = (v-a)/(b-a)
    //c = a + (b-a)t
    int r;
    int g;
    int b;
    double t;

    if (v >= 0.75) {
        t = (v-0.75)/ (1-0.75);

        r = 255;
        g = static_cast<int>(255 * t);
        b = 0;
    } else if (v >=0.5) {
        t = (v-0.5) / ( 0.75 - 0.5);

        r = 255;
        g = 0;
        b = static_cast<int>(255* (1 - t));
    } else if (v>=0.25) {
        t = (v-0.25) / ( 0.5 - 0.25);

        r = static_cast<int>(255 * t);
        g = 0;
        b = 255;
    } else  {
        t = (v-0) / ( 0.25 - 0);

        r = 0;
        g = 0;
        b = static_cast<int>(255 * t);
    }
return QColor(r,g,b) ;
}

void SpectrogramWidget::setSpectrogram(const stftData &data) {


    int W = static_cast<int>(data.times.size());
    int H = static_cast<int>(data.frequencies.size());

    if (W==0 || H == 0) {
        image = QImage();
        update();
        return;
    }
    if (static_cast<int> (data.amplitudes.size()) != W) {
        image = QImage();
        update();
        return;
    }
    for (auto& row: data.amplitudes) {
        if (static_cast<int>(row.size()) != H) {
            image = QImage();
            update();
            return;
        }
    }

    maxFrequency = data.frequencies.back();
    maxTime = data.times.back();



    this -> image  = QImage(W ,H,QImage::Format_RGB32);

    if (image.isNull()) {
        image = QImage();
        update();
        return;
    }



    for (int x = 0; x < W; x++){
        for (int y = 0; y < H; y++ ) {
            double db = std::clamp(amplitudeToDb(data.amplitudes[x][y],-120), -120.0, 0.0);

            double v = (db + 120) / 120;
            image.setPixelColor(x,H - 1 - y,heatmapColor(v));
        }
    }
    update();
}


void SpectrogramWidget::paintEvent(QPaintEvent *event) {
    QPainter painter (this);


    double left = 60;
    double right = 20;
    double top = 20;
    double bottom = 35;

    double W = width() - left - right;
    double H = height() - top - bottom;

    painter.fillRect(rect(),QColor(20,20,25));

    if (image.isNull()||maxTime <=0||maxFrequency<=0||W <= 0 || H <= 0 ) {
        return;
    }


    painter.drawImage(QRectF(left, top, W, H), image);
    painter.setPen(QColor(180, 180, 185));
    for (int i = 0; i <= 5 ; i++) {
        double t = i / 5.0 * maxTime;
        double x =  (t/ maxTime) * W + left;
        painter.drawText(x,H + bottom, QString::number(t, 'f', 2));

    }
    std::vector<double>freq = {0,5000,10000,15000,20000};
    for (double f : freq) {
        if (f > maxFrequency){continue;}
        double y = (1-f/maxFrequency) * H + top;

        painter.drawLine(left-10,y, left, y);
        painter.drawText(left - 30,y + 5, f!=0 ? QString::number(f / 1000) + "k" : QString::number(f/1000));

    }





}
