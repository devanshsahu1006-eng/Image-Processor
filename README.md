# Image-Processor

## Task
- Implement some basic visual effects on a given image and generate a image (with time, more effect may be added).
- Following are the effect :
  - Make the color inverted image
  - Make gaussian blurred image
  - Make ring blurred image
  - Add grayscale effect


## Effects
| Effect | Kind | Status |
|---|---|---|
| Color inversion | per pixel | single- and multi-threaded |
| Grayscale | per pixel | single- and multi-threaded |
| Gaussian blur (3x3, 10 passes) | neighbourhood | single- and multi-threaded |
| Ring blur (3x3, centre excluded, 10 passes) | neighbourhood | single- and multi-threaded |

    
## Goals
- [x] Load and save images (stb_image)
- [x] `img` struct: width, height, channels, raw pixel buffer
- [x] Color inversion
- [x] Gaussian blur (3x3, repeated passes)
- [x] Ring blur (3x3, center excluded)
- [x] Grayscale
- [ ] Brightness, threshold
- [x] Timing and single-threaded baseline
- [x] Multithreading
- [ ] SIMD
- [ ] Dithering, FFT
- [ ] Effect pipeline

## Layout
```
image.h is copied into each folder
Single_threaded/    one thread: main menu, benchmark, operations/
Multi_threaded/     threaded effects: main menu, benchmark, check.cpp
third_party/        stb_image, stb_image_write
input/              test images
```

## Build and run
Tested with g++ on WSL/Ubuntu. On Windows, MSYS2 UCRT64 g++ works with the
same commands. Each program reads `test.png` from the current folder and
writes its results to `output/`, so run it from inside its own folder.

Single-threaded:
```
cd Single_threaded
mkdir -p output build
g++ -std=c++17 -O0 main.cpp -o build/main
g++ -std=c++17 -O0 benchmarking.cpp -o build/benchmarking
./build/main
```

Multi-threaded:
```
cd Multi_threaded
mkdir -p output build
g++ -std=c++17 -O0 -pthread main.cpp -o build/main
g++ -std=c++17 -O0 -pthread multi_thd_benchmarking.cpp -o build/benchmarking
./build/main
```
NOTE: We run it using `-O0` to get result without compiler optimization. So change it to `-O2` to improve the code speed.
Always build with `-O2`: an unoptimized build is about 3x slower and makes
benchmark numbers meaningless.


## Benchmarks
Environment: _fill in: CPU, cores, OS/WSL, g++ version, `-O2`, image size_

One run = _fill in: how many passes per effect_. Median of 10 runs after one
warmup run.

| Effect | 1 thread (ms) | 2 threads | 4 threads | 8 threads | Speedup at 4 |
|---|---|---|---|---|---|
| Invert |6.72 |3.92 | | | |
| Grayscale |6.66 |2.77 | | | |
| Gaussian blur |206.29 |132.37 | | | |
| Ring blur |213.20 |119.44 | | | |

## Notes
- Image files are decoded into raw pixels (and encoded back) by stb_image
  and stb_image_write. The effects are written from scratch.
- Each image is an `img` struct holding `width`, `height`, `channels`
  (always 3 here: R, G, B) and `pixels`, a flat array of bytes.
- The byte for column `x`, row `y`, channel `c` is at index
  `(y * width + x) * channels + c`.

## Reference 
[Additional library](https://github.com/nothings/stb/) has be taken from the given repo.
