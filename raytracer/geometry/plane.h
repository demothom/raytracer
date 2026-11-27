#pragma once

#include "sceneobject.h"

class Plane : public SceneObject
{
public:
	Plane() {};
	Plane(float3 _n, float _d, std::shared_ptr<Material> _m) : n(_n), d(_d), SceneObject(_m) {};
	virtual float3 getCenter() const override;
private:
	virtual bool isect(Ray &_ray, Isect &_isect) const override;
	virtual bool isect(Ray &_ray) const override;
	float3 n;
	float d;
};