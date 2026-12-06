#define C_INVERSION_HPP

#include <stdlib.h>
#include <cstdio>

/*=========================== Color Inversion =========================================*/

static void c_inversion(img *inverted, img *main_image, int low, int high)
{
    for (int i = low; i < high; i++)
    {
        inverted->pixels[i] = 255 - main_image->pixels[i];
    }
}
