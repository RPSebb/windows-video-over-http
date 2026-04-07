#ifndef ROUTER_H
#define ROUTER_H

#include <winsock2.h>

void handleRequests(SOCKET* client, const char* request, void* userdata);

#endif
