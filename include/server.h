#ifndef SERVER2_H
#define SERVER2_H

#include <winsock2.h>
#include <ws2tcpip.h>

typedef void (*RequestHandler)(SOCKET* client, const char* request, void* userdata);

typedef struct {
    WSADATA wsa;
    struct sockaddr_in addr;
    SOCKET sock;
    int opt;
    char request[8192];
    int received;
    RequestHandler handler;
    void* userdata;
} HTTPServer;

typedef struct {
    int code;
    const char* msg;
} ErrorEntry;

typedef struct {
    int code;
    const char* status;
    const char* msg; // Message court pour le body par défaut
} HttpStatus;

extern ErrorEntry errors[];
extern HttpStatus http_codes[];

int  startServer(HTTPServer* server, int port);
void stopServer(HTTPServer* server);
void serverLoop(HTTPServer* server);
void sendResponse(SOCKET* client, char* type, int code, const char* body, char* connection);
void sendData(SOCKET* client, BYTE* data, int size);

#endif
