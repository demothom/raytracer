#include "bvhnode.h"

bool BVHNode::intersect(Ray &_ray, Isect &_isect) const
{
	if(!m_aabb->intersect(_ray))
	{
		return false;
	}
	bool result = m_left->intersect(_ray, _isect);
	return m_right->intersect(_ray, _isect) || result;
}

bool BVHNode::intersect(Ray &_ray) const
{
	if(!m_aabb->intersect(_ray))
	{
		return false;
	}
	bool result = m_left->intersect(_ray);
	return m_right->intersect(_ray) || result;
}


void BVHNode::setChilds(std::shared_ptr<AbstractSceneObject> _left, std::shared_ptr<AbstractSceneObject> _right)
{
	m_left = _left;
	m_right = _right;
}

void BVHNode::setAABB(const std::shared_ptr<AABB> _aabb)
{
	m_aabb = _aabb;
}

float3 BVHNode::getCenter() const
{
	return m_aabb->getCenter();
}

std::shared_ptr<AABB> BVHNode::getAABB() const
{
	return m_aabb;
}