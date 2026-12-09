#include "protocol.h"
#include "client_net.h"
#include <stdio.h>
#include <string.h>

int main(void) {
    if (!init_winsock()) {
        printf("Winsock init failed\n");
        return 1;
    }

    char ip[64];
    printf("Enter server IP (e.g. 127.0.0.1): ");
    if (!fgets(ip, sizeof(ip), stdin)) {
        cleanup_winsock();
        return 1;
    }
    ip[strcspn(ip, "\r\n")] = '\0';

    SOCKET sock = connect_to_server(ip, SERVER_PORT);
    if (sock == INVALID_SOCKET) {
        printf("Connection failed\n");
        cleanup_winsock();
        return 1;
    }

    printf("Connected to server. Type 'quit' to exit.\n");

    char send_buf[BUFFER_SIZE];
    char recv_buf[BUFFER_SIZE];

    while (1) {
        printf("Client: ");
        if (!fgets(send_buf, sizeof(send_buf), stdin)) {
            break;
        }
        send_buf[strcspn(send_buf, "\r\n")] = '\0';

        if (strcmp(send_buf, "quit") == 0) {
            break;
        }

        if (!send_message(sock, send_buf)) {
            printf("Send error\n");
            break;
        }

        if (!recv_message(sock, recv_buf, sizeof(recv_buf))) {
            printf("Server disconnected\n");
            break;
        }

        printf("Server echo: %s\n", recv_buf);
    }

    closesocket(sock);
    cleanup_winsock();
    return 0;
}