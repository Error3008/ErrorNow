#include "DX11Device.h"
#include "OutputDuplication.h"
#include "AcquiredDesktopImage.h"
#include "Image.h"


int main()
{
	DX11Device dev;
	ID3D11Device* device = dev.device;
	ID3D11DeviceContext* deviceContext = dev.deviceContext;

	OutputDuplication od(device);
	IDXGIOutputDuplication* outputDuplication = od.outputDuplication;

	AcquiredDesktopImage adi(outputDuplication);
	ID3D11Texture2D* texture = adi.acquiredDesktopImage;

	{
		Image img
		(
			L"screen.png",
			device,
			deviceContext,
			outputDuplication,
			texture
		);

		img.saveToPNG();
	}

	CoUninitialize(); // always at the end after the Image class destructor was called
	return 0;
}