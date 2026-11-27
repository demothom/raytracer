#include "phongbrdf.h"


float3 PhongBRDF::f(const Isect &_isect, const float3 &_out) const
{
	float3 w = _isect.m->kd * g_ipi;
	float3 h = normalize(_out + _isect.v);
	float nh = dot(h, _isect.n);

	if(nh > 0.0f)
	{
		w += _isect.m->ks * (_isect.m->ns + 8.0f) * g_ipi * 0.125f * powf(nh, _isect.m->ns);
	}

	return w;
}

float PhongBRDF::specularSample(const Isect &_isect, float3 &_dir) const
{
	mat3 tsm = tangentSpaceMatrix(mirror(_isect.v, _isect.n));

	float u = 1.0f - rand_01();
	float v =  rand_02pi();
	float3 rnd;

	float costheta = powf(u, _isect.m->inspp);
	float sintheta = sqrtf(1.0f - costheta * costheta);

	rnd.y = costheta;
	rnd.x = sintheta * cosf(v);
	rnd.z = sintheta * sinf(v);

	_dir = tsm * rnd;

	if(dot(_dir, _isect.n) <= 0.0f)
	{
		return 0.0f;
	}

	float pdf = 0.5f * g_ipi * (_isect.m->ns + 1.0f) * u / costheta;

	return pdf;
}

float PhongBRDF::pdfSpecular(const Isect &_isect, const float3 &_dir) const
{
	float pdf = 0.0f;


	float3 r = mirror(_isect.v, _isect.n);
	float costheta = dot(r, _dir);

	if(costheta < g_eps)
	{
		return pdf;
	}

	return 0.5f * g_ipi * (_isect.m->ns + 1.0f) * powf(costheta, _isect.m->ns);
}
