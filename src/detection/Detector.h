#ifndef DETECTOR_H
#define DETECTOR_H

#include "../components/camera/Image.h";

typedef struct {

    const char* label;
    float confidence_level;
} DetectionInfo;


bool detector_analyze(const RawImage *image, DetectionInfo *result);


#endif