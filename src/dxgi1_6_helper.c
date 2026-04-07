
#include "../include/dxgi1_6_helper.h"
#include <stdio.h>

void showAdapterInfo(IDXGIAdapter* adapter_in) {
    HRESULT hr;
    IDXGIAdapter4* adapter;
    DXGI_ADAPTER_DESC3 desc;

    hr = adapter_in->lpVtbl->QueryInterface(adapter_in, &IID_IDXGIAdapter4, (void**)&adapter);
    if(FAILED(hr)) return;

    hr = adapter->lpVtbl->GetDesc3(adapter, &desc);
    if(FAILED(hr)) return;

    const char* graphics_names[] = {"DMA_BUFFER","PRIMITIVE","TRIANGLE","PIXEL","INSTRUCTION"};
    const char* compute_names [] = {"DMA_BUFFER","DISPATCH","THREAD_GROUP","THREAD","INSTRUCTION"};
    char description[128];

    WideCharToMultiByte(CP_UTF8, 0, desc.Description, -1, description, sizeof(description), NULL, NULL);
    printf("Description        : %s\n"     , description);
    printf("VendorId           : 0x%X\n"   , desc.VendorId);
    printf("DeviceId           : 0x%X\n"   , desc.DeviceId);
    printf("SubSysId           : 0x%X\n"   , desc.SubSysId);
    printf("Revision           : %u\n"     , desc.Revision);
    printf("Dedicated VRAM     : %.2f MB\n", desc.DedicatedVideoMemory  / (1024.0 * 1024.0));
    printf("Dedicated RAM      : %.2f MB\n", desc.DedicatedSystemMemory / (1024.0 * 1024.0));
    printf("Shared RAM         : %.2f MB\n", desc.SharedSystemMemory    / (1024.0 * 1024.0));
    printf("AdapterLuid        : 0x%llX\n" , ((unsigned long long)desc.AdapterLuid.HighPart << 32) | desc.AdapterLuid.LowPart);
    printf("GraphicsPreemption : %s\n"     , graphics_names[desc.GraphicsPreemptionGranularity]);
    printf("ComputePreemption  : %s\n"     , compute_names[desc.ComputePreemptionGranularity]);
    printf("Flags              : 0x%X\n"   , desc.Flags);
    int count = 0;
    if(desc.Flags & DXGI_ADAPTER_FLAG3_REMOTE)                       { printf("%sREMOTE"                 , count++ > 0 ? " | " : ""); }
    if(desc.Flags & DXGI_ADAPTER_FLAG3_SOFTWARE)                     { printf("%sSOFTWARE"               , count++ > 0 ? " | " : ""); }
    if(desc.Flags & DXGI_ADAPTER_FLAG3_ACG_COMPATIBLE)               { printf("%sACG_COMPATIBLE"         , count++ > 0 ? " | " : ""); }
    if(desc.Flags & DXGI_ADAPTER_FLAG3_SUPPORT_MONITORED_FENCES)     { printf("%sMONITORED_FENCES"       , count++ > 0 ? " | " : ""); }
    if(desc.Flags & DXGI_ADAPTER_FLAG3_SUPPORT_NON_MONITORED_FENCES) { printf("%sNON_MONITORED_FENCES"   , count++ > 0 ? " | " : ""); }
    if(desc.Flags & DXGI_ADAPTER_FLAG3_KEYED_MUTEX_CONFORMANCE)      { printf("%sKEYED_MUTEX_CONFORMANCE", count++ > 0 ? " | " : ""); }
    printf("\n\n");

    adapter->lpVtbl->Release(adapter);
}

void showOutputInfo(IDXGIOutput* output_in) {

    IDXGIOutput6* output;
    DXGI_OUTPUT_DESC1 desc;
    HRESULT hr;

    hr = output_in->lpVtbl->QueryInterface(output_in, &IID_IDXGIOutput6, (void**)&output);
    if(FAILED(hr)) return;

    output->lpVtbl->GetDesc1(output, &desc);
    if(FAILED(hr)) return;

    int rotation = 0;
    if     (desc.Rotation == DXGI_MODE_ROTATION_ROTATE90)  { rotation =  90; }
    else if(desc.Rotation == DXGI_MODE_ROTATION_ROTATE180) { rotation = 180; }
    else if(desc.Rotation == DXGI_MODE_ROTATION_ROTATE270) { rotation = 270; }

    char name[64];
    WideCharToMultiByte(CP_UTF8, 0, desc.DeviceName, -1, name, sizeof(name), NULL, NULL);

    printf("DeviceName            : %s\n"         , name);
    printf("Position              : (%ld, %ld)\n" , desc.DesktopCoordinates.left,desc.DesktopCoordinates.top);
    printf("Size                  : (%ld x %ld)\n", desc.DesktopCoordinates.right - desc.DesktopCoordinates.left,desc.DesktopCoordinates.bottom - desc.DesktopCoordinates.top);
    printf("AttachedToDesktop     : %d\n"         , desc.AttachedToDesktop);
    printf("Rotation              : %d\n"         , rotation);
    printf("BitsPerColor          : %d\n"         , desc.BitsPerColor);
    printf("RedPrimary            : (%f, %f)\n"   , desc.RedPrimary  [0], desc.RedPrimary  [1]);
    printf("GreenPrimary          : (%f, %f)\n"   , desc.GreenPrimary[0], desc.GreenPrimary[1]);
    printf("BluePrimary           : (%f, %f)\n"   , desc.BluePrimary [0], desc.BluePrimary [1]);
    printf("WhitePoint            : (%f, %f)\n"   , desc.WhitePoint  [0], desc.WhitePoint  [1]);
    printf("HDR support           : %d\n"         , desc.ColorSpace == DXGI_COLOR_SPACE_RGB_FULL_G2084_NONE_P2020);
    printf("MinLuminance          : %f\n"         , desc.MinLuminance);
    printf("MaxLuminance          : %f\n"         , desc.MaxLuminance);
    printf("MaxFullFrameLuminance : %f\n"         , desc.MaxFullFrameLuminance);

    output->lpVtbl->Release(output);

}
