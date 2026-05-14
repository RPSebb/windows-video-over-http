#include "../include/server.h"
#include <stdio.h>

ErrorEntry errors[] = {
    {-1, "Program interrupted"},
    {0, "Program ended"},
    {1, "WSAStartup failed"},
    {2, "Socket failed"},
    {3, "Bind failed"},
    {4, "Listen failed"},
    {5, "Invalid socket"},
    {6, "Empty request"}
};

HttpStatus http_codes[] = {
    {200, "OK", "Request fulfilled"},
    {201, "Created", "Resource created"},
    {400, "Bad Request", "Invalid syntax"},
    {401, "Unauthorized", "Authentication required"},
    {403, "Forbidden", "Access denied"},
    {404, "Not Found", "Resource not found"},
    {405, "Method Not Allowed", "HTTP method not supported"},
    {500, "Internal Server Error", "Server encountered an error"},
    {503, "Service Unavailable", "Server overloaded or down"}
};

#define HTTP_CODES_COUNT (sizeof(http_codes) / sizeof(http_codes[0]))

const char* getHttpStatusStr(int code) {
    for (size_t i = 0; i < HTTP_CODES_COUNT; i++) {
        if (http_codes[i].code == code) {
            return http_codes[i].status;
        }
    }
    return "Unknown";
}

void stopServer(HTTPServer* server) {
    if(server->sock != INVALID_SOCKET) {
        closesocket(server->sock);      // ferme le socket d'écoute
        server->sock = INVALID_SOCKET;
    }
    WSACleanup();
}

int startServer(HTTPServer* server, int port) {
    if(WSAStartup(MAKEWORD(2,2), &server->wsa) != 0) { return 1; }

    server->sock = socket(AF_INET, SOCK_STREAM, 0);
    if(server->sock == INVALID_SOCKET) { return 2; }
    server->opt = 1;
    setsockopt(server->sock, SOL_SOCKET, SO_REUSEADDR, (char*)&server->opt, sizeof(server->opt));

    server->addr.sin_family = AF_INET;
    server->addr.sin_addr.s_addr = INADDR_ANY;
    server->addr.sin_port = htons(port);

    if(bind(server->sock, (struct sockaddr*)&server->addr, sizeof(server->addr)) == SOCKET_ERROR) {
        return 3;
    }

    if(listen(server->sock, SOMAXCONN) == SOCKET_ERROR) {
        return 4;
    }

    serverLoop(server);
    return 0;
}

void sendResponse(SOCKET* client, char* type, int code, const char* body, char* connection) {

    char header[512];
    int body_len = (int)strlen(body);
    int header_len = sprintf(header,
        "HTTP/1.1 %d %s\r\n"
        "Content-Type: %s\r\n"
        "Content-Length: %d\r\n"
        "Connection: %s\r\n"
        "\r\n",
        code, getHttpStatusStr(code),
        type,
        body_len,
        connection
    );

    send(*client, header, header_len, 0);
    send(*client, body, body_len, 0);
}

void sendData(SOCKET* client, BYTE* data, int size) {
    char header[128];
    snprintf(header, sizeof(header),
        "--frame\r\nContent-Type: image/bmp\r\nContent-Length: %d\r\n\r\n", size);
    send(*client, header, strlen(header), 0);
    send(*client, (char*)data, size, 0);
    send(*client, "\r\n", 2, 0);
}

void serverLoop(HTTPServer* server) {
    while(1) {
        SOCKET client = accept(server->sock, NULL, NULL);
        if(client == INVALID_SOCKET) { continue; }

        server->received = recv(client, server->request, sizeof(server->request) - 1, 0);
        if(server->received <= 0) { closesocket(client); continue; }

        server->request[server->received] = '\0';

        printf("Request:\n%s\n", server->request);

        if(server->handler) { server->handler(&client, server->request, server->userdata); }
    }
}
