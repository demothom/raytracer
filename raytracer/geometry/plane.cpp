#include "plane.h"

bool Plane::isect(Ray &_ray, Isect &_isect) const
{
	if(!isect(_ray))
	{
		return false;
	}

	_isect.n = n;
	_isect.m = m_material;
	_isect.p = _ray.origin + _ray.t * _ray.dir;

	return true;
}

bool Plane::isect(Ray &_ray) const
{
	float NdotD = dot(n, _ray.dir);
	if(NdotD >= 0.0f)
	{
		return false;
	}

	float t = (d - dot(n, _ray.origin)) / NdotD;

	if(t >= _ray.t || t < 0.0f)
	{
		return false;
	}
	
	_ray.t = t;

	return true;
}

float3 Plane::getCenter() const
{
	return 0.0f;
}