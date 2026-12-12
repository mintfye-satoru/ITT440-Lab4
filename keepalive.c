#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>

int main(void)
{
    int socket_desc;
    int optval;
    socklen_t optlen = sizeof(optval);

    // Create socket
    socket_desc = socket(AF_INET, SOCK_STREAM, 0);

    if (socket_desc == -1)
    {
        perror("socket");
        return 1;
    }

    // Check current keep-alive status
    if (getsockopt(socket_desc, SOL_SOCKET, SO_KEEPALIVE,
                   &optval, &optlen) < 0)
    {
        perror("getsockopt");
        close(socket_desc);
        return 1;
    }

    printf("SO_KEEPALIVE is %s\n", optval ? "ON" : "OFF");

    // Enable keep-alive
    optval = 1;

    if (setsockopt(socket_desc, SOL_SOCKET, SO_KEEPALIVE,
                   &optval, sizeof(optval)) < 0)
    {
        perror("setsockopt");
        close(socket_desc);
        return 1;
    }

    // Check keep-alive status again
    if (getsockopt(socket_desc, SOL_SOCKET, SO_KEEPALIVE,
                   &optval, &optlen) < 0)
    {
        perror("getsockopt");
        close(socket_desc);
        return 1;
    }

    printf("SO_KEEPALIVE is %s\n", optval ? "ON" : "OFF");

    close(socket_desc);

    return 0;
}
