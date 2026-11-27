#pragma once

#include <memory>

#pragma comment(lib, "dxgi.lib")
#pragma comment(lib, "d3d11.lib")
#pragma comment(lib, "d3dcompiler.lib")
//#pragma comment(lib, "d3dx11.lib")
//#pragma comment(lib, "d3dx10.lib")

#include "error.h"

#include <dxgi.h>
#include <d3dcommon.h>
#include <d3d11.h>

#include "geometry\hlsl.h"

class D3D
{
public:
	D3D(HWND _hwnd, uint2 _ext, bool _vsync, bool _fullscreen);
	~D3D();
	ID3D11Device *getDevice() const;
	ID3D11DeviceContext *getContext() const;
	IDXGISwapChain *getSwapChain() const;

private:
	bool createDevice(HWND _hwnd, uint2 _ext, bool _fullscreen);
	bool getAdapterInfo(uint2 _ext, uint &_numerator, uint &_denominator);
	
	bool m_vsync_enabled;
	int m_videoCardMemory;
	char m_videoCardDescription[128];
	IDXGISwapChain *m_swapChain;
	ID3D11Device *m_device;
	ID3D11DeviceContext *m_context;
	ID3D11RenderTargetView *m_renderTargetView;
};

template <typename T>
struct SafeReleaser
{
	void operator()(T *t)
	{
		if(t)
		{
			t->Release();
			t = 0;
		}
	}
};
