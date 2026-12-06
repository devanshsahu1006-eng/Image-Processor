#define C_INVERSION_HPP

#include <stdlib.h>
#include <cstdio>

/*=========================== Circular Blur =========================================*/

int c_blurred_value(img *m, int i, int j, int k)
{
    int w = m->width;
    unsigned char *p = m->pixels;

    int stride = w * 3;               // bytes in one full row
    int center = 3 * (i * w + j) + k; // index of this pixel, this channel

    int sum = 1 * p[center - stride - 3] + 1 * p[center - stride] + 1 * p[center - stride + 3] + 1 * p[center - 3] + 0 * p[center] + 1 * p[center + 3] + 1 * p[center + stride - 3] + 1 * p[center + stride] + 1 * p[center + stride + 3];

    return sum / 8;
}

void c_blurring(img *blurred, img *main_image,
                int low_height, int high_height)
{
    int width = main_image->width;
    int height = main_image->height;
    int channels = main_image->channels;

    for (int i = low_height; i < high_height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            // Image boundary
            if (i == 0 || j == 0 || i == height - 1 || j == width - 1)
            {
                for (int k = 0; k < channels; k++)
                {
                    int index = channels * (i * width + j) + k;
                    blurred->pixels[index] = main_image->pixels[index];
                }
                continue;
            }

            for (int k = 0; k < channels; k++)
            {
                int index = channels * (i * width + j) + k;

                blurred->pixels[index] = (unsigned char)c_blurred_value(main_image, i, j, k);
            }
        }
    }
}
