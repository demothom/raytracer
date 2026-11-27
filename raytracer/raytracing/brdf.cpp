#include "brdf.h"
#include "phongbrdf.h"
#include <iostream>

float BRDF::getSample(const Isect &_isect, float3 &_dir) const
{
	float a = rand_01i();
	float pdf;

	if(a < _isect.m->p.x)
	{
		pdf = _isect.m->p.x * diffuseSample(_isect, _dir);
#if defined(BRDF_BALANCE)
		pdf += _isect.m->p.y * pdfSpecular(_isect, _dir);
#endif
	}
	else if(a < _isect.m->p.x + _isect.m->p.y)
	{
		pdf =  _isect.m->p.y * specularSample(_isect, _dir);
#if defined(BRDF_BALANCE)
		pdf += _isect.m->p.x * pdfDiffuse(_isect, _dir);
#endif
	}
	//else if(a < _isect.m->p.x + _isect.m->p.y + isect.m->p.z)
	//{
	//	pdf = transmissionSample(_isect, _dir);
	//}
	else
	{
		return 0.0f;
	}
	
	check(pdf, "BRDF::getSample()");

	return pdf;
}

float BRDF::diffuseSample(const Isect &_isect, float3 &_dir) const
{
	mat3 tsm = tangentSpaceMatrix(_isect.n);

	float u = rand_01();
	float v = rand_0u(2.0f * g_pi);
	float3 rnd;

	float costheta = sqrtf(1.0f - u);
	float sintheta = sqrtf(u);

	rnd.y = costheta;
	rnd.x = sintheta * cosf(v);
	rnd.z = sintheta * sinf(v);
	_dir = tsm * rnd;

	float pdf = g_ipi * costheta;

	check(pdf, "BRDF::diffuseSample()");

	return pdf;
}

float BRDF::transmissionSample(const Isect &_isect, float3 &_dir) const
{
	return 0.0f;
}

float BRDF::pdfSum(const Isect &_isect, const float3 &_dir) const
{
	float pdf = _isect.m->p.x * pdfDiffuse(_isect, _dir);
	if(_isect.m->p.y > 0.0f)
	{
		pdf += _isect.m->p.y * pdfSpecular(_isect, _dir);
	}
	check(pdf, "BRDF::pdfSum()");
	return pdf;
}

float BRDF::pdfDiffuse(const Isect &_isect, const float3 &_dir) const
{
	float nd = dot(_isect.n, _dir);
	if(nd <= 0.0f)
	{
		return 0.0f;
	}
	return g_ipi * nd;
}
