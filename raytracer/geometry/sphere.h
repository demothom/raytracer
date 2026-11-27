#pragma once

#include "sceneobject.h"

class Sphere : public SceneObject
{
public:
	Sphere() {};
	Sphere(float3 _c, float _r, std::shared_ptr<Material> _m) : c(_c), r(_r), SceneObject(_m) {};
	virtual float3 getCenter() const override;
	virtual float surface() const override;
private:
	virtual bool isect(Ray &_ray, Isect &_isect) const override;
	virtual bool isect(Ray &_ray) const override;
	virtual float surfSample(const float3 &_origin, Isect &_isect) const override;
	virtual std::shared_ptr<AABB> createAABB() const override;
	float3 c;
	float r;
};
