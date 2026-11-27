#pragma once

#include <string>
#include <vector>
#include <memory>

#include "geometry/primitives.h"


class Scene
{
public:
	Scene();

	bool init();

	idx addObject(std::shared_ptr<SceneObject> _obj);
	std::shared_ptr<SceneObject> getObject(idx _idx) const;
	std::shared_ptr<SceneObjGroup> getLights() const;
	idx addVertex(const float3 &_v);
	idx addNormal(const float3 &_n);
	idx addTexCoord(const float2 &_t);
	idx addMaterial(std::shared_ptr<Material> _m);
	idx addGroup(std::shared_ptr<SceneObjGroup> _group, bool _active = true);
	idx makeTriangle(const uint3 &_p, const uint3 &_n, const uint3 &_t, const uint _m);
	idx makeQuad(const uint4 &_p, const uint4 &_n, const uint4 &_t, const uint _m);
	const float3& getVertex(idx _idx) const;
	const float3& getNormal(idx _idx) const;
	const float2& getTexCoord(idx _idx) const;
	std::shared_ptr<Material> getMaterial(idx _idx) const;
	std::shared_ptr<SceneObjGroup> getGroup(idx _idx) const;
	std::shared_ptr<SceneObjGroup> getRoot() const;
	std::shared_ptr<SceneObjGroup> getActiveGroup() const;
	void setActiveGroup(idx _idx);

	idx findMaterial(const std::string &_name) const;
	idx findGroup(const std::string &_name) const;


	size_t numObjects() const;
	size_t numLights() const;
	size_t numVertices() const;
	size_t numNormals() const;
	size_t numTexCoords() const;
	size_t numMaterials() const;
	size_t numGroups() const;

private:
	template <typename T>
	idx find(const std::vector<std::shared_ptr<T>> &_v, const std::string &_name) const;
	template <typename T, int N>
	std::shared_ptr<T> makePolygon(const vector<uint, N> &_p, const vector<uint, N> &_n, const vector<uint, N> &_t, const uint _m);

	std::vector<float3> m_vertices, m_normals;
	std::vector<float2> m_texCoords;
	std::vector<std::shared_ptr<SceneObject>> m_objects;
	std::vector<std::shared_ptr<SceneObjGroup>> m_groups;
	std::vector<std::shared_ptr<Material>> m_materials;
	std::shared_ptr<SceneObjGroup> m_activeGrp;
	std::shared_ptr<SceneObjGroup> m_rootGrp;
	std::shared_ptr<SceneObjGroup> m_lightGrp;
};