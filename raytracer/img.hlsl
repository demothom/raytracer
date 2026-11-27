//#define numThreads 8

RWTexture2D<float4> output		: register(u0);
Texture2D<float4> img			: register(t0);
Texture2D<float4> lightImg		: register(t1);
SamplerState sam				: register(s0);

static const float4 colors[] =
{
	  float4(0.2f, 0.2f, 1.0f, 0.0f)
	//, float4(1.0f, 0.2f, 0.2f, 1.0f)
	//, float4(0.2f, 1.0f, 0.2f, 1.0f)
	//, float4(1.0f, 1.0f, 0.2f, 1.0f)

	//, float4(0.2f, 1.0f, 1.0f, 1.0f)
	//, float4(1.0f, 0.6f, 0.2f, 1.0f)
	//, float4(0.2f, 0.4f, 1.0f, 1.0f)
	//, float4(0.4f, 0.2f, 1.0f, 1.0f)
};

static const float4 tm = {0.2126f, 0.7152f, 0.0722f, 0.0f};
static const float ilwhite2 = 1.0f;

float tonemap(float _l)
{
	return _l * (1.0f + _l * ilwhite2) / (1.0f + _l);
}

cbuffer cbRWPos : register(b0)
{
	uint4 p[numThreads];
	uint4 l[numThreads];
	uint4 lps[numThreads];
	float numLightSamples;
	uint3 pad;
}

float threadActivity(uint3 DTid)
{
	float c = 0.0f;
	bool activeCol = false;

	for(uint j = 0; j < numThreads; j++)
	{
		if(p[j].y == DTid.x)
		{
			activeCol = true;
		}

		uint2 len = p[j].xy - DTid.yx;
		if(len.y < 0.0f)
		{
			len.y += width;
		}

		float t = len.x + len.y * height + 1;

		if(t >= 0.0f && t <= lps[j].w)
		{
			t = -t / (lps[j].w + 1.0f) + 1.0f;
			float s = t * t * (3.0f - 2.0f * t);
			c += s;
		}
	}

	if(activeCol)
	{
		c += 0.1f;
	}
	return c;
}


[numthreads(num_cst_img_x, num_cst_img_y, 1)]
void main(uint3 DTid : SV_DispatchThreadID, uint3 GTid : SV_GroupThreadID)
{
	float4 c = img[DTid.yx];
	float4 lc = lightImg[DTid.yx];
	if(c.w <= 0.0f)
	{
		c.w = 1.0f;
	}
	c /= c.w;
	if(lc.w <= 0.0f)
	{
		lc.w = 1.0f;
	}
	c += 1.f * float4(lc.xyz / numLightSamples, 0.0f);
	c += 2.0f * colors[0] * threadActivity(DTid);
	output[DTid.xy] = c;
}

