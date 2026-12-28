# Audio Analyzer
A C++ desktop application that analyzes WAV files through time domain statistics, frequency spectrum analysis, and visualization through a spectrogram

Implements Discrete Fourier Transform(DFT), Fast Fourier Transform(FFT), and Short Time Fourier Transform(STFT) without external libraries

## Features
- Binary WAV file parser
- Support for 16-bit PCM mono and stereo audio
- Channel selection
- Time domain analysis : Mean, RMS, peak amplitude, and duration
- Recursive radix-2 FFT implementation
- Hann windowing and zero padding
- Dominant frequency and spectral peak
- Logarithmic frequency spectrum visualization 
- Color coded spectrogram visualization that uses linear RGB interpolation
- Spectrogram CSV export
- DFT and FFT benchmarking




## Screenshots
### Stereo Audio Analysis
<img width="995" height="792" alt="image" src="https://github.com/user-attachments/assets/c6ba5231-cfdb-4d1e-82bb-84a869b38f99" />


### 440 Hz Sine Wave Analysis
<img width="996" height="795" alt="image" src="https://github.com/user-attachments/assets/47ed9ff1-f864-4ac9-b790-4cec0af8faa1" />

## How it Works
### Audio Processing 
WAV files are parsed using binary file streams. The resulting audio samples are normalized and separated into individual channels to be analysed

### Frequency Analysis 
The Fast Fourier Transform (FFT) uses the recursive radix-2 Cooley-Turkey algorithm to transform the time-domain samples into the frequency domain.
Hann windowing reduces spectral leakage, while zero padding is used in order to satisfy the power-of-two input requirement of the algorithm


## Spectrogram
The STFT divides audio signal into overlapping frames of 1024 samples with a hop size of 512 samples.
Each frame is then transformed into the frequency domain, which produces a time-frequency amplitude matrix. 
Amplitudes are then converted to dBFS and mapped to RGB colors using linear interpolation.

## Visualization 
Custom Qt widgets render both graphs using QPainter and QImage without the use of external libraries

## Performance 
Recursive FFT reduces time complexity from O(N^2) to O(N logN)


Measurements:  
| Samples | DFT (ms) | FFT (ms) | Speedup |
|---:|---:|---:|---:|
| 256 | 3.081 | 0.277 | 11.1x |
| 512 | 11.655 | 0.488 | 23.9x |
| 1024 | 51.835 | 0.752 | 68.9x |
| 2048 | 186.161 | 1.231 | 151.2x |
| 4096 | 726.677 | 3.063 | 237.3x |
| 8192 | 2742.260 | 5.423 | 505.7x |

Results may vary depending on hardware and compiler settings

## Validation
Tested using mono and stereo WAV files, which included a generated sine wave with an amplitude of 0.5.

| Measurement | Expected | Calculated |
|---|---:|---:|
| Mean | 0 | 0 |
| RMS | 0.353553 | 0.353554 |
| Peak | 0.5 | 0.5 |
| Dominant Frequency | 440 Hz | 440.085 Hz |

Frequency discrepancy is due to FFT frequency resolution


Additional testing included channel switching, window resizing, file selection cancellation, and invalid WAV file rejection.


## Technologies
- C++20
- Qt 6 Widgets
- CMake
- C++ Standard Library
- Git

## Building and Running
Requirements: 

- C++20-compatible compiler
- CMake
- QT 6 with the Widgets module

1. Clone the repository
2. Open the project in a CMake-compatible IDE
3. Configure Qt installation path and a compatible compiler
4. Build and run the application
5. Select a supported WAV file

## Current Limitations
- Supports only 16-bit PCM mono and stereo WAV files
- Does not perform real-time audio processing
- Fixed STFT frame and hop sizes
- Spectrogram time labels represent STFT frame-start timestamps

## Motivation
Developed to explore C++, digital audio processing, algorithm optimization, and graphical data visualization. Inspired by my interest in music production.





