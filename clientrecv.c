#include <stdio.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <string.h>
#include <unistd.h>

int main(int argc, char *argv[])
{
    int socket_desc;
    struct sockaddr_in server;
    char *message, server_reply[2000];

    // Create socket
    socket_desc = socket(AF_INET, SOCK_STREAM, 0);

    if (socket_desc == -1)
    {
        printf("Could not create socket");
        return 1;
    }

    server.sin_addr.s_addr = inet_addr("192.168.37.10");
    server.sin_family = AF_INET;
    server.sin_port = htons(22);

    // Connect to remote server
    if (connect(socket_desc, (struct sockaddr *)&server,
                sizeof(server)) < 0)
    {
        puts("connect error");
        close(socket_desc);
        return 1;
    }

    puts("Connected \n");

    // Send some data
    message = "connect";

    if (send(socket_desc, message, strlen(message), 0) < 0)
    {
        puts("Send failed");
        close(socket_desc);
        return 1;
    }

    puts("Data Send\n");

    // Receive a reply from the server
    int bytes = recv(socket_desc, server_reply,
                     sizeof(server_reply) - 1, 0);

    if (bytes < 0)
    {
        puts("Receive failed");
        close(socket_desc);
        return 1;
    }

    server_reply[bytes] = '\0';

    puts("Reply received");
    puts(server_reply);

    close(socket_desc);

    return 0;
}
