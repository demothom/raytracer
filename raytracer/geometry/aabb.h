#pragma once

#include "abstractsceneobject.h"

#ifdef max
#undef max
#endif

#ifdef min
#undef min
#endif

class AABB : public AbstractSceneObject
{
public:
	AABB() {};
	AABB(const float3 &_min, const float3 &_max);
	virtual bool intersect(Ray &_ray, Isect &_isect) const override;
	virtual bool intersect(Ray &_ray) const override;
	virtual float3 getCenter() const override;
	float3 getExtent() const;

	void unite(std::shared_ptr<AABB> other);
	void unite(const AABB &other);
	void move(const float3 &v);
	static std::shared_ptr<AABB> unite(std::shared_ptr<AABB> left, std::shared_ptr<AABB> right);
	static std::shared_ptr<AABB> unite(const AABB &left, const AABB &right);
	static std::shared_ptr<AABB> move(std::shared_ptr<AABB> left, const float3 &v);
	static std::shared_ptr<AABB> move(const AABB &left, const float3 &v);

private:
	float3 m_min;
	float3 m_max;
};
//
//inline std::shared_ptr<AABB> unite(std::shared_ptr<AABB> left, std::shared_ptr<AABB> right);
//inline std::shared_ptr<AABB> unite(const AABB &left, const AABB &right);
//inline std::shared_ptr<AABB> move(std::shared_ptr<AABB> left, const float3 &v);
//inline std::shared_ptr<AABB> move(const AABB &left, const float3 &v);

