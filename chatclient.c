#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/select.h>
#include <arpa/inet.h>

int main(void)
{
    int sock;
    struct sockaddr_in server = {0};
    char message[1024], buffer[1024];
    fd_set readfds;

    sock = socket(AF_INET, SOCK_STREAM, 0);

    if (sock < 0) {
        perror("socket");
        return 1;
    }

    server.sin_family = AF_INET;
    server.sin_addr.s_addr = inet_addr("192.168.37.10");
    server.sin_port = htons(9000);

    if (connect(sock, (struct sockaddr *)&server,
                sizeof(server)) < 0) {
        perror("connect");
        close(sock);
        return 1;
    }

    printf("Connected to chat server!\n");
    printf("Type a message or 'exit' to quit.\n");

    while (1) {
        FD_ZERO(&readfds);
        FD_SET(STDIN_FILENO, &readfds);
        FD_SET(sock, &readfds);

        if (select(sock + 1, &readfds,
                   NULL, NULL, NULL) < 0)
            break;

        // Send message
        if (FD_ISSET(STDIN_FILENO, &readfds)) {

            if (fgets(message, sizeof(message), stdin) == NULL)
                break;

            if (strcmp(message, "exit\n") == 0)
                break;

            if (send(sock, message, strlen(message),
                     MSG_NOSIGNAL) < 0)
                break;
        }

        // Receive message
        if (FD_ISSET(sock, &readfds)) {

            int bytes = recv(sock, buffer,
                             sizeof(buffer) - 1, 0);

            if (bytes <= 0) {
                printf("Server disconnected.\n");
                break;
            }

            buffer[bytes] = '\0';
            printf("Received: %s", buffer);
        }
    }

    close(sock);
    printf("Disconnected from server.\n");

    return 0;
}
