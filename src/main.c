#include "../include/router.h"
#include "../include/shared_buffer.h"
#include "../include/server.h"
#include "../include/capture.h"
#include "../include/utils.h"
#include <signal.h>
#include <stdio.h>
#include <turbojpeg.h>

HTTPServer server = {0};
ScreenCapture cap = {0};
SharedBuffer shared = {0};

void handle_sigint(int sig) {
    stopServer(&server);
    cleanScreenCapture(&cap);
    for(int i = 0; i < 3; i++) {
        if(shared.buffers[i] != NULL) {
            free(shared.buffers[i]);
            shared.buffers[i] = NULL;
        }
    }
    exit(sig);
}

DWORD WINAPI captureThreadFunc(LPVOID arg) {
    ScreenCapture* cap = (ScreenCapture*)arg;
    SharedBuffer*  shared  = cap->userdata;

    if(initScreenCapture(cap) != 0) {
        printf("failed to init gpu\n");
        return 1;
    }

    tjhandle tj = tjInitCompress();
    int canal = 4;

    BYTE* tmp_buffer = malloc(cap->g_width * cap->g_height * canal);
    for(int i = 0; i < 3; i++) {
        shared->buffers[i] = malloc(cap->g_width * cap->g_height * canal);
        shared->states[i] = BUFFER_FREE;
    }

    shared->width  = cap->g_width;
    shared->height = cap->g_height;

    const int next[3] = { 1, 2, 0 };
    int index = 2;

    while(1) {
        cap->output->lpVtbl->WaitForVBlank(cap->output);
        if(capture(cap) != 1) { Sleep(15); continue; }
        while(1) {
            index = next[index];
            if(InterlockedCompareExchange(&shared->states[index], BUFFER_WRITE, BUFFER_FREE) == BUFFER_FREE) break;
        }
        copyToRam(cap, tmp_buffer);
        tjCompress2(
            tj,
            tmp_buffer,
            shared->width,
            0,
            shared->height,
            TJPF_BGRA,
            &shared->buffers[index], &shared->size[index],
            TJSAMP_420,
            70,
            TJFLAG_FASTDCT
        );
        InterlockedExchange(&shared->states[index], BUFFER_FREE);
        InterlockedExchange(&shared->latestReadyIndex, index);
    }

    return 0;
}

DWORD WINAPI serverThreadFunc(LPVOID arg) {
    HTTPServer* server = (HTTPServer*)arg;
    startServer(server, 8080);
    stopServer(server);
    return 0;
}

int main() {
    SetConsoleOutputCP(CP_UTF8);
    signal(SIGINT, handle_sigint);

    shared.latestReadyIndex = -1;

    server.handler  = handleRequests;
    server.userdata = &shared;
    cap.userdata    = &shared;

    HANDLE captureThread = CreateThread(NULL, 0, captureThreadFunc, &cap, 0, NULL);
    HANDLE serverThread  = CreateThread(NULL, 0, serverThreadFunc, &server, 0, NULL);

    HANDLE threads[2] = { captureThread, serverThread };

    WaitForMultipleObjects(2, threads, TRUE, INFINITE);

    CloseHandle(captureThread);
    CloseHandle(serverThread);

    return 0;
}
