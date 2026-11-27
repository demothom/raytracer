#include "intersection.h"

Isect operator*(const mat4 &_m, const Isect &_isect)
{
	Isect isect;
	isect.m = _isect.m;
	isect.p = _m * float4(_isect.p, 1.0f);
	isect.n = normalize(_m * _isect.n);
	isect.v = normalize(_m * _isect.v);

	float vt = length(isect.v);
	isect.t = _isect.t * vt;
	isect.v /= vt;
	return isect;
}