#include "DX11Device.h"


static const char* DriverToString(D3D_DRIVER_TYPE type)
{
    switch (type)
    {
        case D3D_DRIVER_TYPE::D3D_DRIVER_TYPE_HARDWARE:   return "HARDWARE";
        case D3D_DRIVER_TYPE::D3D_DRIVER_TYPE_WARP:       return "WARP";
        case D3D_DRIVER_TYPE::D3D_DRIVER_TYPE_REFERENCE:  return "REFERENCE";
    }
    return "UNKNOWN";
}

DX11Device::DX11Device()
{
    static const D3D_DRIVER_TYPE driverTypes[] = 
    {
            D3D_DRIVER_TYPE_HARDWARE,
            D3D_DRIVER_TYPE_WARP,
            D3D_DRIVER_TYPE_REFERENCE
    };

    static const D3D_FEATURE_LEVEL featureLevels[] = 
    {
        D3D_FEATURE_LEVEL_11_1,
        D3D_FEATURE_LEVEL_11_0,
        D3D_FEATURE_LEVEL_10_1,
        D3D_FEATURE_LEVEL_10_0,
        D3D_FEATURE_LEVEL_9_1
    };

    HRESULT hr;

    for (const auto& driverType : driverTypes) 
    {
        hr = D3D11CreateDevice
        (
            nullptr,
            driverType,
            nullptr,
            0,
            featureLevels,
            static_cast<UINT>(std::size(featureLevels)),
            D3D11_SDK_VERSION,
            &device,
            &featureLevel,
            &deviceContext
        );

        if (SUCCEEDED(hr)) 
        {
            LOG_INFO("Device successfully created (driver type = %s)", DriverToString(driverType));
            break;
        }
        
        LOG_WARN("Failed to create device (driver type = %s), hr = 0x%08lX", DriverToString(driverType), hr);

        device.Release();
        deviceContext.Release();
    }

    if (!SUCCEEDED(hr))
    {
        LOG_ERROR("DX11Device: The program was unable to create a D3D11 device");
        exit(EXIT_FAILURE);
    }
}