#include "dxrenderer.h"

DXRenderer::DXRenderer()
{
}

DXRenderer::~DXRenderer()
{
	for(uint i = 0; i < 2; i++)
	{
		SafeReleaser<ID3D11ComputeShader>()(m_cs[i]);
	}
	for(uint i = 0; i < 3; i++)
	{
		SafeReleaser<ID3D11Texture2D>()(m_tex[i]);
		SafeReleaser<ID3D11ShaderResourceView>()(m_srv[i]);
		SafeReleaser<ID3D11UnorderedAccessView>()(m_uav[i]);
	}
	SafeReleaser<ID3D11SamplerState>()(m_sampler);

}

bool DXRenderer::init(HWND _hwnd, uint2 _ext, bool _vsync, bool _fullscreen, 
					  std::shared_ptr<Img> _img, std::shared_ptr<Img> _lightImg)
{
//	HRESULT result;

	for(uint i = 0; i < g_numThreads; i++)
	{
		m_rwpos.p[i] = 0u;
		m_rwpos.l[i] = 1u;
		m_rwpos.lps[i] = 0u;
	}

	m_d3d = std::make_shared<D3D>(_hwnd, _ext, _vsync, _fullscreen);
	m_img[0] = _img;
	m_img[1] = _lightImg;

	if(!createShaderResource())
	{
		return false;
	}

	if(!createShader(_hwnd, std::string(g_projDir + "img.hlsl"), &m_cs[0]))
	{
		return false;
	}

	if(!createShader(_hwnd, std::string(g_projDir + "rw.hlsl"), &m_cs[1]))
	{
		return false;
	}

	
	//D3D11_SAMPLER_DESC SSDesc = CD3D11_SAMPLER_DESC(CD3D11_DEFAULT());
 //   SSDesc.Filter = D3D11_FILTER_MIN_MAG_MIP_LINEAR;
 //   SSDesc.AddressU = D3D11_TEXTURE_ADDRESS_WRAP;
 //   SSDesc.AddressV = D3D11_TEXTURE_ADDRESS_WRAP;
 //   SSDesc.MipLODBias = 0;
 //   SSDesc.ComparisonFunc = D3D11_COMPARISON_NEVER;
 //   SSDesc.MaxAnisotropy = 16;
 //   SSDesc.MinLOD = 0;
 //   SSDesc.MaxLOD = D3D11_FLOAT32_MAX;

	//result = m_d3d->getDevice()->CreateSamplerState(&SSDesc, &m_sampler);
	//if(FAILED(result))
	//{
	//	errorDX("DXRenderer::init() - D3DX11Device::CreateSamplerState()", result);
	//	return false;
	//}
	//m_d3d->getContext()->CSSetSamplers(0, 1, &m_sampler);

	return true;
}


