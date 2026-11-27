#include "wardbrdf.h"

float3 WardBRDF::f(const Isect &_isect, const float3 &_out) const
{
	float3 w = _isect.m->kd * g_ipi;
	float nv = dot(_isect.n, _isect.v);

	if(nv <= g_eps)
	{
		return w;
	}

	float nl = dot(_isect.n, _out);
	if(nl <= g_eps)
	{
		return w;
	}
	
	float3 h = normalize(_out + _isect.v);
	float nh = dot(_isect.n, h);
	if(nh <= g_eps)
	{
		return w;
	}

	float inh = 1.0f / nh;
	float tanhn2 = inh * inh - 1.0f; // tan^2(acos(x)) = 1 / x^2 - 1
	float s = expf(-tanhn2 * _isect.m->ialpha2)
		/ (_isect.m->alpha2 * 4.0f * g_pi * sqrt(nl * nv));
	w += s * _isect.m->ks;

	check(w, "WardBRDF::f()");

	return w;

}


float WardBRDF::specularSample(const Isect &_isect, float3 &_dir) const
{	
	mat3 tsm = tangentSpaceMatrix(_isect.n);

	float u = rand_01e();
	float v = rand_02pi();
	float3 h, rnd;

	float tantheta = _isect.m->alpha * sqrt(-logf(u));
	float tantheta2 = tantheta * tantheta;
	float costheta2 = 1.0f / (1.0f + tantheta2);
	float costheta = sqrtf(costheta2);		// cos(arctan(x)) = 1 / sqrt(1 + x^2)
	float sintheta = tantheta * costheta;

	rnd.y = costheta;
	rnd.x = sintheta * cosf(v);
	rnd.z = sintheta * sinf(v);
	h = tsm * rnd;

	float vh = dot(h, _isect.v);
	if(vh <= 0.0f)
	{
		return 0.0f;
	}

	_dir = mirror(_isect.v, h);
	float pdf = pdfSpecular(_isect, _dir, tantheta2, costheta, vh);

	check(pdf, "WardBRDF::specularSample()");

	return pdf;
}

float WardBRDF::pdfSpecular(const Isect &_isect, const float3 &_dir) const
{
	float pdf = 0.0f;
	
	float3 h = normalize(_isect.v + _dir);
	float costheta = dot(h, _isect.n);

	if(costheta < g_eps)
	{
		return pdf;
	}

	float vh = dot(_isect.v, h);

	if(vh < g_eps)
	{
		return pdf;
	}

	float costheta2 = costheta * costheta;
	float tantheta2 = 1.0f / costheta2 - 1.0f; // tan^2(acos(x)) = 1 / x^2 - 1
	pdf = pdfSpecular(_isect, _dir, tantheta2, costheta, vh);
	
	check(pdf, "WardBRDF::pdfSpecular()");
	
	return pdf;
}

float WardBRDF::pdfSpecular(const Isect &_isect, const float3 &_dir, float _tantheta2, float _costheta, float _vh) const
{
	float costheta3 = _costheta * _costheta * _costheta;
	return expf(-_tantheta2 * _isect.m->ialpha2) 
			/ (_isect.m->alpha2 * 4.0f * g_pi  * _vh * costheta3);
}
