#include "mdwardbrdf.h"


float3 MDWardBRDF::f(const Isect &_isect, const float3 &_out) const
{
	float3 w = _isect.m->kd * g_ipi;

	float3 h = (_isect.v + _out);
	float nh = dot(_isect.n, h);
	if(nh <= 0.0f)
	{
		return w;
	}

	float hh = dot(h, h);
	if(hh <= 0.0f)
	{
		return w;
	}

	float inh = 1.0f / nh;
	float inh2 = inh * inh;
	float inh4 = inh2 * inh2;
	float tanhn2 = hh * inh2 - 1.0f;

	float s = expf(-tanhn2 * _isect.m->ialpha2) * hh * _isect.m->ialpha2 * g_ipi * inh4;

	w += s * _isect.m->ks;

	check(w, "MDWardBRDF::f()");
	
	return w;
}


float MDWardBRDF::pdfSpecular(const Isect &_isect, const float3 &_dir, float _tantheta2, float _costheta, float _vh) const
{
	float pdf = 0.0f;
	
	float ln = dot(_dir, _isect.n);
	if(ln <= 0.0f)
	{
		return pdf;
	}

	float3 h = _isect.v + _dir;
	float nh = dot(_isect.n, h);
	if(nh <= 0.0f)
	{
		return pdf;
	}

	float hh = dot(h, h);
	if(hh <= 0.0f)
	{
		return pdf;
	}

	float inh = 1.0f / nh;
	float inh2 = inh * inh;
	float inh3 = inh2 * inh;
	float tanhn2 = hh * inh2 - 1.0f;


	pdf = expf(-tanhn2 * _isect.m->ialpha2) * 0.5f * _isect.m->ialpha2 * g_ipi * inh3 * hh / ln;

	return pdf;
}
