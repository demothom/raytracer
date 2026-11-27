#pragma once

#include <memory>

#include "..\raytracing\ray.h"
#include "intersection.h"

class AbstractSceneObject
{
public:
	virtual bool intersect(Ray &_ray, Isect &_isect) const = 0;
	virtual bool intersect(Ray &_ray) const = 0;
	virtual float3 getCenter() const = 0;
private:
};
