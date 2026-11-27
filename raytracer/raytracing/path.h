#pragma once

#include <vector>

#include "..\geometry\intersection.h"
//#include "..\utility.h"

struct Pathnode
{
	Pathnode()
	{
	};

	Pathnode(const Isect &isect, const float3 &scale, float pdf) 
		: isect(isect)
		, scale(scale)
		, pdf(pdf)
	{
	};

	Isect isect;
	float3 scale;
	float pdf;
};

class Path
{
private:
	std::vector<Pathnode> m_path;
public:
	Path() {};
	Path(const std::shared_ptr<Path> p);

	uint size() const;
	void addNode(const Isect &isect, const float3 &scale, float pdf);

	Pathnode getNode(idx i) const;
};

