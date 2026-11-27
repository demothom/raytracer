#include "path.h"

Path::Path(const std::shared_ptr<Path> _p)
{
	for(const Pathnode pn : _p->m_path)
	{
		m_path.push_back(pn);
	}
}


uint Path::size() const
{
	return m_path.size();
}

void Path::addNode(const Isect &_isect, const float3 &_scale, float _pdf)
{
	m_path.push_back(Pathnode(_isect, _scale, _pdf));
}

Pathnode Path::getNode(idx _i) const
{
	return m_path[_i];
}