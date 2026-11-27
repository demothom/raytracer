#pragma once

#include "integrator.h"
#include "accelerator.h"


class PTIntegrator : public Integrator
{
public:
	//virtual float4 integrate(const Ray &ray) const override;
private:
	float4 Lin(const Isect &isect, const Ray &ray) const override;
};
