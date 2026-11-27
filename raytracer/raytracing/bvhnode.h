#pragma once

#include "..\geometry\abstractsceneobject.h"
#include "..\geometry\aabb.h"

class BVHNode : public AbstractSceneObject
{
public:
	virtual bool intersect(Ray &ray, Isect &isect) const;
	virtual bool intersect(Ray &ray) const;
	void setChilds(std::shared_ptr<AbstractSceneObject> left, std::shared_ptr<AbstractSceneObject> right);
	void setAABB(const std::shared_ptr<AABB> aabb);
	std::shared_ptr<AABB> getAABB() const;
	virtual float3 getCenter() const override;
protected:
	std::shared_ptr<AABB> m_aabb;
	std::shared_ptr<AbstractSceneObject> m_left, m_right;
};

