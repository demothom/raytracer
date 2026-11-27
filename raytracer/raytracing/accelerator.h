#pragma once


#include "..\scene.h"
#include "..\geometry\sceneobject.h"
#include "ray.h"
#include "..\geometry\intersection.h"

class Accelerator
{
public:
	Accelerator(std::shared_ptr<Scene> _scene);

	virtual void build();
	virtual bool intersect(Ray &_ray, Isect &_isect) const;
	virtual bool intersect(Ray &_ray) const;
	float getLightSample(const float3 &_origin, Isect &_isect) const;
	uint getLightCount() const;

protected:
	std::shared_ptr<Scene> m_scene;
};

