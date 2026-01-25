#include "OutputDuplication.h"


OutputDuplication::OutputDuplication(ID3D11Device* device) {
    HRESULT hr;

    CComPtr<IDXGIDevice> dxgiDevice;
    hr = device->QueryInterface(
        __uuidof(dxgiDevice),
        reinterpret_cast<void**>(&dxgiDevice)
    );
    if (FAILED(hr))
    {
        LOG_ERROR("OutputDuplication: QueryInterface: Error receiving dxgiDevice ( hr = 0x%08lX )", hr);
        exit(EXIT_FAILURE);
    }

    CComPtr<IDXGIAdapter> dxgiAdapter;
    hr = dxgiDevice->GetParent(
        __uuidof(dxgiAdapter),
        reinterpret_cast<void**>(&dxgiAdapter)
    );
    if (FAILED(hr))
    {
        LOG_ERROR("OutputDuplication: GetParent: Error receiving dxgiAdapter ( hr = 0x%08lX )", hr);
        exit(EXIT_FAILURE);
    }

    CComPtr<IDXGIOutput> dxgiOutput;
    hr = dxgiAdapter->EnumOutputs(0, &dxgiOutput);
    if (FAILED(hr))
    {
        LOG_ERROR("OutputDuplication: EnumOutputs: Error receiving dxgiOutput ( hr = 0x%08lX )", hr);
        exit(EXIT_FAILURE);
    }

    CComPtr<IDXGIOutput1> dxgiOutput1;
    hr = dxgiOutput->QueryInterface(
        __uuidof(IDXGIOutput1),
        reinterpret_cast<void**>(&dxgiOutput1)
    );
    if (FAILED(hr))
    {
        LOG_ERROR("OutputDuplication: QueryInterface: Error receiving dxgiOutput1 ( hr = 0x%08lX )", hr);
        exit(EXIT_FAILURE);
    }

    hr = dxgiOutput1->DuplicateOutput(device, &outputDuplication);
    if (FAILED(hr))
    {
        LOG_ERROR("OutputDuplication: DuplicateOutput: Output duplication error ( hr = 0x%08lX )", hr);
        exit(EXIT_FAILURE);
    }

    LOG_INFO("Screen successfully captured");
}