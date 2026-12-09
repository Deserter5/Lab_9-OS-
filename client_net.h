#ifndef CLIENT_NET_H
#define CLIENT_NET_H

#include <winsock2.h>
#include <stdint.h>

int init_winsock(void);
void cleanup_winsock(void);
SOCKET connect_to_server(const char* ip, uint16_t port);
int send_message(SOCKET sock, const char* msg);
int recv_message(SOCKET sock, char* buf, uint32_t max_len);

#endif