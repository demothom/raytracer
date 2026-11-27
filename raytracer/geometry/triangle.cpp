#include "triangle.h"

Triangle::Triangle(float3_ptr3 _p, float3_ptr3 _n, float2_ptr3 _t, std::shared_ptr<Material> _m)
	: p(_p), n(_n), t(_t), SceneObject(_m)
{
	u = *p.y - *p.x;
	v = *p.z - *p.x;
	normal = normalize(cross(u, v));

#if defined(MDEBUG)
	if((dot(normal, *n.x)) < g_eps)
	{
		//errorGeneral("Triangle()", "wrong normal");
	}
#endif

	uu = dot(u, u);
	vv = dot(v, v);
	uv = dot(u, v);
	d = 1.0f / (uv * uv - uu * vv);
};

#define TRIANGLE_INTERSECTION_TEST
#ifndef TRIANGLE_INTERSECTION_TEST

bool Triangle::isect(Ray &_ray, Isect &_isect) const
{
	float3 y0, y1, y2, b, l;
	float det, t;

	y0 = -_ray.dir;
	y1 = *p.z - *p.x;
	y2 = *p.y - *p.x;

	det = dot(y0, cross(y1, y2));

	if(det <= 0.0f)
	{
		return false;
	}
	b  = (_ray.origin - *p.x) / det;

	l.y = dot(b, cross(y2, y0));

	if(l.y < 0.0f || l.y > 1.0f)
	{
		return false;
	}

	l.z = dot(b, cross(y0, y1));

	if(l.z < 0.0f || l.y + l.z > 1.0f)
	{
		return false;
	}

	l.x = 1.0f - l.y - l.z;

	t = dot(b, cross(y1, y2));

	if(t >= _ray.t || t < 0.0f)
	{
		return false;
	}

	_ray.t = t;

	_isect.m = m_material;
	_isect.n = normalize(l.x * *n.x + l.y * *n.y + l.z * *n.z);
	_isect.p = _ray.origin + t * _ray.dir;

	return true;
}

#else //TRIANGLE_INTERSECTION_TEST

bool Triangle::isect(Ray &_ray, Isect &_isect) const
{

	float nd = dot(normal, _ray.dir);

	if(nd >= 0.0f)
	{
		return false;
	}

	float t = dot(normal, *p.x - _ray.origin) / nd;

	if(t >= _ray.t || t < 0.0f)
	{
		return false;
	}

	float3 q = _ray.origin + t * _ray.dir;
	float3 w = q - *p.x;

	float uw = dot(u, w);
	float vw = dot(v, w);

	float l1 = (uv * vw - vv * uw) * d;

	if(l1 < 0.0f || l1 > 1.0f)
	{
		return false;
	}

	float l2 = (uv * uw - uu * vw) * d;

	if(l2 < 0.0f || l2 + l1 > 1.0f)
	{
		return false;
	}

	float l0 = 1.0f - l1 - l2;
	
	_isect.p = q;
	_isect.m = m_material;

	_isect.n = normalize(l0 * *n.x + l1 * *n.y + l2 * *n.z);
	_ray.t = t;
	
	return true;
}

#endif //TRIANGLE_INTERSECTION_TEST

bool Triangle::isect(Ray &_ray) const
{
	Isect dummy;
	return isect(_ray, dummy);
}

float Triangle::surfSample(const float3 &_origin, Isect &_isect) const
{
	float3 s;
	s.y = 1.0f - sqrtf(1.0f - rand_01());
	s.z = rand_0u(1.0f - s.y);
	s.x = 1.0f - s.y - s.z;
	
	_isect.p = s.x * *p.x + s.y * *p.y + s.z * *p.z;
	_isect.n = normalize(s.x * *n.x + s.y * *n.y + s.z * *n.z);
	_isect.m = m_material;
	return 1.0f / surface();
}

std::shared_ptr<AABB> Triangle::createAABB() const
{
	float3 p0 = m_tr * float4(*p.x, 1.0f);
	float3 p1 = m_tr * float4(*p.y, 1.0f);
	float3 p2 = m_tr * float4(*p.z, 1.0f);
	return std::make_shared<AABB>(min(p0, p1, p2), max(p0, p1, p2));
}

float3 Triangle::getCenter() const
{
	return m_tr * float4((*p.x + *p.y + *p.z) / 3.0f, 1.0f);
}

float Triangle::surface() const
{
	return 0.5f * length(m_tr * cross(u, v));
}