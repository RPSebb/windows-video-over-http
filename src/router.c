#include "../include/router.h"
#include "../include/shared_buffer.h"
#include "../include/utils.h"
#include "../include/server.h"
#include <stdio.h>
#include <turbojpeg.h>

typedef struct {
    SOCKET* client;
    SharedBuffer* shared;
} StreamArgs;

const char* page404 = "<html>"
    "<head><title>Not found</title></head>"
    "<body><h1>Not found</h1></body>"
    "</html>";

void home(SOCKET* client) {

    int code = 200;
    char* fileContent = getFileContent("html/index.html");
    const char* body = fileContent;

    if(fileContent == NULL) {
        body = page404;
        code = 404;
    }

    sendResponse(client, "text/html", code, body, "close");
    if(fileContent != NULL) {
        free(fileContent);
    }

}

void send_to_socket(void* context, void* data, int size) {
    SOCKET* s = (SOCKET*)context;
    int result = send(*s, (const char*)data, size, 0);
}

void stream(SOCKET* client, SharedBuffer* shared) {
    tjhandle tj = tjInitCompress();
    int delay = 15;
    int w = -1;
    int flag = 1;
    setsockopt(*client, IPPROTO_TCP, TCP_NODELAY, (char*)&flag, sizeof(flag));

    const char* header =
        "HTTP/1.1 200 OK\r\n"
        "Content-Type: multipart/x-mixed-replace; boundary=frame\r\n\r\n";
    if(send(*client, header, (int)strlen(header), 0) == SOCKET_ERROR) return;

    while(1) {
        w = InterlockedExchange(&shared->latestReadyIndex, -1);
        if(w == -1) { Sleep(delay); continue; }
        InterlockedExchange(&shared->states[w], BUFFER_READ);

        unsigned char* jpg_buf  = NULL;
        unsigned long  jpg_size = 0;

        tjCompress2(
            tj,
            shared->buffers[w],
            shared->width,
            0,
            shared->height,
            TJPF_BGRA,
            &jpg_buf, &jpg_size,
            TJSAMP_420,
            90,
            0
        );

        InterlockedExchange(&shared->states[w], BUFFER_FREE);

        char frame_header[128];
        int header_len = sprintf(frame_header,
            "--frame\r\nContent-Type: image/jpeg\r\nContent-Length: %lu\r\n\r\n",
            jpg_size
        );

        int total = header_len + (int)jpg_size + 2;
        char* packet = malloc(total);
        if(packet == NULL) { tjFree(jpg_buf); break; }

        memcpy(packet,                         frame_header, header_len);
        memcpy(packet + header_len,            jpg_buf,      jpg_size);
        memcpy(packet + header_len + jpg_size, "\r\n",       2);

        tjFree(jpg_buf);

        int result = send(*client, packet, total, 0);
        free(packet);
        if(result == SOCKET_ERROR) break;
    }

    tjDestroy(tj);
    if(w != -1) {
        InterlockedExchange(&shared->states[w], BUFFER_FREE);
    }
    printf("Client deconnecte du stream.\n");
}

DWORD WINAPI streamThreadFunc(LPVOID arg) {
    StreamArgs*     args = (StreamArgs*)arg;
    SOCKET*       client = args->client;
    SharedBuffer* shared = args->shared;
    free(arg);

    stream(client, shared);
    free(client);

    return 0;
}

void getRessources(SOCKET* client, const char* request) {

    char filepath[256];
    sscanf_s(request, "GET %255s", filepath, (unsigned)sizeof(filepath));

    char* path = filepath + 1;
    char* content = getFileContent(path);

    if(content == NULL) {
        sendResponse(&*client, "text/plain", 404, path, "close");
        return;
    }

    char* type = "text/plain";
    if(strstr(path, ".css"))  type = "text/css";
    if(strstr(path, ".js"))   type = "application/javascript";
    if(strstr(path, ".html")) type = "text/html";
    if(strstr(path, ".json")) type = "application/json";

    sendResponse(client, type, 200, content, "close");
    free(content);
}

void handleRequests(SOCKET* client, const char* request, void* userdata) {
    if(strncmp(request, "GET / ", 6) == 0) {
        home(client);
        closesocket(*client);
    }
    else if(strncmp(request, "GET /stream", 11) == 0) {
        SharedBuffer* shared = (SharedBuffer*) userdata;
        StreamArgs* args = malloc(sizeof(StreamArgs));
        SOCKET* c = malloc(sizeof(SOCKET));
        *c = *client;
        args->client = c;
        args->shared = shared;

        HANDLE streamThread  = CreateThread(NULL, 0, streamThreadFunc, args, 0, NULL);
        CloseHandle(streamThread);
    }
    else if(strncmp(request, "GET /html/", 10) == 0) {
        getRessources(client, request);
        closesocket(*client);
    }
    else {
        sendResponse(client, "text/html", 404, page404, "close");
        closesocket(*client);
    }
}
