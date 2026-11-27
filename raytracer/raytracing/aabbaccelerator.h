#pragma once

#include <algorithm>

#include "accelerator.h"
#include "bvhnode.h"

class AABBAccelerator :	public Accelerator
{
public:
	AABBAccelerator(std::shared_ptr<Scene> _scene);

	virtual void build() override;
	virtual bool intersect(Ray &_ray, Isect &_isect) const override;
	virtual bool intersect(Ray &_ray) const override;

private:
	void build(std::shared_ptr<BVHNode> _root, std::vector<std::shared_ptr<SceneObject>> &_objects, idx2 _b, uint _sortDir);
	std::shared_ptr<BVHNode> m_root;
};

