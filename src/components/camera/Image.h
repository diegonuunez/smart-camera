#ifndef IMAGE_H
#define IMAGE_H

#include <stddef.h>
#include <stdint.h>

typedef struct {
    const uint8_t *data;
    size_t size;
    int width;
    int height;
    int channels;  
} RawImage;

typedef struct {
    const uint8_t *data;
    size_t size;
} JpegImage;

#endif