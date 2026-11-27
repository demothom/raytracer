#include "sceneobjgroup.h"

SceneObjGroup::SceneObjGroup()
	: m_name(std::string())
{
}

SceneObjGroup::SceneObjGroup(const std::string &_name)
	: m_name(_name)
{
}

bool SceneObjGroup::intersect(Ray &_ray, Isect &_isect) const
{
	bool result = false;
	for(uint i = 0; i < m_children.size(); i++)
	{
		result = m_children[i]->intersect(_ray, _isect) || result;
	}
	return result;
}


bool SceneObjGroup::intersect(Ray &_ray) const
{
	bool result = false;
	for(uint i = 0; i < m_children.size(); i++)
	{
		result = m_children[i]->intersect(_ray) || result;
	}
	return result;
}

float SceneObjGroup::getSurfaceSample(const float3 &_origin, Isect &_isect) const
{
	uint n = m_children.size();
	return m_children[rand() % n]->getSurfaceSample(_origin, _isect) / static_cast<float>(n);
}

idx SceneObjGroup::addChild(std::shared_ptr<SceneObject> _obj)
{
	m_children.push_back(_obj);
	return m_children.size() - 1;
}

uint SceneObjGroup::numChilds() const
{
	return m_children.size();
}

std::shared_ptr<SceneObject> SceneObjGroup::getChild(idx _idx) const
{
	return m_children[_idx];
}

std::string SceneObjGroup::getName() const
{
	return m_name;
}

std::shared_ptr<AABB> SceneObjGroup::createAABB() const
{
	std::shared_ptr<AABB> aabb = m_children[0]->getAABB();
	
	for(uint i = 1; i < m_children.size(); i++)
	{
		aabb->unite(m_children[i]->getAABB());
	}
	return aabb;
}

void SceneObjGroup::transform(const mat4 &_t)
{
	for(uint i = 0; i < m_children.size(); i++)
	{
		m_children[i]->transform(_t);
	}
}

float3 SceneObjGroup::getCenter() const
{
	float3 v = 0.0f;
	for(uint i = 0; i < m_children.size(); i++)
	{
		v += m_children[i]->getCenter();
	}
	return v / static_cast<float>(m_children.size());
}

void SceneObjGroup::normalize()
{
	std::shared_ptr<AABB> aabb = getAABB();
	float s = 2.0f / max(aabb->getExtent());
	float3 c = aabb->getCenter();
	mat4 tr = scale(s);
	c *= -s;
	tr[0][3] = c.x;
	tr[1][3] = c.y + 0.5f * s * aabb->getExtent().y;
	tr[2][3] = c.z;
	transform(tr);
}

void SceneObjGroup::moveAboveOrigin()
{
	std::shared_ptr<AABB> aabb = getAABB();
	mat4 tr;
	tr.identity();
	tr[1][3] = 0.5f * aabb->getExtent().y - aabb->getCenter().y;
	transform(tr);
}