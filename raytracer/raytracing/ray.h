#pragma once

#include <limits>

#include "..\geometry\hlsl.h"

#ifdef max
#undef max
#endif

#ifdef min
#undef min
#endif

struct Ray
{
	Ray() : t(std::numeric_limits<float>::max()) {};
	explicit Ray(float3 _org, float3 _dir, float _t = std::numeric_limits<float>::max())
		: origin(_org)
		, dir(_dir)
		, t(_t)
	{};
	float3 origin, dir;
	float t;
};

Ray operator*(const mat4 &_m, const Ray &_ray);
Ray& operator*=(Ray &_ray, const mat4 &_m);