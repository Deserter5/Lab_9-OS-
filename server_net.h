#ifndef SERVER_NET_H
#define SERVER_NET_H

#include <stdint.h>

int create_server_socket(uint16_t port);
int accept_client(int server_sock, char* client_ip, uint32_t ip_len);
int send_message(int sock, const char* msg);
int recv_message(int sock, char* buf, uint32_t max_len);

#endif
