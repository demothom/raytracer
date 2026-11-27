#pragma once
#include "integrator.h"

class LTIntegrator : public Integrator
{
public:
	virtual float4 integrate(const Ray &ray) const override;
protected:
	virtual float4 Lin(const Isect &_isect, const Ray &_ray) const override;
};

