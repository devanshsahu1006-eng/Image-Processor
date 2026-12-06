#define GRAYSCALE_HPP

#include "..\image.h"
#include <stdlib.h>
#include <cstdio>

/*=========================== Gaussian Blur =========================================*/

int n_blurred_value(img *m, int i, int j, int k)
{
    int w = m->width;
    unsigned char *p = m->pixels;

    int stride = w * 3;               // bytes in one full row
    int center = 3 * (i * w + j) + k; // index of this pixel, this channel

    int sum = 1 * p[center - stride - 3] + 2 * p[center - stride] + 1 * p[center - stride + 3] + 2 * p[center - 3] + 4 * p[center] + 2 * p[center + 3] + 1 * p[center + stride - 3] + 2 * p[center + stride] + 1 * p[center + stride + 3];

    return sum / 16;
}

void n_blurring(img *blurred, img *main_image)
{
    blurred->pixels = (unsigned char *)malloc((size_t)(main_image->width) * (main_image->height * 3));
    if (!blurred->pixels)
    {
        std::printf("Out of memory\n");
        return;
    }
    blurred->width = main_image->width;
    blurred->height = main_image->height;
    blurred->channels = main_image->channels;
    for (int i = 1; i < blurred->height - 1; i++)
    {
        for (int j = 1; j < blurred->width - 1; j++)
        {
            for (int k = 0; k < blurred->channels; k++)
            {
                blurred->pixels[(blurred->channels) * (i * (blurred->width) + j) + k] = (unsigned char)n_blurred_value(main_image, i, j, k);
            }
        }
    }
}
