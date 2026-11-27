#pragma once

#include "utility.h"
#include "raytracing\ray.h"

class Camera
{
public:
	Camera() {};
	Camera(int width, int height);
	Camera(int width, int height, const float3 &pos, const float3 &up, const float3 &lookAt, float fov);
	void getONS(float3 &_u, float3 &_v, float3 &_w) const;
	Ray getRay(int i, int j) const;
//	void transform(const mat3 t);
	bool connect(const Ray &ray, int &i, int &j, float &dA, float &d) const;

	int width, height;
	float3 pos, up, lookAt;
	float3 u, v, w;
	float3 du, dv;
	float2 t;
	float3 left;
	float fov, tanfov, aspect, fw, fh;
};

