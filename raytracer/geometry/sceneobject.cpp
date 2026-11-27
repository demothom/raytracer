#include "sceneobject.h"

SceneObject::SceneObject() 
	: m_tr(ident<4>())
	, m_trinv(ident<4>())
	, m_isTransformed(false)
{
}

SceneObject::SceneObject(std::shared_ptr<Material> _mat)
	: m_material(_mat) 
	, m_tr(ident<4>())
	, m_trinv(ident<4>())
	, m_isTransformed(false)
{
}

bool SceneObject::intersect(Ray &_ray, Isect &_isect) const
{
	bool result = false;
	Ray r = m_trinv * _ray;
	result = isect(r, _isect);
	if(result)
	{
		_isect = m_tr * _isect;
		_isect.p += g_eps * _isect.n;
		_isect.v = -_ray.dir;
		_ray.t = r.t * abs(m_tr[0][0] + m_tr[1][0] + m_tr[2][0]);
		_isect.t = _ray.t;
	}
	return result;
}

bool SceneObject::intersect(Ray &_ray) const
{
	bool result = false;
	Ray r = m_trinv * _ray;
	result = isect(r);
	if(result)
	{
		_ray.t = r.t * abs(m_tr[0][0] + m_tr[1][0] + m_tr[2][0]);
	}
	return result;
}

bool SceneObject::isect(Ray &_ray, Isect &_isect) const
{
	return false;
}

bool SceneObject::isect(Ray &_ray) const
{
	return false;
}

float SceneObject::getSurfaceSample(const float3 &_origin, Isect &_isect) const
{
	float3 origin = _origin;
	if(m_isTransformed)
	{
		origin = m_trinv * origin;
	}
	float pdf = surfSample(origin, _isect);
	_isect.p += g_eps * _isect.n;
	_isect.v = (_isect.p - origin);
	float vt = length(_isect.v);
	_isect.t = vt;
	_isect.v /= vt;
	if(m_isTransformed)
	{
		_isect = m_tr * _isect;
	}
	return pdf;
}

float SceneObject::surfSample(const float3 &_origin, Isect &_isect) const
{
	_isect.m = std::make_shared<Material>();
	_isect.n = float3(0.0f, 1.0f, 0.0f);
	_isect.p = 0.0f;
	return 0.0f;
}

void SceneObject::transform(const mat4 &_t)
{
	if(_t == ident<4>())
	{
		return;
	}
	m_tr = m_tr * _t;
	m_isTransformed = m_tr != ident<4>();
	m_trinv = m_isTransformed ? invert(m_tr) : ident<4>();
	m_AABB.reset();
}

std::shared_ptr<Material> SceneObject::material() const
{
	return m_material;
}
	
mat4 SceneObject::getTransformation() const
{
	return m_tr;
}

bool SceneObject::isTransformed() const
{
	return m_isTransformed;
}

std::shared_ptr<AABB> SceneObject::getAABB()
{
	if(!m_AABB)
	{
		m_AABB = createAABB();
	}
	return m_AABB;
}

float SceneObject::surface() const
{
	return 0.0f;
}