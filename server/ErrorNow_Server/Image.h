#pragma once

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <atlbase.h>
#include <dxgi1_2.h>
#include <d3d11.h>
#include <string>
#include <vector>
#include <wincodec.h>

#pragma comment(lib, "D3D11.lib")
#pragma comment(lib, "Windowscodecs.lib")

#include "Log.h"

class Image
{
public:
	Image
	(
		const LPCWSTR& fileName_,
		ID3D11Device* device_,
		ID3D11DeviceContext* deviceContext_,
		IDXGIOutputDuplication* outputDuplication_,
		ID3D11Texture2D* texture_
	);

	struct ImageData 
	{
		std::vector<byte> bytes;
		int width = 0;
		int height = 0;
		int rowPitch = 0;
	};

	void saveToPNG();
private:
	const LPCWSTR& fileName;

	ID3D11Device* device;
	ID3D11DeviceContext* deviceContext;
	IDXGIOutputDuplication* outputDuplication;
	ID3D11Texture2D* texture;
	CComPtr <IWICImagingFactory> wicFactory;

	ImageData getImageData();
};