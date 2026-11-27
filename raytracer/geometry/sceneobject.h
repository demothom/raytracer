#pragma once

#include "abstractsceneobject.h"
#include "aabb.h"
#include "..\utility.h"
#include "..\material.h"

typedef vector<std::shared_ptr<float3>, 3> float3_ptr3;
typedef vector<std::shared_ptr<float2>, 3> float2_ptr3;
typedef vector<std::shared_ptr<float3>, 4> float3_ptr4;
typedef vector<std::shared_ptr<float2>, 4> float2_ptr4;

class SceneObject : public AbstractSceneObject
{
public:
	SceneObject();
	SceneObject(std::shared_ptr<Material> _mat);
	virtual bool intersect(Ray &_ray, Isect &_isect) const override;
	virtual bool intersect(Ray &_ray) const override;
	virtual float getSurfaceSample(const float3 &_origin, Isect &_isect) const;
	std::shared_ptr<AABB> getAABB();
	virtual float3 getCenter() const override = 0;
	std::shared_ptr<Material> material() const;
	virtual void transform(const mat4 &_t);
	mat4 getTransformation() const;
	bool isTransformed() const;
	virtual float surface() const;
protected:
	std::shared_ptr<Material> m_material;
	mat4 m_tr, m_trinv;
private:
	virtual std::shared_ptr<AABB> createAABB() const = 0;
	virtual bool isect(Ray &_ray, Isect &_isect) const;
	virtual bool isect(Ray &_ray) const;
	virtual float surfSample(const float3 &_origin, Isect &_isect) const;

	bool m_isTransformed;
	std::shared_ptr<AABB> m_AABB;
};
