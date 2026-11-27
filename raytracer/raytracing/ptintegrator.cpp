#include "ptintegrator.h"


#if 1

#if 1
float4 PTIntegrator::Lin(const Isect &_isect, const Ray &_ray) const
{
	float3 c = 0.0f;
	Isect isect = _isect;

	c += isect.m->ke;


	std::shared_ptr<Path> path = createViewpath(isect, _ray, g_viewpathBounces);

	for(uint i = 1; i < path->size(); i++)
	{
		if(i >= 4) break;
		Pathnode pn = path->getNode(i);
		c += pn.scale / pn.pdf * directLight(pn.isect);
		check(c, "Integrator::Lin()");
	}

	return float4(c, 1.0f);
}
#elif 0
float4 PTIntegrator::Lin(const Isect &_isect, const Ray &_ray) const
{
	float3 c = 0.0f;
	Isect isect = _isect;
	Ray r;
	float pdf, rn;
	bool rr = false;
	int bounces = g_viewpathBounces;
	float3 scale = 1.0f;


	do
	{
		c += scale * directLight(isect);

		float3 raydir;
		pdf = m_brdf->getSample(isect, raydir);
		rn = dot(isect.n, raydir);
		rr = --bounces <= 0;

		if(rn <= 0.0f || pdf <= 0.0f || (rr && rand_01i() > m_alpha))
		{
			break;
		}

		if(rr)
		{
			pdf *= m_alpha;
		}

		scale *= m_brdf->f(isect, raydir) * rn / pdf;
		r = Ray(isect.p, raydir);
	} while(!g_quit && m_accel->intersect(r, isect));

	return float4(c, 1.0f);
}
#else
float4 PTIntegrator::Lin(const Isect &_isect, const Ray &_ray) const
{
	float3 c = 0.0f;
	Isect isect = _isect;
	Ray r;
	float3 scale = float3(1.0f);
	float pdf, rn;
	bool rr = false;
	int bounces = 1u, g_viewpathBounces;

	auto f0 = [&]() -> bool
	{
		rr = --bounces <= 0;
		return rn <= 0.0f || pdf <= 0.0f;
	};

	auto f1 = [&]() -> bool
	{
		pdf *= m_ialpha;
		return rn <= 0.0f || pdf <= 0.0f || rand_01i() > m_alpha;
	};

#if 0 // dont try this at home
	auto g0 = [&rr]() -> bool
	{
		return !rr;
	};

	auto g1 = []() -> bool
	{
		return true;
	};

	auto loop = [&](const std::function<bool()> &_f, const std::function<bool()> &_g) -> bool
	{
		do
		{
			c += scale * (/*isect.m->ke + */directLight(isect));

			float3 raydir;
			pdf = m_brdf->getSample(isect, raydir);
			rn = dot(isect.n, raydir);

			if(g_quit || _f())
			{
				return false;
			}

			scale *= m_brdf->f(isect, raydir) * rn / pdf;
			r = Ray(isect.p, raydir);

			if(g_quit || !m_accel->intersect(r, isect))
			{
				return false;
			}
		} 
		while(_g());

		return true;
	};

	if(!loop(std::cref(f0), std::cref(g0)))
	{
		return float4(c, 1.0f);
	}
	loop(std::cref(f1), std::cref(g1));

#else
	do
	{
		c += scale * (isect.m->ke + directLight(isect));

		float3 raydir;
		pdf = m_brdf->getSample(isect, raydir);
		rn = dot(isect.n, raydir);

		if((rr ? f1() : f0()))
		{
			break;
		}

		scale *= m_brdf->f(isect, raydir) * rn / pdf;
		r = Ray(isect.p, raydir);
	} while(!g_quit && m_accel->intersect(r, isect));
#endif
	return float4(c, 1.0f);
}
#endif

#else

float3 g_scale;

float4 PTIntegrator::integrate(const Ray &_ray) const
{
	Isect isect;
	Ray r = _ray;
	g_scale = 1.0f;

	if(!m_accel->intersect(r, isect))
	{
		return float4(0.0f, 0.0f, 0.0f, 1.0f);
	}
	float3 color = (isect.m->ke + directLight(isect));

	float3 raydir;
	float pdf = m_brdf->getSample(isect, raydir);
	float rn = dot(isect.n, raydir);

	if(rn > 0.0f && pdf > 0.0f)
	{
		g_scale *= m_brdf->f(isect, raydir) * rn / pdf;
		r = Ray(isect.p, raydir);
		color += Lin(isect, r).xyz;
	}

	return float4(color, 1.0f);
}

float4 PTIntegrator::Lin(const Isect &_isect, const Ray &_ray) const
{
	float3 color = 0.0f;
	Isect isect;
	Ray r = _ray;
	float rr = 0.0f;

	int bounces = g_viewpathBounces;

	while(!g_quit && m_accel->intersect(r, isect))
	{
		color += g_scale * directLight(isect);

		float3 raydir;
		float pdf = m_brdf->getSample(isect, raydir);
		float rn = dot(isect.n, raydir);
		rr = rand_01i();
		bounces--;

		if(rn <= 0.0f || pdf <= 0.0f || (bounces < 0 && rr > m_alpha))
		{
			break;
		}
		
		if(bounces < 0)
		{
			pdf *= m_alpha;
		}

		g_scale *= m_brdf->f(isect, raydir) * rn / pdf;
		r = Ray(isect.p, raydir);
	}

	return float4(color, 1.0f);
}
#endif