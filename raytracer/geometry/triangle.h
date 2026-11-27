#pragma once

#include "sceneobject.h"

class Triangle : public SceneObject
{
public:
	Triangle() {};
	Triangle(float3_ptr3 _p, float3_ptr3 _n, float2_ptr3 _t, std::shared_ptr<Material> _m);
	virtual float3 getCenter() const override;
	virtual float surface() const override;
private:
	virtual bool isect(Ray &_ray, Isect &_isect) const override;
	virtual bool isect(Ray &_ray) const override;
	virtual float surfSample(const float3 &_origin, Isect &_isect) const override;
	virtual std::shared_ptr<AABB> createAABB() const override;
	float3_ptr3 p, n;
	float2_ptr3 t;
	float3 normal, u, v;
	float uu, vv, uv, d;
};