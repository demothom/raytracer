#include "aabbaccelerator.h"

AABBAccelerator::AABBAccelerator(std::shared_ptr<Scene> _scene)
	: Accelerator(_scene)
{
}

void AABBAccelerator::build()
{
	std::vector<std::shared_ptr<SceneObject>> objects;
	for(uint i = 1; i < m_scene->numObjects(); i++)
	{
		objects.push_back(m_scene->getObject(i));
	}
	m_root = std::make_shared<BVHNode>();
	build(m_root, objects, idx2(0, objects.size() - 1), 2);
}

void AABBAccelerator::build(std::shared_ptr<BVHNode> _root, 
							std::vector<std::shared_ptr<SceneObject>> &_objects,
							idx2 _b, uint _sortDir)
{
	uint size = _b.y - _b.x + 1;
	uint sortDir = ++_sortDir % 3;
	
	std::shared_ptr<BVHNode> left = std::make_shared<BVHNode>();
	std::shared_ptr<BVHNode> right = std::make_shared<BVHNode>();
	std::shared_ptr<AABB> leftaabb;
	std::shared_ptr<AABB> rightaabb;

	switch(size)
	{
	case 2:
		_root->setChilds(_objects[_b.x], _objects[_b.y]);
		_root->setAABB(AABB::unite(_objects[_b.x]->getAABB(), _objects[_b.y]->getAABB()));
		break;
	case 3:
		build(left, _objects, idx2(_b.x, _b.y - 1), sortDir);

		_root->setChilds(left, _objects[_b.y]);
		_root->setAABB(AABB::unite(left->getAABB(), _objects[_b.y]->getAABB()));
		break;
	default:
		auto f = [=](std::shared_ptr<SceneObject> _left,
					 std::shared_ptr<SceneObject> _right) -> bool
		{
			return _left->getCenter()[sortDir] 
					< _right->getCenter()[sortDir];
		};

		std::sort(_objects.begin() + _b.x, _objects.begin() + _b.y, f);

		build(left, _objects, idx2(_b.x, (_b.x + _b.y) >> 1), sortDir);
		build(right, _objects, idx2(((_b.x + _b.y) >> 1) + 1, _b.y), sortDir);

		_root->setChilds(left, right);
		_root->setAABB(AABB::unite(left->getAABB(), right->getAABB()));
		break;
	}

}

bool AABBAccelerator::intersect(Ray &_ray, Isect &_isect) const
{
	return m_root->intersect(_ray, _isect);
}

bool AABBAccelerator::intersect(Ray &_ray) const
{
	return m_root->intersect(_ray);
}
