#include "scene.h"

Scene::Scene()
{
}

bool Scene::init()
{
	m_rootGrp = std::make_shared<SceneObjGroup>();
	m_activeGrp = m_rootGrp;
	m_lightGrp = std::make_shared<SceneObjGroup>();
	m_objects.push_back(std::shared_ptr<SceneObject>());
	m_materials.push_back(std::make_shared<Material>());
	m_texCoords.push_back(0.0f);
	m_vertices.push_back(0.0f);
	m_normals.push_back(1.0f);

	return true;
}

idx Scene::addObject(std::shared_ptr<SceneObject> _obj)
{
	if(any(_obj->material()->ke))
	{
		m_lightGrp->addChild(_obj);
	}
	m_activeGrp->addChild(_obj);
	m_objects.push_back(_obj);
	return m_objects.size() - 1;
}

std::shared_ptr<SceneObject> Scene::getObject(idx _idx) const
{
	return m_objects[_idx];
}

std::shared_ptr<SceneObjGroup> Scene::getLights() const
{
	return m_lightGrp;
}

idx Scene::addVertex(const float3 &_v)
{
	m_vertices.push_back(_v);
	return m_vertices.size() - 1;
}

const float3& Scene::getVertex(idx _idx) const
{
	return m_vertices[_idx];
}

idx Scene::addNormal(const float3 &_n)
{
	m_normals.push_back(_n);
	return m_normals.size() - 1;
}

const float3& Scene::getNormal(idx _idx) const
{
	return m_normals[_idx];
}

idx Scene::addTexCoord(const float2 &_t)
{
	m_texCoords.push_back(_t);
	return m_texCoords.size() - 1;
}

const float2& Scene::getTexCoord(idx _idx) const
{
	return m_texCoords[_idx];
}

idx Scene::addMaterial(std::shared_ptr<Material> _m)
{
	_m->prepare();
	m_materials.push_back(_m);
	return m_materials.size() - 1;
}

std::shared_ptr<Material> Scene::getMaterial(idx _idx) const
{
	return m_materials[_idx];
}

idx Scene::addGroup(std::shared_ptr<SceneObjGroup> _group, bool _active)
{
	m_groups.push_back(_group);
	m_rootGrp->addChild(_group);
	if(_active)
	{
		m_activeGrp = m_groups[m_groups.size() - 1];
	}
	return m_groups.size() - 1;
}

std::shared_ptr<SceneObjGroup> Scene::getGroup(idx _idx) const
{
	return m_groups[_idx];
}

std::shared_ptr<SceneObjGroup> Scene::getRoot() const
{
	return m_rootGrp;
}

std::shared_ptr<SceneObjGroup> Scene::getActiveGroup() const
{
	return m_activeGrp;
}

void Scene::setActiveGroup(idx _idx)
{
	m_activeGrp = m_groups[_idx];
}


idx Scene::makeTriangle(const uint3 &_p, const uint3 &_n, const uint3 &_t, const uint _m)
{
	return addObject(makePolygon<Triangle, 3>(_p, _n, _t, _m));
}

idx Scene::makeQuad(const uint4 &_p, const uint4 &_n, const uint4 &_t, const uint _m)
{
	return addObject(makePolygon<Quad, 4>(_p, _n, _t, _m));
}

template <typename T, int N>
std::shared_ptr<T> Scene::makePolygon(const vector<uint, N> &_p, const vector<uint, N> &_n, const vector<uint, N> &_t, const uint _m)
{
	vector<std::shared_ptr<float3>, N> p;
	vector<std::shared_ptr<float3>, N> n;
	vector<std::shared_ptr<float2>, N> t;

	for(int i = 0; i < N; i++)
	{
		p[i] = std::make_shared<float3>(m_vertices[_p[i]]);
		n[i] = std::make_shared<float3>(m_normals[_n[i]]);
		t[i] = std::make_shared<float2>(m_texCoords[_t[i]]);
	}

	return std::make_shared<T>(p, n, t, getMaterial(_m));
}

idx Scene::findMaterial(const std::string &_name) const
{
	return find<Material>(m_materials, _name);
}

idx Scene::findGroup(const std::string &_name) const
{
	return find<SceneObjGroup>(m_groups, _name);
}

template <typename T>
idx Scene::find(const std::vector<std::shared_ptr<T>> &_v, const std::string &_name) const
{
	idx i = _v.size();
	while(i > 0 && _v[--i]->getName() != _name);
	return i;
}


size_t Scene::numObjects() const
{
	return m_objects.size();
}

size_t Scene::numLights() const
{
	return m_lightGrp->numChilds();
}

size_t Scene::numVertices() const
{
	return m_vertices.size();
}

size_t Scene::numNormals() const
{
	return m_normals.size();
}

size_t Scene::numTexCoords() const
{
	return m_texCoords.size();
}

size_t Scene::numMaterials() const
{
	return m_materials.size();
}

size_t Scene::numGroups() const
{
	return m_groups.size();
}