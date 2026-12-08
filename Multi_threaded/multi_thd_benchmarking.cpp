#define STB_IMAGE_IMPLEMENTATION
#include "../third_party/stb_image.h"
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "../third_party/stb_image_write.h"
#include "image.h"
#include <cstdlib>
#include <cstdio>
#include <chrono>
#include <thread>
#include <vector>
#include <functional>

#include "multi_thd_operations/all_operation.hpp"

using namespace std;

/*=========================== Helpers =========================================*/

typedef std::chrono::steady_clock Clock;

double elapsed_ms(Clock::time_point a, Clock::time_point b)
{
    return std::chrono::duration<double, std::milli>(b - a).count();
}

void free_img(img *p)
{
    if (!p)
        return;
    free(p->pixels);
    free(p);
}

/*=================================== Color Inversion ===============================================*/

void benchmark_c_inversion(img *main_image)
{
    double total_time = 0;
    double times[10];

    int width = main_image->width;
    int height = main_image->height;
    int channels = main_image->channels;

    for (int run = 0; run < 11; run++)
    {
        img *c_inverted = (img *)malloc(sizeof(img));
        c_inverted->pixels = (unsigned char *)malloc((size_t)width * height * channels);
        c_inverted->width = width;
        c_inverted->height = height;
        c_inverted->channels = channels;

        int thread_partition;
        std::printf("\nEnter number of threads: ");
        scanf("%d", &thread_partition);
        if (thread_partition <= 0)
        {
            printf("\nInvalid number of threads.\n");
            break;
        }

        Clock::time_point start = Clock::now();

        long long total = (long long)width * height * channels;
        long long chunk = total / thread_partition;

        vector<thread> t;
        for (int i = 0; i < thread_partition - 1; i++)
        {
            t.emplace_back(c_inversion, c_inverted, main_image, chunk * i, chunk * (i + 1));
        }
        t.emplace_back(c_inversion, c_inverted, main_image, chunk * (thread_partition - 1), total);

        for (int i = 0; i < t.size(); i++)
        {
            t[i].join();
        }

        Clock::time_point end = Clock::now();

        double time = elapsed_ms(start, end);

        if (run > 0)
        {
            times[run - 1] = time;
            total_time += time;
        }

        printf("Run %d: %.4f ms\n", run + 1, time);

        free_img(c_inverted);
    }

    double average = total_time / 10.0;

    double MPixPs = (main_image->width * main_image->height) /
                    (average * 1000.0);

    printf("\nColor inversion Results\n");
    printf("Average Time: %.4f ms\n", average);
    printf("Throughput: %.4f MPix/s\n", MPixPs);
}
/*=================================== Normal Blur ===============================================*/

void benchmark_n_blur(img *main_image)
{
    double total_time = 0;
    double times[10];

    for (int run = 0; run < 11; run++)
    {
        img *blurred = (img *)malloc(sizeof(img));
        blurred->pixels = (unsigned char *)malloc((size_t)main_image->width * main_image->height * main_image->channels);
        blurred->width = main_image->width;
        blurred->height = main_image->height;
        blurred->channels = main_image->channels;

        img *tmp = (img *)calloc(1, sizeof(img));
        if (!tmp)
        {
            printf("Out of memory\n");
            break;
        }

        tmp->pixels = (unsigned char *)malloc((size_t)main_image->width * main_image->height * main_image->channels);

        if (!tmp->pixels)
        {
            printf("Out of memory\n");
            free(tmp);
            break;
        }

        tmp->width = main_image->width;
        tmp->height = main_image->height;
        tmp->channels = main_image->channels;

        int thread_partition;
        std::printf("\nEnter number of threads: ");
        scanf("%d", &thread_partition);
        if (thread_partition <= 0)
        {
            printf("\nInvalid number of threads.\n");
            break;
        }

        if (thread_partition > main_image->height)
            thread_partition = main_image->height;
        Clock::time_point start = Clock::now();

        n_blurring(blurred, main_image, 0, main_image->height);
        for (int i = 0; i < 9; i++)
        {
            int total_height = main_image->height;
            int chunk = total_height / thread_partition;

            vector<thread> t;
            for (int i = 0; i < thread_partition - 1; i++)
            {
                t.emplace_back(n_blurring, tmp, blurred, chunk * i, chunk * (i + 1));
            }
            t.emplace_back(n_blurring, tmp, blurred, chunk * (thread_partition - 1), total_height);

            for (int i = 0; i < t.size(); i++)
            {
                t[i].join();
            }

            unsigned char *temp = blurred->pixels;
            blurred->pixels = tmp->pixels;
            tmp->pixels = temp;
        }

        Clock::time_point end = Clock::now();

        double time = elapsed_ms(start, end);

        if (run > 0)
        {
            times[run - 1] = time;
            total_time += time;
        }

        printf("Run %d: %.4f ms\n", run + 1, time);

        free_img(blurred);

        free_img(tmp);
    }

    double average = total_time / 10.0;

    double MPixPs = (main_image->width * main_image->height) /
                    (average * 1000.0);

    printf("\nGaussian Blur Results\n");
    printf("Average Time: %.4f ms\n", average);
    printf("Throughput: %.4f MPix/s\n", MPixPs);
}

/*=================================== Circular Blur ===============================================*/

