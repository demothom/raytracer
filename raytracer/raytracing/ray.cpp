#include "ray.h"

Ray operator*(const mat4 &_m, const Ray &_ray)
{
	float scale;
	Ray ray = _ray;
	ray.dir = _m * ray.dir;
	scale = length(ray.dir);
	ray.t *= scale;
	ray.dir /= scale;
	ray.origin = _m * float4(ray.origin, 1.0f);
	return ray;
}

Ray& operator*=(Ray &_ray, const mat4 &_m)
{
	float scale;
	_ray.dir = _m * _ray.dir;
	scale = length(_ray.dir);
	_ray.t *= scale;
	_ray.dir /= scale;
	_ray.origin = _m * float4(_ray.origin, 1.0f);
	return _ray;
}