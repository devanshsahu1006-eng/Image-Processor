#define GRAYSCALE_HPP

#include <stdlib.h>
#include <cstdio>

/*=========================== Grayscale =========================================*/

void grayscaling(img *grayscaled, img *main_image)
{
    grayscaled->pixels = (unsigned char *)malloc((size_t)(main_image->width) * (main_image->height * 3));
    if (!grayscaled->pixels)
    {
        std::printf("Out of memory\n");
        return;
    }
    grayscaled->channels = main_image->channels;
    grayscaled->width = main_image->width;
    grayscaled->height = main_image->height;
    for (int i = 0; i < main_image->height * main_image->width * main_image->channels; i += 3)
    {
        int val = 0.299 * main_image->pixels[i] + 0.587 * main_image->pixels[i + 1] + 0.114 * main_image->pixels[i + 2];
        grayscaled->pixels[i] = val;
        grayscaled->pixels[i + 1] = val;
        grayscaled->pixels[i + 2] = val;
    }
}
