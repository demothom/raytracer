#pragma once

#include "bvhnode.h"

class BVHObjGroupNode :	public BVHNode
{
public:	
	virtual bool intersect(Ray &ray, Isect &isect) const;
	virtual bool intersect(Ray &ray) const;
private:
};

