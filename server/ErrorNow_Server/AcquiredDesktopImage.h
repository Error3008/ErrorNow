#pragma once

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <atlbase.h>
#include <dxgi1_2.h>
#include <d3d11.h>

#pragma comment(lib, "D3D11.lib")

#include "Log.h"


class AcquiredDesktopImage
{
public:
	CComPtr<ID3D11Texture2D> acquiredDesktopImage;

	AcquiredDesktopImage(IDXGIOutputDuplication* outputDuplication);
};