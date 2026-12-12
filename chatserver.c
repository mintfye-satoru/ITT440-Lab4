#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/select.h>
#include <arpa/inet.h>

int main(void)
{
    int server_fd, client_fd;
    struct sockaddr_in server = {0};
    char buffer[1024];
    fd_set master, readfds;

    server_fd = socket(AF_INET, SOCK_STREAM, 0);

    if (server_fd < 0 || server_fd >= FD_SETSIZE) {
        puts("Socket creation failed");
        return 1;
    }

    int opt = 1;
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR,
               &opt, sizeof(opt));

    server.sin_family = AF_INET;
    server.sin_addr.s_addr = inet_addr("192.168.37.10");
    server.sin_port = htons(9000);

    if (bind(server_fd, (struct sockaddr *)&server,
             sizeof(server)) < 0) {
        perror("bind");
        return 1;
    }

    listen(server_fd, 5);

    FD_ZERO(&master);
    FD_SET(server_fd, &master);

    int max_fd = server_fd;

    printf("Chat server running on port 9000...\n");

    while (1) {
        readfds = master;

        if (select(max_fd + 1, &readfds,
                   NULL, NULL, NULL) < 0) {
            perror("select");
            break;
        }

        for (int i = 0; i <= max_fd; i++) {

            if (!FD_ISSET(i, &readfds))
                continue;

            if (i == server_fd) {
                client_fd = accept(server_fd, NULL, NULL);

                if (client_fd < 0)
                    continue;

                if (client_fd >= FD_SETSIZE) {
                    close(client_fd);
                    continue;
                }

                FD_SET(client_fd, &master);

                if (client_fd > max_fd)
                    max_fd = client_fd;

                printf("Client %d connected.\n", client_fd);
            }
            else {
                int bytes = recv(i, buffer,
                                 sizeof(buffer) - 1, 0);

                if (bytes <= 0) {
                    printf("Client %d disconnected.\n", i);
                    close(i);
                    FD_CLR(i, &master);
                }
                else {
                    buffer[bytes] = '\0';

                    printf("Client %d: %s", i, buffer);

                    for (int j = 0; j <= max_fd; j++) {
                        if (FD_ISSET(j, &master) &&
                            j != server_fd && j != i) {
                            send(j, buffer, bytes, MSG_NOSIGNAL);
                        }
                    }
                }
            }
        }
    }

    close(server_fd);
    return 0;
}
