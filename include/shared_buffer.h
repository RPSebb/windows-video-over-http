// shared_buffer.h
#ifndef SHARED_BUFFER_H
#define SHARED_BUFFER_H

#include <windows.h>

typedef enum {
    BUFFER_FREE,
    BUFFER_READ,
    BUFFER_WRITE
} BufferState;

typedef struct {
    BYTE* buffers[3];
    LONG  states[3];
    int   width;
    int   height;
    int   size;
    LONG  latestReadyIndex;
} SharedBuffer;

#endif
