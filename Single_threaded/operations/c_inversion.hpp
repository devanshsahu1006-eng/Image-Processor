#define C_INVERSION_HPP

#include <stdlib.h>
#include <cstdio>

/*=========================== Color Inversion =========================================*/

static void c_inversion(img *inverted, img *main_image)
{
    inverted->pixels = (unsigned char *)malloc((size_t)(main_image->width) * (main_image->height * main_image->channels));
    if (!inverted->pixels)
    {
        std::printf("Out of memory\n");
        return;
    }
    inverted->width = main_image->width;
    inverted->height = main_image->height;
    inverted->channels = main_image->channels;
    for (int i = 0; i < main_image->width * main_image->height * main_image->channels; i++)
    {
        inverted->pixels[i] = 255 - main_image->pixels[i];
    }
}
