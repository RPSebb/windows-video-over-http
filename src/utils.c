#include "../include/utils.h"
#include <windows.h>
#include <stdio.h>

void saveBMP(const char* filename, void* data, int width, int height) {
    int rowSize = width * 4;
    BITMAPFILEHEADER bfh = {0};
    BITMAPINFOHEADER bih = {0};

    bfh.bfType     = 0x4D42;
    bfh.bfSize     = sizeof(bfh) + sizeof(bih) + rowSize * height; // correct dès le début
    bfh.bfOffBits  = sizeof(bfh) + sizeof(bih);
    bih.biSize     = sizeof(bih);
    bih.biWidth    = width;
    bih.biHeight   = height;
    bih.biPlanes   = 1;
    bih.biBitCount = 32;
    bih.biCompression = BI_RGB;

    FILE* f = NULL; // On déclare le pointeur d'abord
    errno_t err = fopen_s(&f, filename, "wb");
    if(err != 0) { printf("can't open file\n"); return; }
    fwrite(&bfh, sizeof(bfh), 1, f);
    fwrite(&bih, sizeof(bih), 1, f);
    for(int y = height - 1; y >= 0; y--) {
        fwrite((char*)data + y * rowSize, rowSize, 1, f);
    }
    fclose(f);
    printf("fichier sauvergardé\n");
}

char* getFileContent(const char* filename) {
    FILE* f = NULL;
    fopen_s(&f, filename, "rb");
    if (f == NULL) return NULL;

    fseek(f, 0, SEEK_END);
    long fsize = ftell(f);
    fseek(f, 0, SEEK_SET);

    char* content = malloc(fsize + 1);
    if(content) {
        fread(content, 1, fsize, f);
        content[fsize] = '\0';
    }

    fclose(f);
    return content;
}
