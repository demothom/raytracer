#include "point.h"


float Point::surfSample(const float3 &_origin, Isect &_isect) const
{
	float u = 1.0f - 2.0f * rand_01();
	float v = rand_02pi();
	float costheta = u;
	float sintheta = sqrt(1.0f - u * u);

	_isect.n.y = costheta;
	_isect.n.x = cos(v) * sintheta;
	_isect.n.z = sin(v) * sintheta;

	_isect.p = p;
	_isect.m = m_material;
	return 0.25f * g_ipi;
}

bool Point::isect(Ray &_ray, Isect &_isect) const
{
	return false;
}

bool Point::isect(Ray &_ray) const
{
	return false;
}

std::shared_ptr<AABB> Point::createAABB() const
{
	float3 minmax = p + float3(m_tr[0][3], m_tr[1][3], m_tr[2][3]);
	return std::make_shared<AABB>(minmax, minmax);
}

float3 Point::getCenter() const
{
	return p;
}