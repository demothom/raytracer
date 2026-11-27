#pragma once

#include "sceneobject.h"

class Quad : public SceneObject
{
public:	
	Quad();
	Quad(float3_ptr4 _p, float3_ptr4 _n, float2_ptr4 _t, std::shared_ptr<Material> _m);
	virtual float3 getCenter() const override;
private:
	virtual bool isect(Ray &_ray, Isect &_isect) const override;
	virtual bool isect(Ray &_ray) const override;
	virtual std::shared_ptr<AABB> createAABB() const override;
	float3_ptr4 p, n;
	float2_ptr4 t;
};