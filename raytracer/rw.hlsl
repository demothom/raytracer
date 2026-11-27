//#define numThreads 1
//#define num_cst_rw_x 1
//#define num_cst_rw_y 256
//#define width 512
//#define height 512


Texture2D<float> input			: register(t0);
RWTexture2D<float> output		: register(u0);


static const float scale = 0.5f;
static const float iscale = 1.0f / scale;
static const float scale2 = scale * scale;
static const float scale3 = scale2 * scale;
static const float scale4 = scale2 * scale2;

static const float4 hsv = {1.0f, scale, scale2, scale3};

static const float ha = 0.5f;

static const float hfx1  = 1.0f;
static const float hfx0 = scale * hfx1;
static const float hdfx1 = (iscale - scale) * hfx1 * ha;
static const float hdfx0 = scale * hdfx1;

static const float4 hfx = {hfx0, hdfx0, hdfx1, hfx1};
static const float4x4 hm =
{
	 2.0f,  1.0f,  1.0f, -2.0f,
	-3.0f, -2.0f, -1.0f,  3.0f,
	 0.0f,  1.0f,  0.0f,  0.0f,
	 1.0f,  0.0f,  0.0f,  0.0f
};

static const float4 hc = mul(hm, hfx);

inline float hermite(float _t, float4 _fx)
{
	float4 c = mul(hm, _fx);
	return ((c.x * _t + c.y) * _t + c.z) * _t + c.w;
}

inline float hermite(float _t)
{
	return ((hc.x * _t + hc.y) * _t + hc.z) * _t + hc.w;
}

#if 0
static const float3x3 hlm =
{
	-0.0444f, 0.6208f, 0.8497f,
	-0.0089f, 0.0992f, -0.0238,
	0.0111, -0.15, 0.0362
};
#endif

cbuffer cbRWPos : register(b0)
{
	uint4 p[numThreads];
	uint4 l[numThreads];
	uint4 lps[numThreads];
	uint numLightSamples;
	uint3 pad;
};

