#pragma once

#include "..\geometry\intersection.h"
#include "..\utility.h"

#define BRDF_BALANCE

class BRDF
{
public:
	virtual float3 f(const Isect &isect, const float3 &out) const = 0;
	float getSample(const Isect &isect, float3 &dir) const;
	virtual float diffuseSample(const Isect &isect, float3 &dir) const;
	virtual float pdfSum(const Isect &isect, const float3 &dir) const;
	virtual float pdfDiffuse(const Isect &isect, const float3 &dir) const;
protected:
	mat3 tsm(const float3 &n) const;
private:
	virtual float pdfSpecular(const Isect &isect, const float3 &dir) const = 0;
	virtual float specularSample(const Isect &isect, float3 &dir) const = 0;
	virtual float transmissionSample(const Isect &isect, float3 &dir) const;

};

