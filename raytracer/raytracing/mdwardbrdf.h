#pragma once
#include "wardbrdf.h"
class MDWardBRDF : public WardBRDF
{
public:
	virtual float3 f(const Isect &isect, const float3 &out) const override;
private:
	virtual float pdfSpecular(const Isect &isect, const float3 &_dir, float tantheta2, float costheta, float vh) const override;

	friend class TestBRDF;
};

