#include <windows.h>
#include <initguid.h>
#include <d3d11_4.h>
#include <dxgi1_6.h>

typedef struct {
    IDXGIFactory7*          factory;
    IDXGIAdapter4*          adapter;
    IDXGIOutput6*           output;
    IDXGIOutputDuplication* deskDupl;
    DXGI_OUTDUPL_FRAME_INFO frameInfo;
    int cursorX, cursorY, cursorVisible;
    ID3D11Device*           device;
    ID3D11DeviceContext*    context;
    D3D_FEATURE_LEVEL       featureLevel;
    IDXGIResource*          desktopResource;
    ID3D11Texture2D*        desktopImage;
    ID3D11Texture2D*        texture_dst;
    int                     g_width, g_height;
    void*                   userdata;
} ScreenCapture;

int initScreenCapture(ScreenCapture* cap);
int capture(ScreenCapture* cap);
void cleanScreenCapture(ScreenCapture* cap);
int copyToRam(ScreenCapture* cap, BYTE* buffer);
