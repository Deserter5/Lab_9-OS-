#include "protocol.h"
#include "server_net.h"
#include <stdio.h>
#include <unistd.h>

int main(void) {
    int server_sock = create_server_socket(SERVER_PORT);
    if (server_sock < 0) {
        printf("Failed to start server\n");
        return 1;
    }

    printf("Server listening on port %d...\n", SERVER_PORT);

    while (1) {
        char client_ip[64];
        int client_sock = accept_client(server_sock, client_ip, sizeof(client_ip));
        if (client_sock < 0) {
            continue;
        }

        printf("Client connected: %s\n", client_ip);

        char buf[BUFFER_SIZE];
        while (recv_message(client_sock, buf, sizeof(buf))) {
            printf("Received: %s\n", buf);
            if (!send_message(client_sock, buf)) {
                break;
            }
        }

        printf("Client disconnected: %s\n", client_ip);
        close(client_sock);
    }

    close(server_sock);
    return 0;
}
