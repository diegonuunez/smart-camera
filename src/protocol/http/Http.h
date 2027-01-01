#ifndef HTTP_H
#define HTTP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include <netdb.h>
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>


typedef struct {

    const char* name;
    const char* value;

} HttpHeader;

typedef struct {

    const char* method;
    const char* path;
    HttpHeader* headers;
    const uint8_t* body;
    size_t header_count;
    size_t body_size;

} HttpRequest;

typedef struct{

    const char* version;
    int code;
    char* states;

} HttpResponse;

bool http_send(const char* host, HttpRequest* request, HttpResponse* response);

#endif