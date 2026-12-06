#define GRAYSCALE_HPP

#include <stdlib.h>
#include <cstdio>

/*=========================== Grayscale =========================================*/

void grayscaling(img *grayscaled, img *main_image, int low, int high)
{
    for (int i = low; i < high; i ++)
    {
        long long index = i * 3;
        int val = 0.299 * main_image->pixels[index] + 0.587 * main_image->pixels[index + 1] + 0.114 * main_image->pixels[index + 2];
        grayscaled->pixels[index] = val;
        grayscaled->pixels[index + 1] = val;
        grayscaled->pixels[index + 2] = val;
    }
}
