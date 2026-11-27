#include "d3d.h"


D3D::D3D(HWND _hwnd, uint2 _ext, bool _vsync, bool _fullscreen)
	: m_vsync_enabled(_vsync)
{
	HRESULT result;
	uint numerator, denominator;
	DXGI_SWAP_CHAIN_DESC swapChainDesc;
	D3D_FEATURE_LEVEL featureLevel;
	ID3D11Texture2D * backBufferPtr;
	CD3D11_VIEWPORT viewport;

	if(!getAdapterInfo(_ext, numerator, denominator))
	{
		return;
	}

		// create swap chain

	ZeroMemory(&swapChainDesc, sizeof(swapChainDesc));
	swapChainDesc.BufferCount = 1;
	swapChainDesc.BufferDesc.Width = _ext.x;
	swapChainDesc.BufferDesc.Height = _ext.y;
	swapChainDesc.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
	if(m_vsync_enabled)
	{
		swapChainDesc.BufferDesc.RefreshRate.Numerator = numerator;
		swapChainDesc.BufferDesc.RefreshRate.Denominator = denominator;
	} 
	else
	{
		swapChainDesc.BufferDesc.RefreshRate.Numerator = 0;
		swapChainDesc.BufferDesc.RefreshRate.Denominator = 1;
	}
	swapChainDesc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT | DXGI_USAGE_UNORDERED_ACCESS;
	swapChainDesc.OutputWindow = _hwnd;
	swapChainDesc.SampleDesc.Count = 1;
	swapChainDesc.SampleDesc.Quality = 0;
	swapChainDesc.Windowed = !_fullscreen;
	swapChainDesc.BufferDesc.ScanlineOrdering = DXGI_MODE_SCANLINE_ORDER_UNSPECIFIED;
	swapChainDesc.BufferDesc.Scaling = DXGI_MODE_SCALING_UNSPECIFIED;
	swapChainDesc.SwapEffect = DXGI_SWAP_EFFECT_DISCARD;
	swapChainDesc.Flags = 0;

	featureLevel = D3D_FEATURE_LEVEL_11_0;
	uint flags = D3D11_CREATE_DEVICE_SINGLETHREADED;
	flags |= D3D11_CREATE_DEVICE_DEBUG;
#ifdef MDEBUG
#endif
	// create swapchain && D3D device && D3D device context
	result = D3D11CreateDeviceAndSwapChain(NULL, D3D_DRIVER_TYPE_HARDWARE, NULL, flags,
		&featureLevel, 1, D3D11_SDK_VERSION, &swapChainDesc, &m_swapChain, &m_device,
		NULL, &m_context);
	if(FAILED(result))
	{
		errorDX("D3D::init() - D3D11CreateDeviceAndSwapChain()", result);
		return;
	}

	result = m_swapChain->GetBuffer(0, __uuidof(ID3D11Texture2D), (LPVOID*)&backBufferPtr);
	if(FAILED(result))
	{
		errorDX("D3D::init() - IDXGISwapChain::GetBuffer()", result);
		return;
	}

	result = m_device->CreateRenderTargetView(backBufferPtr, NULL, &m_renderTargetView);
	if(FAILED(result))
	{
		errorDX("D3D::init() - ID3D11Device::CreateRenderTargetView()", result);
		return;
	}

	backBufferPtr->Release();
	backBufferPtr = 0;

	viewport.Width = (float)_ext.x;
	viewport.Height = (float)_ext.y;
	viewport.MinDepth = 0.0f;
	viewport.MaxDepth = 1.0f;
	viewport.TopLeftX = 0.0f;
	viewport.TopLeftY = 0.0f;

	m_context->RSSetViewports(1, &viewport); 
	
}

D3D::~D3D()
{
	SafeReleaser<ID3D11Device>()(m_device);
	SafeReleaser<ID3D11DeviceContext>()(m_context);
	SafeReleaser<ID3D11RenderTargetView>()(m_renderTargetView);
	SafeReleaser<IDXGISwapChain>()(m_swapChain);
}

ID3D11Device *D3D::getDevice() const
{
	return m_device;
}

ID3D11DeviceContext *D3D::getContext() const
{
	return m_context;
}

IDXGISwapChain *D3D::getSwapChain() const
{
	return m_swapChain;
}
bool D3D::getAdapterInfo(uint2 _ext, uint &_numerator, uint &_denominator)
{
	HRESULT result;
	IDXGIFactory * factory;
	IDXGIAdapter * adapter;
	IDXGIOutput * adapterOutput;
	uint numModes;
	size_t stringLength;
	DXGI_MODE_DESC * displayModeList;
	DXGI_ADAPTER_DESC adapterDesc;

		// find numerator && denominator of the refresh rate
	// DirectX graphics interface factory
	result = CreateDXGIFactory(__uuidof(IDXGIFactory), (void **) &factory);
	if(FAILED(result))
	{
		errorDX("D3D::init() - CreateDXGIFactory()", result);
		return false; 
	}

	// create adapter for the primary graphics interface
	result = factory->EnumAdapters(0, &adapter);
	if(FAILED(result))
	{
		errorDX("D3D::init() - IDXGIFactory::EnumAdapters()", result);
		return false;
	}

	// enumerate adapter output
	result = adapter->EnumOutputs(0, &adapterOutput);
	if(FAILED(result))
	{
		errorDX("D3D::init() - IDXGIAdapter::EnumOutputs()", result);
		return false;
	}

	// get the number of modes that fit the DXGI_FORMAT_R8G8B8A8_UNORM display
	// format for the adapter output
	result = adapterOutput->GetDisplayModeList(DXGI_FORMAT_R8G8B8A8_UNORM,
		DXGI_ENUM_MODES_INTERLACED, &numModes, NULL);
	if(FAILED(result))
	{
		errorDX("D3D::init() - IDXGIOutput::GetDisplayModeList()", result);
		return false;
	}

	displayModeList = new DXGI_MODE_DESC[numModes];
	if(!displayModeList)
	{
		errorGeneral("D3D::init()", "new DXGI_MODE_DESC()");
		return false;
	}

	result = adapterOutput->GetDisplayModeList(DXGI_FORMAT_R8G8B8A8_UNORM,
		DXGI_ENUM_MODES_INTERLACED, &numModes, displayModeList);
	if(FAILED(result))
	{
		errorDX("D3D::init() - IDXGIOutput::GetDisplayModeList()", result);
		return false;
	}

	// find the correct numerator && denominator
	for(uint i = 0; i < numModes; i++) 
	{
		if(displayModeList[i].Width == (unsigned int)_ext.x
			&&	displayModeList[i].Height == (unsigned int)_ext.y)
		{
			_numerator = displayModeList[i].RefreshRate.Numerator;
			_denominator = displayModeList[i].RefreshRate.Denominator;
		}
	}

	// get adapter name && memory size
	result = adapter->GetDesc(&adapterDesc);
	if(FAILED(result))
	{
		errorDX("D3D::init() - IDXGIAdapter::GetDesc()", result);
		return false;
	}

	m_videoCardMemory = (int)(adapterDesc.DedicatedVideoMemory / (1 << 20));
	if(wcstombs_s(&stringLength, m_videoCardDescription, 128, adapterDesc.Description, 128))
	{
		errorWin("D3D::init() - wcstombs_s()");
		return false;
	}

	delete[] displayModeList;
	displayModeList = 0;

	adapterOutput->Release();
	adapterOutput = 0;

	adapter->Release();
	adapter = 0;

	factory->Release();
	factory = 0;

	return true;
}

