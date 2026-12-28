#include "ExportCsv.h"
#include <fstream>
bool exportSpectrogram(const stftData& data, const std::string& filePath) {
    if (data.amplitudes.empty() || data.frequencies.empty() ||data.times.size()!= data.amplitudes.size() ) {
        return false;
    }
    for (const auto& row : data.amplitudes) {
        if (row.size() != data.frequencies.size()) {
            return false;
        }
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