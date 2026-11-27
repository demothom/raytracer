#include "aabb.h"

AABB::AABB(const float3 &_min, const float3 &_max)
	: m_min(_min)
	, m_max(_max)
{
}

bool AABB::intersect(Ray &_ray, Isect &_isect) const
{
	return intersect(_ray);
}

bool AABB::intersect(Ray &_ray) const
{
	float3 idir = 1.0f / _ray.dir;
	float3 t0 = (m_min - _ray.origin) * idir;
	float3 t1 = (m_max - _ray.origin) * idir;
	float3 t2 = min(t0, t1);
	float3 t3 = max(t0, t1);
	float tmin = max(max(t2.x, t2.y), t2.z);
	float tmax = min(min(t3.x, t3.y), t3.z);
	//float tmin = max(min(t0, t1));
	//float tmax = min(max(t0, t1));

	return (tmin <= tmax && _ray.t > tmin && tmax > 0.0f);
}

inline float3 AABB::getCenter() const
{
	return 0.5f * (m_min + m_max);
}

float3 AABB::getExtent() const
{
	return m_max - m_min;
}

void AABB::unite(std::shared_ptr<AABB> _other)
{
	m_min = min(m_min, _other->m_min);
	m_max = max(m_max, _other->m_max);
}

void AABB::unite(const AABB &_other)
{
	m_min = min(m_min, _other.m_min);
	m_max = max(m_max, _other.m_max);
}

void AABB::move(const float3 &_v)
{
	m_min += _v;
	m_max += _v;
}

std::shared_ptr<AABB> AABB::unite(std::shared_ptr<AABB> _left, std::shared_ptr<AABB> _right)
{
	return std::make_shared<AABB>(min(_left->m_min, _right->m_min), max(_left->m_max, _right->m_max));
}

std::shared_ptr<AABB> AABB::unite(const AABB &_left, const AABB &_right)
{
	return std::make_shared<AABB>(min(_left.m_min, _right.m_min), max(_left.m_max, _right.m_max));
}

std::shared_ptr<AABB> AABB::move(std::shared_ptr<AABB> _left, const float3 &_v)
{
	return std::make_shared<AABB>(_left->m_min + _v, _left->m_max + _v);
}

std::shared_ptr<AABB> AABB::move(const AABB &_left, const float3 &_v)
{
	return std::make_shared<AABB>(_left.m_min + _v, _left.m_max + _v);
}
