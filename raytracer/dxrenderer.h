#pragma once

#include "d3d.h"
#include "img.h"

struct cbRWPos
{
	uint4 p[g_numThreads];
	uint4 l[g_numThreads];
	uint4 lps[g_numThreads];
	float numLightSamples;
	uint3 pad;
};

class DXRenderer
{
public:
	DXRenderer();
	~DXRenderer();
	bool init(HWND _hwnd, uint2 ext, bool vsync, bool fullscreen,
			  std::shared_ptr<Img> img, std::shared_ptr<Img> lightImg);
	bool frame();

private:

	bool createShaderResource();
	bool createShader(HWND hwnd, const std::string& csFilename, ID3D11ComputeShader **cs);
	void outputShaderErrorMessage(ID3D10Blob *errorMessage, HWND hwnd, const std::string& shaderFilename);
	void swapResources();

	std::shared_ptr<D3D> m_d3d;
	std::shared_ptr<Img> m_img[2];
	ID3D11ComputeShader *m_cs[2]; //img, rw, ... 
	ID3D11Texture2D *m_tex[3]; //img, light img, rw0, rw1, ... 
	ID3D11ShaderResourceView *m_srv[3];
	ID3D11UnorderedAccessView *m_uav[2];
	ID3D11Buffer *m_rwposbuffer;
	cbRWPos m_rwpos;
	ID3D11SamplerState *m_sampler;
};

