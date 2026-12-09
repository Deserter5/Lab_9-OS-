#include "server_net.h"
#include <arpa/inet.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

static int send_all(int sock, const char* data, uint32_t len) {
    uint32_t total = 0;
    while (total < len) {
        ssize_t sent = send(sock, data + total, len - total, 0);
        if (sent <= 0) {
            return 0;
        }
        total += (uint32_t)sent;
    }
    return 1;
}

static int recv_all(int sock, char* data, uint32_t len) {
    uint32_t total = 0;
    while (total < len) {
        ssize_t received = recv(sock, data + total, len - total, 0);
        if (received <= 0) {
            return 0;
        }
        total += (uint32_t)received;
    }
    return 1;
}

int create_server_socket(uint16_t port) {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        return -1;
    }

    int opt = 1;
    setsockopt(sock, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = htonl(INADDR_ANY);
    addr.sin_port = htons(port);

    if (bind(sock, (struct sockaddr*)&addr, sizeof(addr)) < 0) {
        close(sock);
        return -1;
    }

    if (listen(sock, 5) < 0) {
        close(sock);
        return -1;
    }

    return sock;
}

int accept_client(int server_sock, char* client_ip, uint32_t ip_len) {
    struct sockaddr_in client_addr;
    socklen_t addr_len = sizeof(client_addr);
    int client_sock = accept(server_sock, (struct sockaddr*)&client_addr, &addr_len);
    if (client_sock < 0) {
        return -1;
    }

    inet_ntop(AF_INET, &client_addr.sin_addr, client_ip, ip_len);
    return client_sock;
}

int send_message(int sock, const char* msg) {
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

int recv_message(int sock, char* buf, uint32_t max_len) {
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
