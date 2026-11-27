#pragma once

#include "integrator.h"


class BDPTIntegrator : public Integrator
{
private:
	float4 Lin(const Isect &isect, const Ray &ray) const override;

	struct PathCont
	{
		PathCont() : l(0.0f), pdf(0.0f), count(1u)
		{
		};

		float3 l;
		float pdf;
		uint count;

		inline void set(float3 _l, float _pdf)
		{
			check(_pdf, "BDPTIntegrator::Pathcont()");
			l += _l;
			pdf += _pdf;
			count++;
		}

		inline float3 eval()
		{
			return pdf <= 0.0f ? 0.0f : l / (pdf * (count));
		}
	};

};

