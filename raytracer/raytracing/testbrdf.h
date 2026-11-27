#pragma once
#include "phongbrdf.h"
#include "mdwardbrdf.h"


class TestBRDF :
	public BRDF
{
public:
	TestBRDF();
	virtual float3 f(const Isect &_isect, const float3 &_out) const override;
private:
	virtual float pdfSpecular(const Isect &isect, const float3 &dir) const override;
	virtual float specularSample(const Isect &isect, float3 &dir) const override;

	std::shared_ptr<PhongBRDF> m_phong;
	std::shared_ptr<WardBRDF> m_ward;
	std::shared_ptr<WardBRDF> m_mdward;
};

