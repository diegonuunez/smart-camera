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

        if(connect(socket, addr->ai_addr, addr->ai_addrlen) == 0){
            break;
        }

        close(sockt);
        sockt = -1;
    }
    freeaddrinfo(list);
    return sockt;
}