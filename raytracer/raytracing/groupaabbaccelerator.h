#pragma once

#include "accelerator.h"
#include "bvhnode.h"

class GroupAABBAccelerator : public Accelerator
{
public:
	GroupAABBAccelerator(std::shared_ptr<Scene> _scene);

	virtual void build() override;
	virtual bool intersect(Ray &_ray, Isect &_isect) const override;
	virtual bool intersect(Ray &_ray) const override;
private:
	void build(BVHNode &_parent, std::vector<AABB> &_boxes);
	void permuteSortDir();
	BVHNode m_root;
	uint m_sortDir;
};

