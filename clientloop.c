#include <stdio.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

int main(void)
{
    int socket_desc;
    struct sockaddr_in server;
    char server_reply[2000];

    socket_desc = socket(AF_INET, SOCK_STREAM, 0);

    server.sin_addr.s_addr = inet_addr("192.168.37.10");
    server.sin_family = AF_INET;
    server.sin_port = htons(8888);

    if (connect(socket_desc, (struct sockaddr *)&server,
                sizeof(server)) < 0)
    {
        puts("connect error");
        return 1;
    }

    puts("Connected");

    int bytes = recv(socket_desc, server_reply,
                     sizeof(server_reply) - 1, 0);

    if (bytes > 0)
    {
        server_reply[bytes] = '\0';
        puts("Reply received");
        puts(server_reply);
    }

    close(socket_desc);
    return 0;
}
