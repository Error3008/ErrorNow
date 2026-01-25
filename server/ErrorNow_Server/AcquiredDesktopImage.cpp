#include "AcquiredDesktopImage.h"


AcquiredDesktopImage::AcquiredDesktopImage(IDXGIOutputDuplication* outputDuplication)
{
    CComPtr<IDXGIResource> desktopResource;
    HRESULT hr = E_FAIL;
    const int maxAttempts = 10; 
    const int timeoutMsec = 500;

    for (int i = 0; i < maxAttempts; i++)
    {
        DXGI_OUTDUPL_FRAME_INFO fi{};
        hr = outputDuplication->AcquireNextFrame(timeoutMsec, &fi, &desktopResource);
        if (SUCCEEDED(hr) && (fi.LastPresentTime.QuadPart == 0)) 
        {
            desktopResource.Release();
            outputDuplication->ReleaseFrame();
            continue;
        }
        else 
        {
            break;
        }
    }
    if (FAILED(hr)) 
    { 
        LOG_ERROR("AcquiredDesktopImage: Failed AcquireNextFrame ( hr = 0x%08lX )", hr);
        exit(EXIT_FAILURE);
    }

    hr = desktopResource->QueryInterface(
        __uuidof(ID3D11Texture2D),
        reinterpret_cast<void**>(&acquiredDesktopImage)
    );
    if (FAILED(hr))
    {
        LOG_ERROR("AcquiredDesktopImage: Failed QueryInterface ( hr = 0x%08lX )", hr);
        exit(EXIT_FAILURE);
    }

    LOG_INFO("Image successfully retrieved");
}