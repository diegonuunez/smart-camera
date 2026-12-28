
#ifndef NOTIFICATION_H
#define NOTIFICATION_H

#include <stdio.h>
#include "../components/camera/Image.h"



typedef struct {

   const char* bot_token;
   const char* chat_id;

} NotificationConfig;

typedef struct {

    const char* text;
    size_t image_size;
    JpegImage image;
    bool silent;

} NotificationMessage;


#endif