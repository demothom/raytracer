#pragma once

#include <memory>

#include "hlsl.h"
#include "../material.h"

struct Isect
{
	float3 p;
	float3 n;
	float3 v;
	float t;
	std::shared_ptr<Material> m;
};

Isect operator*(const mat4 &_m, const Isect &_isect);