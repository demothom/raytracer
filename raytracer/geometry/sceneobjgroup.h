#pragma once

#include <string>
#include <vector>

#include "sceneobject.h"

class SceneObjGroup : public SceneObject
{
public:
	SceneObjGroup();
	SceneObjGroup(const std::string &_name);
	virtual bool intersect(Ray &_ray, Isect &_isect) const override;
	virtual bool intersect(Ray &_ray) const override;
	virtual float getSurfaceSample(const float3 &_origin, Isect &_isect) const override;
	virtual float3 getCenter() const override;
	virtual void transform(const mat4 &_t);
	idx addChild(std::shared_ptr<SceneObject> _obj);
	uint numChilds() const;
	std::shared_ptr<SceneObject> getChild(idx _idx) const;
	std::string getName() const;
	void normalize();
	void moveAboveOrigin();
private:
	virtual std::shared_ptr<AABB> createAABB() const override;
	std::vector<std::shared_ptr<SceneObject>> m_children;
	std::string m_name;
};

