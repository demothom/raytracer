#include "accelerator.h"

Accelerator::Accelerator(std::shared_ptr<Scene> _scene)
	: m_scene(_scene)
{
}

void Accelerator::build()
{
}

float Accelerator::getLightSample(const float3 &_origin, Isect &_isect) const
{
	return m_scene->getLights()->getSurfaceSample(_origin, _isect);
}

uint Accelerator::getLightCount() const
{
	return m_scene->getLights()->numChilds();
}

bool Accelerator::intersect(Ray &_ray, Isect &_isect) const
{
	bool result = false;
	for(uint i = 1; i < m_scene->numObjects(); i++)
	{
		result = m_scene->getObject(i)->intersect(_ray, _isect) || result;
	}

	return result;
}

bool Accelerator::intersect(Ray &_ray) const
{
	bool result = false;
	for(uint i = 1; i < m_scene->numObjects(); i++)
	{
		result = m_scene->getObject(i)->intersect(_ray) || result;
	}

	return result;
}

