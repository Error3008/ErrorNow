#include "Image.h"


Image::Image
(
	const LPCWSTR& fileName_,
	ID3D11Device* device_,
	ID3D11DeviceContext* deviceContext_,
	IDXGIOutputDuplication* outputDuplication_,
	ID3D11Texture2D* texture_
) : fileName(fileName_), 
	device(device_), 
	deviceContext(deviceContext_),
	outputDuplication(outputDuplication_), 
	texture(texture_) 
{
	HRESULT hr;

	hr = CoInitializeEx(NULL, COINIT_APARTMENTTHREADED);
	if (FAILED(hr))
	{
		LOG_ERROR("Image: Failed CoInitializeEx ( hr = 0x%08lX )", hr);
		exit(EXIT_FAILURE);
	}

	hr = CoCreateInstance(CLSID_WICImagingFactory, NULL, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&wicFactory));
	if (FAILED(hr))
	{
		LOG_ERROR("Image: Failed CoCreateInstance ( hr = 0x%08lX )", hr);
		exit(EXIT_FAILURE);
	}
}

Image::ImageData Image::getImageData()
{
	HRESULT hr;
	CComPtr<ID3D11Texture2D> stagingTexture;

	DXGI_OUTDUPL_DESC duplDesc;
	outputDuplication->GetDesc(&duplDesc);

	const auto f = static_cast<int>(duplDesc.ModeDesc.Format);
	const auto goodFormat = f == DXGI_FORMAT_B8G8R8A8_UNORM;
	if (!goodFormat)
	{
		LOG_ERROR("Image: saveImage: Incorrect format of duplDesc");
		exit(EXIT_FAILURE);
	}

	{
		D3D11_TEXTURE2D_DESC desc{};
		desc.Width = duplDesc.ModeDesc.Width;
		desc.Height = duplDesc.ModeDesc.Height;
		desc.Format = duplDesc.ModeDesc.Format;
		desc.ArraySize = 1;
		desc.BindFlags = 0;
		desc.MiscFlags = 0;
		desc.SampleDesc.Count = 1;
		desc.SampleDesc.Quality = 0;
		desc.MipLevels = 1;
		desc.CPUAccessFlags = D3D11_CPU_ACCESS_READ;
		desc.Usage = D3D11_USAGE_STAGING;
		hr = device->CreateTexture2D(&desc, nullptr, &stagingTexture);
		if (FAILED(hr))
		{
			LOG_ERROR("Image: saveImage: Failed to create 2D Texture ( hr = 0x%08lX )", hr);
			exit(EXIT_FAILURE);
		}
		if (stagingTexture == nullptr)
		{
			LOG_ERROR("Image: saveImage: stagingTexture == nullptr ( hr = 0x%08lX )", hr);
			exit(EXIT_FAILURE);
		}

		deviceContext->CopyResource(stagingTexture, texture);
	}

	ImageData image;

	D3D11_TEXTURE2D_DESC desc;
	stagingTexture->GetDesc(&desc);

	D3D11_MAPPED_SUBRESOURCE res;
	hr = deviceContext->Map(
		stagingTexture,
		D3D11CalcSubresource(0, 0, 0),
		D3D11_MAP_READ,
		0,
		&res
	);
	if (FAILED(hr))
	{
		LOG_ERROR("Image: saveImage: Failed to map stagingTexture ( hr = 0x%08lX )", hr);
	}

	image.width = static_cast<int>(desc.Width);
	image.height = static_cast<int>(desc.Height);
	image.rowPitch = res.RowPitch;
	image.bytes.resize(image.rowPitch * image.height);
	memcpy(image.bytes.data(), res.pData, image.bytes.size());
	deviceContext->Unmap(stagingTexture, 0);

	LOG_INFO("Image successfully transferred to ImageData ( Width = %d, Height = %d, RowPitch = %d )", image.width, image.height, image.rowPitch);

	return image;
}

