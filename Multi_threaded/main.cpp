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
    main_image->channels = channels;
    main_image->pixels = pixels;
    std::printf("Loaded %d x %d image\n", width, height);
    int choice;

    // Declaring color inverted image
    img *c_inverted = (img *)malloc(sizeof(img));
    if (!c_inverted)
    {
        printf("Failed to allocate memory to inverted image.\n");
        return 1;
    }
    c_inverted->width = 0;
    c_inverted->pixels = NULL;

    // Declaring of gaussian blurred img
    img *n_blurred = (img *)malloc(sizeof(img));
    if (!n_blurred)
    {
        printf("Failed to allocate memory to n_blurred image.\n");
        return 1;
    }
    n_blurred->width = 0;
    n_blurred->pixels = NULL;

    // Declaring of c blurred img
    img *c_blurred = (img *)malloc(sizeof(img));
    if (!c_blurred)
    {
        printf("Failed to allocate memory to c_blurred image.\n");
        return 1;
    }
    c_blurred->width = 0;
    c_blurred->pixels = NULL;

    // Declaring of grayscaled img
    img *grayscaled = (img *)malloc(sizeof(img));
    if (!grayscaled)
    {
        printf("Failed to allocate memory to grayscaled image.\n");
        return 1;
    }
    grayscaled->width = 0;
    grayscaled->pixels = NULL;

    bool running = true;
    while (running)
    {
        printf("\n1. To invert the color. \n2. Make image blur \n3. Make image circular blur \n4. Make image grayscaled \n5. Exit the program. \n ");
        printf("Enter choice: ");
        scanf("%d", &choice);
        switch (choice)
        {
        case 1:

            if (c_inverted->width)
            {
                printf("Already implemented.\n");
                break;
            }

            c_inverted->pixels = (unsigned char *)malloc((size_t)width * height * channels);

            if (!c_inverted->pixels)
            {
                printf("Memory allocation failed.\n");
                break;
            }

            c_inverted->width = width;
            c_inverted->height = height;
            c_inverted->channels = channels;

            {
                int thread_partition;
                std::printf("Enter number of threads: ");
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

                stbi_write_png("output/c_invert_img.png", width, height, 3, c_inverted->pixels, width * 3);

                if (c_inverted)
                    printf("Color Inverted image saved as c_invert_img.png\n");

                float MPixPs = (width * height) / (time * 1000);
                printf("\nColor Inversion Time: %.4f ms\n", time);
                printf("Color Inversion MPix/s: %.4f MPix/s\n", MPixPs);
                printf("\n=========================================================================\n");
            }
            break;

        case 2:

            if (n_blurred->width)
            {
                printf("Already implemented.\n");
                break;
            }

            n_blurred->pixels = (unsigned char *)malloc((size_t)(main_image->width) * (main_image->height * main_image -> channels));
            if (!n_blurred->pixels)
            {
                std::printf("Out of memory\n");
                break;
            }
            n_blurred->width = main_image->width;
            n_blurred->height = main_image->height;
            n_blurred->channels = main_image->channels;

            {
                img *tmp = (img *)calloc(1, sizeof(img));
                if (!tmp)
                {
                    printf("Out of memory\n");
                    break;
                }

                tmp->pixels = (unsigned char *)malloc((size_t)width * height * channels);

                if (!tmp->pixels)
                {
                    printf("Out of memory\n");
                    free(tmp);
                    break;
                }

                tmp->width = width;
                tmp->height = height;
                tmp->channels = channels;

                int thread_partition;
                std::printf("Enter number of threads: ");
                scanf("%d", &thread_partition);
                if (thread_partition <= 0)
                {
                    printf("\nInvalid number of threads.\n");
                    break;
                }

                if (thread_partition > height)
                    thread_partition = height;

                Clock::time_point start = Clock::now();
                n_blurring(n_blurred, main_image, 0, main_image->height);
                for (int i = 0; i < 9; i++)
                {
                    int total_height = main_image->height;
                    int chunk = total_height / thread_partition;

                    vector<thread> t;
                    for (int i = 0; i < thread_partition - 1; i++)
                    {
                        t.emplace_back(n_blurring, tmp, n_blurred, chunk * i, chunk * (i + 1));
                    }
                    t.emplace_back(n_blurring, tmp, n_blurred, chunk * (thread_partition - 1), total_height);

                    for (int i = 0; i < t.size(); i++)
                    {
                        t[i].join();
                    }

                    unsigned char *temp = n_blurred->pixels;
                    n_blurred->pixels = tmp->pixels;
                    tmp->pixels = temp;
                }
                Clock::time_point end = Clock::now();

                double time = elapsed_ms(start, end);

                free_img(tmp);
                stbi_write_png("output/n_blurred_img.png", width, height, 3, n_blurred->pixels, width * 3);
                printf("Normal blurred image saved as n_blurred_img.png\n");

                float MPixPs = (width * height) / (time * 1000);

                printf("\nNormal blurring Time: %.4f ms\n", time);
                printf("Normal blurring MPix/s: %.4f MPix/s\n", MPixPs);
                printf("\n=========================================================================\n");
            }
            break;

        case 3:
            if (c_blurred->width)
            {
                printf("Already implemented.\n");
                break;
            }

            c_blurred->pixels = (unsigned char *)malloc((size_t)(main_image->width) * (main_image->height * 3));
            if (!c_blurred->pixels)
            {
                std::printf("Out of memory\n");
                break;
            }
            c_blurred->width = main_image->width;
            c_blurred->height = main_image->height;
            c_blurred->channels = main_image->channels;

            {
                img *tmp = (img *)calloc(1, sizeof(img));
                tmp->pixels = (unsigned char *)malloc((size_t)width * height * channels);
                tmp->width = width;
                tmp->height = height;
                tmp->channels = channels;

                int thread_partition;
                std::printf("Enter number of threads: ");
                scanf("%d", &thread_partition);
                if (thread_partition <= 0)
                {
                    printf("\nInvalid number of threads.\n");
                    break;
                }

                if (thread_partition > height)
                    thread_partition = height;

                Clock::time_point start = Clock::now();

                c_blurring(c_blurred, main_image, 0, main_image->height);
                for (int i = 0; i < 9; i++)
                {
                    int total_height = main_image->height;
                    int chunk = total_height / thread_partition;

                    vector<thread> t;
                    for (int i = 0; i < thread_partition - 1; i++)
                    {
                        t.emplace_back(c_blurring, tmp, c_blurred, chunk * i, chunk * (i + 1));
                    }
                    t.emplace_back(c_blurring, tmp, c_blurred, chunk * (thread_partition - 1), total_height);

                    for (int i = 0; i < t.size(); i++)
                    {
                        t[i].join();
                    }

                    unsigned char *temp = c_blurred->pixels;
                    c_blurred->pixels = tmp->pixels;
                    tmp->pixels = temp;
                }
                Clock::time_point end = Clock::now();

                double time = elapsed_ms(start, end);

                free_img(tmp);
                stbi_write_png("output/c_blurred_img.png", width, height, 3, c_blurred->pixels, width * 3);
                if (c_blurred)
                    printf("Circular Blurred image saved as c_blurred_img.png\n");

                float MPixPs = (width * height) / (time * 1000);
                printf("\nCircular Blurring Time: %.4f ms\n", time);
                printf("Circular Blurring MPix/s: %.4f MPix/s\n", MPixPs);
                printf("\n=========================================================================\n");
            }

            break;

        case 4:
            if (grayscaled->width)
            {
                printf("Already implemented.\n");
                break;
            }

            grayscaled->pixels = (unsigned char *)malloc((size_t)(main_image->width) * (main_image->height * main_image->channels));
            if (!grayscaled->pixels)
            {
                std::printf("Out of memory\n");
                break;
            }
            grayscaled->channels = main_image->channels;
            grayscaled->width = main_image->width;
            grayscaled->height = main_image->height;

            {
                int thread_partition;
                std::printf("Enter number of threads: ");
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
                    t.emplace_back(grayscaling, grayscaled, main_image, chunk * i, chunk * (i + 1));
                }
                t.emplace_back(grayscaling, grayscaled, main_image, chunk * (thread_partition - 1), total);

                for (int i = 0; i < t.size(); i++)
                {
                    t[i].join();
                }

                Clock::time_point end = Clock::now();

                double time = elapsed_ms(start, end);
                stbi_write_png("output/grayscale_img.png", width, height, 3, grayscaled->pixels, width * 3);
                if (grayscaled)
                    printf("Grayscale image saved as grayscale_img.png\n");

                float MPixPs = (width * height) / (time * 1000);
                printf("\nGrayscaling Time: %.4f ms\n", time);
                printf("Grayscaling MPix/s: %.4f MPix/s\n", MPixPs);
                printf("\n=========================================================================\n");
            }

            break;

        case 5:

            running = false;
            break;

        default:

            printf("Enter valid input...\n");
                printf("\n=========================================================================\n");
        }
    }
    free_img(c_inverted);
    free_img(n_blurred);
    free_img(c_blurred);
    free_img(grayscaled);
    free(main_image);
    stbi_image_free(pixels);
    printf("\nEnding program...\n");
    return 0;
}