bool DXRenderer::createShaderResource()
{
	HRESULT result;
	ID3D11Texture2D *backBuffer;
	result = m_d3d->getSwapChain()->GetBuffer(0, __uuidof(ID3D11Texture2D), (LPVOID *)&backBuffer);

	if(FAILED(result))
	{
		errorDX("DXRenderer::createShaderResource() - IDXGISwapChain::GetBuffer()", result);
		return false;
	}

	D3D11_TEXTURE2D_DESC desc;
	ZeroMemory(&desc, sizeof(desc));
	backBuffer->GetDesc(&desc);
	desc.Width = m_img[0]->getHeight();
	desc.Height = m_img[0]->getWidth();
	desc.Format = DXGI_FORMAT_R32G32B32A32_FLOAT;
	desc.BindFlags = D3D11_BIND_SHADER_RESOURCE;
	desc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
	desc.Usage = D3D11_USAGE_DYNAMIC;

	for(uint i = 0; i < 2; i++)
	{
		result = m_d3d->getDevice()->CreateTexture2D(&desc, NULL, &m_tex[i]);
		if(FAILED(result))
		{
			errorDX("DXRenderer::createShaderResource() - ID3D11DeviceContext::CreateTexture2D()", result);
			backBuffer->Release();
			return false;
		}
	}
#if 0
	desc.Format = DXGI_FORMAT_R32_TYPELESS;
	desc.BindFlags = D3D11_BIND_SHADER_RESOURCE | D3D11_BIND_UNORDERED_ACCESS;
	desc.CPUAccessFlags = 0;
	desc.Usage = D3D11_USAGE_DEFAULT;

	for(uint i = 1; i < 2; i++)
	{
		result = m_d3d->getDevice()->CreateTexture2D(&desc, NULL, &m_tex[i]);
		if(FAILED(result))
		{
			errorDX("DXRenderer::createShaderResource() - ID3D11DeviceContext::CreateTexture2D()", result);
			backBuffer->Release();
			return false;
		}
	}
#endif
	result = m_d3d->getDevice()->CreateUnorderedAccessView(backBuffer, NULL, &m_uav[0]);
	if(FAILED(result))
	{
		errorDX("DXRenderer::createShaderResource() - ID3D11DeviceContext::CreateUnorderedAccessView()", result);
		backBuffer->Release();
		return false;
	}

	for(uint i = 0; i < 2; i++)
	{
		result = m_d3d->getDevice()->CreateShaderResourceView(m_tex[i], NULL, &m_srv[i]);
		if(FAILED(result))
		{
			errorDX("DXRenderer::createShaderResource() - ID3D11DeviceContext::CreateShaderResourceView()", result);
			backBuffer->Release();
			return false;
		}
	}

	backBuffer->Release();

#if 0
	D3D11_TEX2D_UAV dtu;
	dtu.MipSlice = 0;
	D3D11_UNORDERED_ACCESS_VIEW_DESC uavdesc;
	uavdesc.Format = DXGI_FORMAT_R32_FLOAT;
	uavdesc.ViewDimension = D3D11_UAV_DIMENSION_TEXTURE2D;
	uavdesc.Texture2D = dtu;

	D3D11_TEX2D_SRV dts;
	dts.MipLevels = 1;
	dts.MostDetailedMip = 0;
	D3D11_SHADER_RESOURCE_VIEW_DESC srvdesc;
	srvdesc.Format = DXGI_FORMAT_R32_FLOAT;
	srvdesc.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D;
	srvdesc.Texture2D = dts;

	for(uint i = 2; i < 3; i++)
	{
		result = m_d3d->getDevice()->CreateUnorderedAccessView(m_tex[i], &uavdesc, &m_uav[i]);
		if(FAILED(result))
		{
			errorDX("DXRenderer::createShaderResource() - ID3D11DeviceContext::CreateUnorderedAccessView()", result);
			backBuffer->Release();
			return false;
		}

		result = m_d3d->getDevice()->CreateShaderResourceView(m_tex[i], &srvdesc, &m_srv[i]);
		if(FAILED(result))
		{
			errorDX("DXRenderer::createShaderResource() - ID3D11DeviceContext::CreateShaderResourceView()", result);
			backBuffer->Release();
			return false;

		}
	}
#endif
	D3D11_BUFFER_DESC rwpd;
	rwpd.ByteWidth = sizeof(cbRWPos);
	rwpd.Usage = D3D11_USAGE_DYNAMIC;
	rwpd.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
	rwpd.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
	rwpd.MiscFlags = 0;
	rwpd.StructureByteStride = 0;
	
	result = m_d3d->getDevice()->CreateBuffer(&rwpd, NULL, &m_rwposbuffer);

	if(FAILED(result))
	{
		errorDX("DXRenderer::createShaderResource() - ID3D11DeviceContext::CreateBuffer()", result);
		return false;
	}

	return true;
}

bool DXRenderer::createShader(HWND _hwnd, const std::string& _csFilename, ID3D11ComputeShader **_cs)
{
	HRESULT result;
	ID3D10Blob *pCSBuf = NULL;
	ID3D10Blob *errorMessage = NULL;

	std::stringstream sst;
	const uint n = 8;
	std::string *name = new std::string[n + 1];
	std::string *val = new std::string[n + 1];
	D3D10_SHADER_MACRO macros[n];

	sst << "num_cst_rw_x"	<< ' ' << g_ncst_rw.x				<< ' '
		<< "num_cst_rw_y"	<< ' ' << g_ncst_rw.y				<< ' '
		<< "num_cst_img_x"	<< ' ' << g_ncst_img.x				<< ' '
		<< "num_cst_img_y"	<< ' ' << g_ncst_img.y				<< ' '
		<< "numThreads"		<< ' ' << g_numThreads				<< ' '
		<< "width"			<< ' ' << m_img[0]->getWidth()		<< ' '
		<< "height"			<< ' ' << m_img[0]->getHeight()		<< ' '
		//<< "lwhite"		<< ' ' << g_lwhite					<< ' '
		//<< "ilwhite2"		<< ' ' << g_ilwhite2				<< ' '
	;
	for(uint i = 0; i < n - 1; i++)
	{
		std::getline(sst, name[i], ' ');
		std::getline(sst, val[i], ' ');
		macros[i] = {name[i].c_str(), val[i].c_str()};
	}
	macros[n - 1] = {NULL, NULL};


	result = D3DCompileFromFile(std::wstring(_csFilename.begin(), _csFilename.end()).c_str(), macros, NULL, "main", "cs_5_0", NULL, NULL, &pCSBuf, &errorMessage );
	if(FAILED(result))
	{
		if(errorMessage)
		{
			outputShaderErrorMessage(errorMessage, _hwnd, _csFilename);
			return false;
		}
		else
		{
			errorDX("DXRenderer::createShader() - D3DX11CompileFromFile()", result);
			return false;
		}
	}
	result = m_d3d->getDevice()->CreateComputeShader(( DWORD* )pCSBuf->GetBufferPointer(), pCSBuf->GetBufferSize(), NULL, _cs);
    if(FAILED(result))
	{
		errorDX("DXRenderer::createShader() - D3DX11Device::CreateComputeShader()", result);
		pCSBuf->Release();
		return false;
	}
	
	pCSBuf->Release();
	return true;
}