void Image::saveToPNG()
{
	HRESULT hr;
	ImageData image = getImageData();

	CComPtr<IWICStream> Stream = nullptr;
	hr = wicFactory->CreateStream(&Stream);
	if (FAILED(hr))
	{
		LOG_ERROR("Image: saveToPNG: Failed CreateStream ( hr = 0x%08lX )", hr);
		exit(EXIT_FAILURE);
	}

	hr = Stream->InitializeFromFilename(fileName, GENERIC_WRITE);
	if (FAILED(hr))
	{
		LOG_ERROR("Image: saveToPNG: Failed InitializeFromFilename ( hr = 0x%08lX )", hr);
		exit(EXIT_FAILURE);
	}

	GUID Container = GUID_ContainerFormatPng;

	CComPtr<IWICBitmapEncoder> Encoder = nullptr;
	hr = wicFactory->CreateEncoder(Container, NULL, &Encoder);
	if (FAILED(hr))
	{
		LOG_ERROR("Image: saveToPNG: Failed CreateEncoder ( hr = 0x%08lX )", hr);
		exit(EXIT_FAILURE);
	}

	hr = Encoder->Initialize((IStream*)Stream, WICBitmapEncoderNoCache);
	if (FAILED(hr))
	{
		LOG_ERROR("Image: saveToPNG: Failed Encoder Initialize ( hr = 0x%08lX )", hr);
		exit(EXIT_FAILURE);
	}

	CComPtr <IWICBitmapFrameEncode> Frame = nullptr;
	CComPtr <IPropertyBag2> Options = nullptr;
	hr = Encoder->CreateNewFrame(&Frame, &Options);
	if (FAILED(hr))
	{
		LOG_ERROR("Image: saveToPNG: Failed CreateNewFrame ( hr = 0x%08lX )", hr);
		exit(EXIT_FAILURE);
	}

	if (Options)
	{
		PROPBAG2 Key = { 0 };
		Key.pstrName = const_cast<LPOLESTR>(L"FilterOption");
		VARIANT Value;
		Value.vt = VT_UI1;
		Value.bVal = WICPngFilterUp;
		hr = Options->Write(1, &Key, &Value);
		if (FAILED(hr))
		{
			LOG_ERROR("Image: saveToPNG: Failed Options->Write FilterOption ( hr = 0x%08lX )", hr);
			exit(EXIT_FAILURE);
		}
	}

	hr = Frame->Initialize(Options);
	if (FAILED(hr))
	{
		LOG_ERROR("Image: saveToPNG: Failed Frame Initialize ( hr = 0x%08lX )", hr);
		exit(EXIT_FAILURE);
	}

	hr = Frame->SetSize(image.width, image.height);
	if (FAILED(hr))
	{
		LOG_ERROR("Image: saveToPNG: Failed Frame SetSize ( hr = 0x%08lX )", hr);
		exit(EXIT_FAILURE);
	}

	GUID NativeFormat = GUID_WICPixelFormat32bppBGRA;

	GUID ConvertFormat = NativeFormat;
	hr = Frame->SetPixelFormat(&ConvertFormat);
	if (FAILED(hr))
	{
		LOG_ERROR("Image: saveToPNG: Failed Frame SetPixelFormat ( hr = 0x%08lX )", hr);
		exit(EXIT_FAILURE);
	}

	hr = Frame->WritePixels(
		static_cast<UINT>(image.height),            // lineCount
		static_cast<UINT>(image.rowPitch),         // cbStride
		static_cast<UINT>(image.bytes.size()),     // cbBufferSize
		image.bytes.data()                         // pbPixels
	);
	if (FAILED(hr))
	{
		LOG_ERROR("Image: saveToPNG: Failed Frame WritePixels ( hr = 0x%08lX )", hr);
		exit(EXIT_FAILURE);
	}

	hr = Frame->Commit();
	if (FAILED(hr))
	{
		LOG_ERROR("Image: saveToPNG: Failed Frame Commit ( hr = 0x%08lX )", hr);
		exit(EXIT_FAILURE);
	}

	hr = Encoder->Commit();
	if (FAILED(hr))
	{
		LOG_ERROR("Image: saveToPNG: Failed Encoder Commit ( hr = 0x%08lX )", hr);
		exit(EXIT_FAILURE);
	}

	hr = Stream->Commit(STGC_DEFAULT);
	if (FAILED(hr))
	{
		LOG_ERROR("Image: saveToPNG: Failed Stream Commit ( hr = 0x%08lX )", hr);
		exit(EXIT_FAILURE);
	}

	LOG_INFO("Successfully saved PNG ( %ls )", fileName);
}
