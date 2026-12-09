#define _WINSOCK_DEPRECATED_NO_WARNINGS
#include "client_net.h"
#include <ws2tcpip.h>
#include <string.h>

#pragma comment(lib, "ws2_32.lib")

static int send_all(SOCKET sock, const char* data, uint32_t len) {
    uint32_t total = 0;
    while (total < len) {
        int sent = send(sock, data + total, (int)(len - total), 0);
        if (sent <= 0) {
            return 0;
        }
        total += (uint32_t)sent;
    }
    return 1;
}

static int recv_all(SOCKET sock, char* data, uint32_t len) {
    uint32_t total = 0;
    while (total < len) {
        int received = recv(sock, data + total, (int)(len - total), 0);
        if (received <= 0) {
            return 0;
        }
        total += (uint32_t)received;
    }
    return 1;
}

int init_winsock(void) {
    WSADATA wsa;
    return WSAStartup(MAKEWORD(2, 2), &wsa) == 0;
}

void cleanup_winsock(void) {
    WSACleanup();
}

SOCKET connect_to_server(const char* ip, uint16_t port) {
    SOCKET sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == INVALID_SOCKET) {
        return INVALID_SOCKET;
    }

    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons(port);

    if (inet_pton(AF_INET, ip, &addr.sin_addr) <= 0) {
        closesocket(sock);
        return INVALID_SOCKET;
    }

    if (connect(sock, (struct sockaddr*)&addr, sizeof(addr)) == SOCKET_ERROR) {
        closesocket(sock);
        return INVALID_SOCKET;
    }

    return sock;
}

int send_message(SOCKET sock, const char* msg) {
    uint32_t len = (uint32_t)strlen(msg);
    uint32_t net_len = htonl(len);

    if (!send_all(sock, (const char*)&net_len, sizeof(net_len))) {
        return 0;
    }
    if (len > 0 && !send_all(sock, msg, len)) {
        return 0;
    }
    return 1;
}

int recv_message(SOCKET sock, char* buf, uint32_t max_len) {
    uint32_t net_len = 0;
    if (!recv_all(sock, (char*)&net_len, sizeof(net_len))) {
        return 0;
    }

    uint32_t len = ntohl(net_len);
    if (len >= max_len) {
        return 0;
    }

    if (len > 0 && !recv_all(sock, buf, len)) {
        return 0;
    }
    buf[len] = '\0';
    return 1;
}