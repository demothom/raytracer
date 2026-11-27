#pragma once

#include "sceneobject.h"

class Point : public SceneObject
{
public:
	Point() {};
	Point(float3 _p, std::shared_ptr<Material> _m) : p(_p), SceneObject(_m) {};
	virtual float3 getCenter() const override;
private:
	virtual bool isect(Ray &_ray, Isect &_isect) const override;
	virtual bool isect(Ray &_ray) const override;
	virtual float surfSample(const float3 &_origin, Isect &_isect) const override;
	virtual std::shared_ptr<AABB> createAABB() const override;
	float3 p;
};