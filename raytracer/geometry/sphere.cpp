#include "sphere.h"

bool Sphere::isect(Ray &_ray, Isect &_isect) const
{
	if(!isect(_ray))
	{
		return false;
	}

	_isect.p = _ray.origin + _ray.t * _ray.dir;
	_isect.m = m_material;
	_isect.n = (_isect.p - c) / r;

	return true;
}

bool Sphere::isect(Ray &_ray) const
{
	float a, b, d, disc, t;
	a = dot(_ray.dir, _ray.dir);
	b = 2.0f * dot(_ray.dir, _ray.origin - c);
	d = dot(_ray.origin - c, _ray.origin - c) - r * r;
	disc = b * b - 4.0f * a * d;

	if(disc < 0.0f)
	{
		return false;
	}

	float sd = disc < g_eps ? 0.0f : sqrt(disc);
	t = -0.5f * (b + sd) / a;

	if(t >= _ray.t || t < 0.0f)
	{
		return false;
	}

	_ray.t = t;
	return true;
}


float Sphere::surfSample(const float3 &_origin, Isect &_isect) const
{
	float u = 1.0f - 2.0f * rand_01();
	float v = rand_02pi();
	float costheta = u;
	float sintheta = sqrt(1.0f - u * u);

	_isect.n.y = costheta;
	_isect.n.x = cos(v) * sintheta;
	_isect.n.z = sin(v) * sintheta;

	_isect.p = _isect.n * r + c;
	_isect.m = m_material;
	return 1.0f / surface();
}

std::shared_ptr<AABB> Sphere::createAABB() const
{
	float3 v = m_tr * float4(c, 1.0f);
	return std::make_shared<AABB>(v - r, v + r);
}

float3 Sphere::getCenter() const
{
	return c;
}

float Sphere::surface() const
{
	return 4.0f * g_pi * r * r;
}