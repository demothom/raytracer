#pragma once

#include "brdf.h"

class PhongBRDF : public BRDF
{
public:
	virtual float3 f(const Isect &_isect, const float3 &_out) const override;
private:
	virtual float specularSample(const Isect &_isect, float3 &_dir) const override;
	virtual float pdfSpecular(const Isect &isect, const float3 &dir) const override;

	friend class TestBRDF;
};

