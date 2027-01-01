#include "Http.h"

#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>


static int http_connect(const char* host, const char* port) {

    struct addrinfo hints = {0};
    hints.ai_family = AF_UNSPEC;
    hints.ai_socktype = SOCK_STREAM;

    struct addrinfo *list = NULL;

    if(getaddrinfo(host, port, &hints, &list) !=  0){

        
        return -1;
    }

    int sockt=-1;

    for( struct addrinfo* addr = list;  addr != NULL; addr = addr->ai_next)
    {
        sockt = socket(addr->ai_family,addr->ai_socktype, addr->ai_protocol);
        
        if(sockt < 0){
            continue;
        }

        if(connect(sockt, addr->ai_addr, addr->ai_addrlen) == 0){
            break;
        }

        close(sockt);
        sockt = -1;
    }
    freeaddrinfo(list);
    return sockt;
}

static bool send_bytes(int sock, const uint8_t *data, size_t size){
 
    size_t sent = 0;

    while (sent < size){

        ssize_t n = send(sock, data + sent, size - sent, MSG_NOSIGNAL);

        if(n<=0){
            return false;
        }

        sent += (size_t)n;
    }

    return true;
}

static HttpResponse read_response(int sock){

    HttpResponse response;
    response.code=-1;

    char buffer[512] = {0};

    size_t used = 0;

    ssize_t response_result = -1;

    while((sizeof(buffer)- 1) >  used){

        response_result = recv(sock,buffer + used, sizeof(buffer) - 1 - used,0);

        if(response_result <= 0){
            break;
        }

        used += response_result;

        if(strstr(buffer, "\r\n") != NULL){
            break;
        }
    }
        if(sscanf(buffer, "HTTP/%5s %d",response.version,&response.code) != 2){
        response.code = -1;
    }

    return response;
}



static bool send_request(const char* host,const HttpRequest* request, int sock){

    char head[1024];

    int head_size = snprintf(head, sizeof(head),
                     "%s %s HTTP/1.1\r\nHost: %s\r\nContent-Length: %zu\r\nConnection: close\r\n",
                     request->method, request->path, host, request->body_size);

    if(head_size < 0 || (size_t)head_size >= sizeof(head)){
        return false;
    }

    size_t used = (size_t)head_size;

    for(size_t i = 0; i < request->header_count; i++){

        int n = snprintf(head + used, sizeof(head) - used, "%s: %s\r\n",
                         request->headers[i].name, request->headers[i].value);

        if(n < 0 || (size_t)n >= sizeof(head) - used){
            return false;
        }

        used += (size_t)n;
    }

    if(sizeof(head) - used < 2){
        return false;
    }
    memcpy(head + used, "\r\n", 2);
    used += 2;

    return send_bytes(sock, (const uint8_t*)head, used)
        && send_bytes(sock, request->body, request->body_size);
}   

HttpResponse http_send(const char* host, HttpRequest* request){

    HttpResponse response = {0};
    int sock = http_connect("api.telegram.org","443");

    if(sock >= 0){
        if(send_request(host,request,sock) == true){
             response = read_response(sock);
        }
        close(sock);
    }
    return response;
}