void benchmark_c_blur(img *main_image)
{
    double total_time = 0;
    double times[10];
    int width = main_image->width;
    int height = main_image->height;
    int channels = main_image->channels;

    for (int run = 0; run < 11; run++)
    {
        img *blurred = (img *)malloc(sizeof(img));
        blurred->pixels = (unsigned char *)malloc((size_t)width * height * channels);
        blurred->width = width;
        blurred->height = height;
        blurred->channels = channels;

        img *tmp = (img *)calloc(1, sizeof(img));
        tmp->pixels = (unsigned char *)malloc((size_t)width * height * channels);
        tmp->width = width;
        tmp->height = height;
        tmp->channels = channels;

        int thread_partition;
        std::printf("\nEnter number of threads: ");
        scanf("%d", &thread_partition);
        if (thread_partition <= 0)
        {
            printf("\nInvalid number of threads.\n");
            break;
        }

        if (thread_partition > height)
            thread_partition = height;

        Clock::time_point start = Clock::now();

        c_blurring(blurred, main_image, 0, main_image->height);
        for (int i = 0; i < 9; i++)
        {
            int total_height = main_image->height;
            int chunk = total_height / thread_partition;

            vector<thread> t;
            for (int i = 0; i < thread_partition - 1; i++)
            {
                t.emplace_back(c_blurring, tmp, blurred, chunk * i, chunk * (i + 1));
            }
            t.emplace_back(c_blurring, tmp, blurred, chunk * (thread_partition - 1), total_height);

            for (int i = 0; i < t.size(); i++)
            {
                t[i].join();
            }

            unsigned char *temp = blurred->pixels;
            blurred->pixels = tmp->pixels;
            tmp->pixels = temp;
        }
        Clock::time_point end = Clock::now();

        double time = elapsed_ms(start, end);

        if (run > 0)
        {
            times[run - 1] = time;
            total_time += time;
        }

        printf("Run %d: %.4f ms\n", run + 1, time);

        free_img(blurred);

        free_img(tmp);
    }

    double average = total_time / 10.0;

    double MPixPs = (main_image->width * main_image->height) /
                    (average * 1000.0);

    printf("\nCircular Blur Results\n");
    printf("Average Time: %.4f ms\n", average);
    printf("Throughput: %.4f MPix/s\n", MPixPs);
}

/*=================================== Grayscale ===============================================*/

void benchmark_grayscale(img *main_image)
{
    double total_time = 0;
    double times[10];
    int width = main_image->width;
    int height = main_image->height;
    int channels = main_image->channels;

    for (int run = 0; run < 11; run++)
    {
        img *grayscaled = (img *)calloc(1, sizeof(img));

        grayscaled->pixels = (unsigned char *)malloc(
            (size_t)width * height * 3);

        if (!grayscaled->pixels)
        {
            printf("Out of memory\n");
            free(grayscaled);
            break;
        }

        grayscaled->width = width;
        grayscaled->height = height;
        grayscaled->channels = 3;

        int thread_partition;
        std::printf("\nEnter number of threads: ");
        scanf("%d", &thread_partition);
        if (thread_partition <= 0)
        {
            printf("\nInvalid number of threads.\n");
            break;
        }

        Clock::time_point start = Clock::now();

        long long total = (long long)width * height;
        long long chunk = total / thread_partition;

        vector<thread> t;
        for (int i = 0; i < thread_partition - 1; i++)
        {
            t.emplace_back(grayscaling, grayscaled, main_image, chunk * i, chunk * (i + 1));
        }
        t.emplace_back(grayscaling, grayscaled, main_image, chunk * (thread_partition - 1), total);

        for (int i = 0; i < t.size(); i++)
        {
            t[i].join();
        }

        Clock::time_point end = Clock::now();

        double time = elapsed_ms(start, end);

        if (run > 0)
        {
            times[run - 1] = time;
            total_time += time;
        }

        printf("Run %d: %.4f ms\n", run + 1, time);

        free_img(grayscaled);
    }

    double average = total_time / 10.0;

    double MPixPs = (main_image->width * main_image->height) /
                    (average * 1000.0);

    printf("\nGrayscaling Results\n");
    printf("Average Time: %.4f ms\n", average);
    printf("Throughput: %.4f MPix/s\n", MPixPs);
}

/*================================================================================================*/

int main()
{
    int width, height, channels;

    // Load test.png as RGB (3 bytes per pixel)
    unsigned char *pixels = stbi_load("test.png", &width, &height, &channels, 3);
    if (!pixels)
    {
        std::printf("Failed to load: %s\n", stbi_failure_reason());
        return 1;
    }
    img *main_image = (img *)malloc(sizeof(img));
    main_image->width = width;
    main_image->height = height;
    main_image->channels = 3;
    main_image->pixels = pixels;
    std::printf("Loaded %d x %d image\n", width, height);

    /*==================================================  RUNNING  ==================================================*/

    benchmark_c_inversion(main_image);

    benchmark_n_blur(main_image);

    benchmark_c_blur(main_image);

    benchmark_grayscale(main_image);

    /*====================================================================================================*/

    free(main_image);
    stbi_image_free(pixels);
    printf("\n====================================================================\n");
    printf("\nProgram executed.\n");
    return 0;
}