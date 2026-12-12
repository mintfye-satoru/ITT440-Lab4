#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

int main(int argc, char *argv[])
{
    int socket_desc, new_socket;
    socklen_t c;
    struct sockaddr_in server, client;
    char *message;

    // Create socket
    socket_desc = socket(AF_INET, SOCK_STREAM, 0);

    if (socket_desc == -1)
    {
        printf("Could not create socket");
        return 1;
    }

    int opt = 1;
    setsockopt(socket_desc, SOL_SOCKET, SO_REUSEADDR,
               &opt, sizeof(opt));

    // Prepare server address
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(8888);

    // Bind
    if (bind(socket_desc, (struct sockaddr *)&server,
             sizeof(server)) < 0)
    {
        puts("bind failed");
        return 1;
    }

    puts("bind done");

    // Listen
    listen(socket_desc, 3);

    puts("Waiting for incoming connections...");
    c = sizeof(struct sockaddr_in);

    // Accept multiple connections
    while ((new_socket = accept(socket_desc,
            (struct sockaddr *)&client, &c)) >= 0)
    {
        puts("Connection accepted");

        message = "Hello Client, welcome to the server!\n";
        write(new_socket, message, strlen(message));

        close(new_socket);
        c = sizeof(struct sockaddr_in);
    }

    close(socket_desc);
    return 0;
}
