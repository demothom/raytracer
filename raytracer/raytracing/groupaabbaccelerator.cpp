#include "groupaabbaccelerator.h"

GroupAABBAccelerator::GroupAABBAccelerator(std::shared_ptr<Scene> _scene)
	: Accelerator(_scene)
	, m_sortDir(0)
{
}

void GroupAABBAccelerator::build()
{
	std::vector<std::shared_ptr<AABB>> boxes;
	for(uint i = 0; i < m_scene->numGroups(); i++)
	{
		boxes.clear();
		for(uint j = 0; j < m_scene->getGroup(i)->numChilds(); j++)
		{
			AABB aabb;
			boxes.push_back(m_scene->getGroup(i)->getChild(j)->getAABB());
		}
	}
}

void GroupAABBAccelerator::build(BVHNode &_root, std::vector<AABB> &_boxes)
{

}

void GroupAABBAccelerator::permuteSortDir()
{
	m_sortDir = ++m_sortDir % 3;
}


bool GroupAABBAccelerator::intersect(Ray &_ray, Isect &_isect) const
{
	return true;
}

bool GroupAABBAccelerator::intersect(Ray &_ray) const
{
	return true;
}