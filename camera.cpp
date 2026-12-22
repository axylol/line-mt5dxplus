#include "camera.h"
#include "shared/line.h"
#include <string.h>

int jmp_nmUVCCameraInitProgress()
{
    return 0;
}

int jmp_nmUVCCameraGetError()
{
    return 1;
}

int jmp_nmUVCCameraGetInitComplete()
{
    return 1;
}

void camera_init()
{
    Line::Hook((void *)0xa7fd770, (void *)jmp_nmUVCCameraInitProgress);
    Line::Hook((void *)0xa7fe020, (void *)jmp_nmUVCCameraGetError);
    Line::Hook((void *)0xa7fd280, (void *)jmp_nmUVCCameraGetInitComplete);
}