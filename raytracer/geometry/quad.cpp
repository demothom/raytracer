#include "quad.h"

Quad::Quad(float3_ptr4 _p, float3_ptr4 _n, float2_ptr4 _t, std::shared_ptr<Material> _m)
	: p(_p)
	, n(_n)
	, t(_t)
	, SceneObject(_m) 
{
}

bool Quad::isect(Ray &_ray, Isect &_isect) const
{
	return false;
}

bool Quad::isect(Ray &_ray) const
{
	return false;
}

std::shared_ptr<AABB> Quad::createAABB() const
{
	return std::make_shared<AABB>(min(*p.x, *p.y, *p.z, *p.w), max(*p.x, *p.y, *p.z, *p.w));
}

float3 Quad::getCenter() const
{
	return 0.25f * (*p.x + *p.y + *p.z + *p.w);
}