#if 1
[numthreads(num_cst_rw_x, num_cst_rw_y, 1)]
void main(uint3 DTid : SV_DispatchThreadID, uint3 GTid : SV_GroupThreadID)
{
	float c = 0.0f;
	bool activeCol = false;

	for(uint j = 0; j < numThreads; j++)
	{		
		if(p[j].y == DTid.x)
		{
			//continue;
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
	output[DTid.yx] = c;
}
#endif

#if 0
[numthreads(256 / numThreads, numThreads, 1)]
void main(uint3 DTid : SV_DispatchThreadID, uint3 GTid : SV_GroupThreadID)
{
	float4 c = input[DTid.xy];
	float2 len = p[GTid.y].xy - DTid.yx;

	if(len.x < 0.0f)
	{
		len.x += height;
	}

	float s = scale4;
	float4 t = len.y + len.x * width / numThreads - lps[GTid.y];
	float4 index = step(0, (int4)t) * (1.0f - step((int4)l[GTid.y] - 1, (int4)t));

	if(any(index))
	{
		t /= l[GTid.y];
		s = dot(hsv, index) * hermite(dot(1.0f - t, index));
		c = colors[GTid.y & 0x7];
	}

	output[DTid.xy] = c * s;
}
#endif

#if 0
[numthreads(256 / numThreads, numThreads, 1)]
void main(uint3 DTid : SV_DispatchThreadID, uint3 GTid : SV_GroupThreadID)
{
	float c = scale4 * input[DTid.xy];
	uint j = GTid.y;
		
	float2 len = p[j].xy - DTid.yx;
	if(len.x < 0.0f)
	{
		len.x += height;
	}

	float t = len.y + len.x * width / numThreads;

	if(t >= 0.0f && t <= lps[j].w)
	{
		float s = 1.0f;
		if(t <= lps[j].x)
		{
			t /= -l[j].x ;
		}
		else if(t <= lps[j].y)
		{
			t = (lps[j].x - t) / l[j].y;
			s = scale;
		}
		else if(t <= lps[j].z)
		{

			t = (lps[j].y - t) / l[j].z;
			s = scale2;
		}
		else
		{
			t = (lps[j].z - t) / l[j].w;
			s = scale3;
		}
		s *= hermite(t + 1.0f);		
		c = s;	
	}
	output[DTid.xy] = c;
}
#endif


#if 0
[numthreads(256 / numThreads, numThreads, 1)]
void main(uint3 DTid : SV_DispatchThreadID, uint3 GTid : SV_GroupThreadID)
{
	float4 c = input[DTid.xy];

	uint j = GTid.y;

	float2 len;
	len.x = p[j].x - DTid.y;
	len.y = p[j].y - DTid.x - 1;
	if(len.x < 0.0f)
	{
		len.x += height;
	}

	float t = (len.y + len.x * width / numThreads);

	if(t >= 0.0f && t < lps[j].w)
	{
		float s;
		float4 f = {scale, scale2 - 1.0f, scale - iscale, 1.0f};
		if(t < lps[j].y)
		{ 
			float3 a = mul(hlm, l[j].xyz);
			float len = a.x * (1 << 12) + a.y * (1 << 8) + a.z * (1 << 4);


			f.y *= ha / (lps[j].z);
			//f.z *= -1.0f / (lps[j].y);// (2.0f * l[j].x - 2.0f * l[j].y + l[j].z);
			f.z *= ha / len;

			t = 1.0f - t / l[j].x;
			s = 1.0f;
		}
		else if(t < lps[j].z)
		{
			f.y *= ha / (l[j].w + l[j].z);
			f.z *= ha / (lps[j].z);

			t = 1.0f - (t - lps[j].x) / l[j].y;
			s = scale;
		}
		else //if(t < lps[j].z)
		{

			f.y *= ha / (l[j].w + l[j].z);
			f.z *= ha / (l[j].z + l[j].y);

			t = 1.0f - (t - lps[j].y) / l[j].z;
			s = scale2;
		}
		//else
		//{
		//	t = 1.0f - (t - lps[j].z) / l[j].w;
		//	s = scale3;
		//}
		c = s * hermite(t, f) * colors[j & 0x7];
	}
	else
	{
		c *= scale2;
	}
	output[DTid.xy] = c;
}
#endif

#if 0
[numthreads(256 / numThreads, numThreads, 1)]
void main(uint3 DTid : SV_DispatchThreadID, uint3 GTid : SV_GroupThreadID)
{
	float4 c = float4(0.0f, 0.0f, 0.0f, 0.0f);
	float w = width * numThreads;
	float h = height;

	float4 x, y;

	x.x = 8.0f * DTid.x / w;
	x.y = 2.0f * DTid.x / w - 0.25f;
	x.z = 4.0f * DTid.x / w - 5.0f / 2.0f;
	x.w = 8.0f * DTid.x / w - 7.0f;

	float4 f;
	f.x = scale;
	f.y = -1.0f * ((1.0f - scale2) / (x.w - x.y));// - (1.0f - scale) / (x.w - x.z));
	f.z = -1.0f * ((iscale - scale) / (2.0f * x.w - 4.0f * x.z + 3.0f * x.y - x.x));// -(iscale - 1.0f) / (x.w - x.z));
	f.w = 1.0f;

	y.x = hermite(x.x);
	y.y = hermite(x.y);
	y.z = hermite(x.z);
	y.w = hermite(x.w, f);


	if(0
	   //|| (abs(h - (float)DTid.y - (y.x * h)) < 0.6f)
	   //|| (abs(h - (float)DTid.y - (y.y * h)) < 0.6f)
	   //|| (abs(h - (float)DTid.y - (y.z * h)) < 0.6f)
	   || (abs(h - (float)DTid.y - (y.w * h)) < 0.6f)
	   )
	{
		c.x = 1.0f;
		c.y = 1.0f;
	}

	y.x = scale * hermite(x.x);
	y.y = scale * hermite(x.y);
	y.z = scale * hermite(x.z);
	y.w = scale * hermite(x.w);

	f.x = scale2;
	f.y = -1.0f * ((scale - scale3) / (x.z - x.x));// -(scale - scale2) / (x.z - x.y));
	f.z = -1.0f * ((1.0f - scale2) / (x.w - x.y));// -(1.0f - scale) / (x.w - x.z));
	f.w = scale;

	y.z = hermite(x.z, f);

	if(0
		//|| (abs(h - (float)DTid.y - (y.x * h)) < 0.6f)
		//|| (abs(h - (float)DTid.y - (y.y * h)) < 0.6f)
		|| (abs(h - (float)DTid.y - (y.z * h)) < 0.6f)
		//|| (abs(h - (float)DTid.y - (y.w * h)) < 0.6f)
		)
	{
		c.y = 1.0f;
	}

	y.x = scale2 * hermite(x.x);
	y.y = scale2 * hermite(x.y);
	y.z = scale2 * hermite(x.z);
	y.w = scale2 * hermite(x.w);


	f.x = scale3;
	f.y = -0.5f * ((scale2 - scale4) / (x.z - x.x));// -(scale2 - scale3) / (x.y - x.x));
	f.z = -1.0f * ((scale - scale3) / (x.z - x.x));// -(scale - scale2) / (x.z - x.y));
	f.w = scale2;

	y.y = hermite(x.y, f);

	if(0
		//|| (abs(h - (float)DTid.y - (y.x * h)) < 0.6f)
		|| (abs(h - (float)DTid.y - (y.y * h)) < 0.6f)
		//|| (abs(h - (float)DTid.y - (y.z * h)) < 0.6f)
	 //   || (abs(h - (float)DTid.y - (y.w * h)) < 0.6f)
		)
	{
		c.z = 1.0f;
	}

	y.x = scale3 * hermite(x.x);
	y.y = scale3 * hermite(x.y);
	y.z = scale3 * hermite(x.z);
	y.w = scale3 * hermite(x.w);
	
	if(0
	    || (abs(h - (float)DTid.y - (y.x * h)) < 0.6f)
		//|| (abs(h - (float)DTid.y - (y.y * h)) < 0.6f)
		//|| (abs(h - (float)DTid.y - (y.z * h)) < 0.6f)
		//|| (abs(h - (float)DTid.y - (y.w * h)) < 0.6f)
		)
	{
		c.x = 1.0f;
	}



	//if(abs((float)DTid.y - 0.5f * h) < 0.9f)
	if(DTid.y == (uint)(height * (1.0f - scale)) 
	   || DTid.y == (uint)(height * (1.0f - scale2))
	   || DTid.y == (uint)(height * (1.0f - scale3))
	   || DTid.y == (uint)(height * (1.0f - scale4))
	   )
	{
		c.x = 1.0f;
		c.y = 1.0f;
		c.z = 1.0f;
	}
	output[DTid.xy] = c;
}
#endif


#if 0
[numthreads(256 / numThreads, numThreads, 1)]
void main(uint3 DTid : SV_DispatchThreadID, uint3 GTid : SV_GroupThreadID)
{
	float4 c = input[DTid.xy];

	uint j = GTid.y;

	float2 len;
	len.x = p[j].x - DTid.y;
	len.y = p[j].y - DTid.x - 1;
	if(len.x < 0.0f)
	{
		len.x += height;
	}

	float t = (len.y + len.x * width / numThreads);

	if(t >= 0.0f && t < lps[j].x)
	{

		t = 1.0f - t / l[j].x;
		c = t * colors[j & 0x7];
	}
	else
	{
		c *= scale;
	}

	output[DTid.xy] = c;
}
#endif