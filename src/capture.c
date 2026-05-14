#include "../include/capture.h"
#include "../include/dxgi1_6_helper.h"

int initScreenCapture(ScreenCapture* cap) {
    HRESULT hr;
    hr = CreateDXGIFactory2(0, &IID_IDXGIFactory7, (void**)&cap->factory);
    if(FAILED(hr)) { return -1; }

    hr = cap->factory->lpVtbl->EnumAdapterByGpuPreference(cap->factory, 0, DXGI_GPU_PREFERENCE_HIGH_PERFORMANCE, &IID_IDXGIAdapter4, (void**)&cap->adapter);
    if(FAILED(hr)) { return -2; }

    showAdapterInfo((IDXGIAdapter*)cap->adapter);

    hr = D3D11CreateDevice((IDXGIAdapter*)cap->adapter, D3D_DRIVER_TYPE_UNKNOWN, NULL, 0, NULL, 0, D3D11_SDK_VERSION, &cap->device, &cap->featureLevel, &cap->context);
    if(FAILED(hr)) { return -3; }

    // get display
    IDXGIOutput* outputTmp = NULL;
    hr = cap->adapter->lpVtbl->EnumOutputs(cap->adapter, 1, &outputTmp);
    if(FAILED(hr)) {
       hr = cap->adapter->lpVtbl->EnumOutputs(cap->adapter, 0, &outputTmp);
       if(FAILED(hr)) { return -4; }
    }

    // get display interface 6
    hr = outputTmp->lpVtbl->QueryInterface(outputTmp, &IID_IDXGIOutput6, (void**)&cap->output);
    outputTmp->lpVtbl->Release(outputTmp);
    if(FAILED(hr)) { return -5; }

    showOutputInfo((IDXGIOutput*) cap->output);

    hr = cap->output->lpVtbl->DuplicateOutput(cap->output, (IUnknown*)cap->device, &cap->deskDupl);
    if(FAILED(hr)) { return -6; }

    DXGI_OUTDUPL_DESC duplDesc;
    cap->deskDupl->lpVtbl->GetDesc(cap->deskDupl, &duplDesc);
    cap->g_width   = duplDesc.ModeDesc.Width;
    cap->g_height  = duplDesc.ModeDesc.Height;

    D3D11_TEXTURE2D_DESC cpuDesc = {0};
    cpuDesc.Width          = cap->g_width;
    cpuDesc.Height         = cap->g_height;
    cpuDesc.MipLevels      = 1;
    cpuDesc.ArraySize      = 1;
    cpuDesc.Format         = DXGI_FORMAT_B8G8R8A8_UNORM;
    cpuDesc.SampleDesc.Count = 1;
    cpuDesc.Usage          = D3D11_USAGE_STAGING;
    cpuDesc.CPUAccessFlags = D3D11_CPU_ACCESS_READ;
    cap->device->lpVtbl->CreateTexture2D(cap->device, &cpuDesc, NULL, &cap->texture_dst);

    return 0;
}

int capture(ScreenCapture* cap) {
    HRESULT hr;
    hr = cap->deskDupl->lpVtbl->AcquireNextFrame(cap->deskDupl, 100, &cap->frameInfo, &cap->desktopResource);
    if(hr == DXGI_ERROR_WAIT_TIMEOUT || FAILED(hr)) return 0;

    cap->desktopResource->lpVtbl->QueryInterface(cap->desktopResource, &IID_ID3D11Texture2D, (void**)&cap->desktopImage);
    cap->context->lpVtbl->CopyResource(cap->context, (ID3D11Resource*)cap->texture_dst, (ID3D11Resource*)cap->desktopImage);
    cap->desktopImage->lpVtbl->Release(cap->desktopImage);
    cap->desktopResource->lpVtbl->Release(cap->desktopResource);
    cap->deskDupl->lpVtbl->ReleaseFrame(cap->deskDupl);

    return 1;
}

int copyToRam(ScreenCapture* cap, BYTE* buffer) {
    D3D11_MAPPED_SUBRESOURCE mapped;
    HRESULT hr = cap->context->lpVtbl->Map(cap->context, (ID3D11Resource*)cap->texture_dst, 0, D3D11_MAP_READ, 0, &mapped);
    if(FAILED(hr)) { return 1; }

    int rowSize = cap->g_width * 4;

    for(int y = 0; y < cap->g_height; y++) {
        BYTE* src = (BYTE*)mapped.pData + y * mapped.RowPitch;
        BYTE* dst = buffer + y * rowSize;
        memcpy(dst, src, rowSize);
    }
    cap->context->lpVtbl->Unmap(cap->context, (ID3D11Resource*)cap->texture_dst, 0);

    return 0;
}

void cleanScreenCapture(ScreenCapture* cap) {
    if(cap->texture_dst) cap->texture_dst->lpVtbl->Release(cap->texture_dst);
    if(cap->deskDupl)    cap->deskDupl->lpVtbl->Release(cap->deskDupl);
    if(cap->output)      cap->output->lpVtbl->Release(cap->output);
    if(cap->adapter)     cap->adapter->lpVtbl->Release(cap->adapter);
    if(cap->factory)     cap->factory->lpVtbl->Release(cap->factory);
    if(cap->context)     cap->context->lpVtbl->Release(cap->context);
    if(cap->device)      cap->device->lpVtbl->Release(cap->device);
}