void DXRenderer::outputShaderErrorMessage(ID3D10Blob *_errorMessage, HWND _hwnd, const std::string& _shaderFilename)
{
	char *compileErrors;
	size_t bufferSize;
	std::ofstream fout;

	compileErrors = static_cast<char *>(_errorMessage->GetBufferPointer());
	bufferSize = _errorMessage->GetBufferSize();
	fout.open("shader_error.txt");

	for(uint i = 0; i < bufferSize; i++)
	{
		fout << compileErrors[i];
	}

	fout.close();

	_errorMessage->Release();
	_errorMessage = 0;

	MessageBoxW(_hwnd, std::wstring(L"Error compiling shader. Check shader-error.txt for message.").c_str(), std::wstring(_shaderFilename.begin(), _shaderFilename.end()).c_str(), MB_OK);
}

bool DXRenderer::frame()
{
	HRESULT result;
	ID3D11DeviceContext *context = m_d3d->getContext();


	D3D11_MAPPED_SUBRESOURCE cbres;
	result = context->Map(m_rwposbuffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &cbres);
	if(FAILED(result))
	{
		errorDX("DXRenderer::frame() - ID3D11DeviceContext::Map()", result);
		return false;
	}

	cbRWPos *tpb = (cbRWPos *)cbres.pData;

	for(uint i = 0; i < g_numThreads; i++)
	{
		int2 len;
		len.x = m_img[0]->getrwpos()[i].x - m_rwpos.p[i].x;
		len.y = m_img[0]->getrwpos()[i].y - m_rwpos.p[i].y;
		if(len.y < 0.0f)
		{
			len.y += m_img[0]->getWidth();
		}
		int l = len.x + len.y * m_img[0]->getHeight() / g_numThreads;
		m_rwpos.p[i] = uint4(m_img[0]->getrwpos()[i], m_rwpos.p[i].xy);
		m_rwpos.l[i] = uint4(l + 1u, m_rwpos.l[i].xyz);
		m_rwpos.lps[i] = uint4(0u, m_rwpos.lps[i].xyz + uint3(l));
		tpb->p[i] = m_rwpos.p[i];
		tpb->l[i] = m_rwpos.l[i];
		tpb->lps[i] = m_rwpos.lps[i];
	}

//	*(cbRWPos *)(cbres.pData) = m_rwpos;
	float ls = max(1.f, m_img[1]->getNumLightSamples());
	tpb->numLightSamples = ls;
	tpb->pad = uint3(0u);

	context->Unmap(m_rwposbuffer, 0);
	context->CSSetConstantBuffers(0, 1, &m_rwposbuffer);

	D3D11_MAPPED_SUBRESOURCE texres[2];
	for(uint i = 0; i < 2; i++)
	{
		result = context->Map(m_tex[i], 0, D3D11_MAP_WRITE_DISCARD, 0, &texres[i]);
		if(FAILED(result))
		{
			errorDX("DXRenderer::frame() - ID3D11DeviceContext::Map()", result);
			return false;
		}

		double4 *data = (double4 *)texres[i].pData;

		m_img[i]->getNewData(data);

		context->Unmap(m_tex[i], 0);
	}


	ID3D11UnorderedAccessView *uav[] = {NULL, NULL};
	ID3D11ShaderResourceView *srv[] = {m_srv[0], m_srv[1]};
#if 0
	context->CSSetUnorderedAccessViews(0, 1, &m_uav[1], NULL);
	context->CSSetShaderResources(0, 1, &m_srv[1]);
	context->CSSetShader(m_cs[1], NULL, 0);
	context->Dispatch((m_img->getWidth() + g_ncst_rw.x - 1) / g_ncst_rw.x, (m_img->getHeight() + g_ncst_rw.y - 1) / g_ncst_rw.y, 1);
	context->CSSetUnorderedAccessViews(0, 2, uav, NULL);
#endif	
	context->CSSetUnorderedAccessViews(0, 1, &m_uav[0], NULL);
	context->CSSetShaderResources(0, 2, srv);
	context->CSSetShader(m_cs[0], NULL, 0);
	context->Dispatch((m_img[0]->getWidth() + g_ncst_img.y - 1) / g_ncst_img.y, (m_img[0]->getHeight() + g_ncst_img.y - 1) / g_ncst_img.y, 1);

	srv[0] = NULL;
	srv[1] = NULL;
	context->CSSetUnorderedAccessViews(0, 2, uav, NULL);
	context->CSSetShaderResources(0, 2, srv);

	m_d3d->getSwapChain()->Present(1, 0);

	//swapResources();

	return true;
}

void DXRenderer::swapResources()
{
	ID3D11UnorderedAccessView *uav = m_uav[0];
	ID3D11ShaderResourceView *srv = m_srv[0];

	m_uav[0] = m_uav[1];
	m_srv[0] = m_srv[1];
	m_uav[1] = uav;
	m_srv[1] = srv;
}