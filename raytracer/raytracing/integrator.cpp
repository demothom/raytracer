#include "integrator.h"

Integrator::Integrator()
{
#if INTEGRATOR_BRDF == PHONGBRDF
	m_brdf = std::make_shared<PhongBRDF>();
#elif INTEGRATOR_BRDF == WARDBRDF
	m_brdf = std::make_shared<WardBRDF>();
#elif INTEGRATOR_BRDF == MDWARDBRDF
	m_brdf = std::make_shared<MDWardBRDF>();
#else
	m_brdf = std::make_shared<TestBRDF>();
#endif
}

bool Integrator::init(std::shared_ptr<Accelerator> _accel, float _alpha,
					  Camera _cam, std::shared_ptr<Img> _lightImg)
{
	m_alpha = _alpha;
	m_ialpha = 1.0f / _alpha;
	m_accel = _accel;
	m_lightImg = _lightImg;
	m_cam = _cam;
	return init();
}

bool Integrator::init()
{
	return true;
}

void Integrator::frame()
{
}

float4 Integrator::integrate(const Ray &_ray) const
{
	float4 c = 0.0f;
	c.w = 1.0f;
	Isect isect;
	Ray r = _ray;
	if(m_accel->intersect(r, isect))
	{
		c = Lin(isect, _ray);
	}

	check(c, "Integrator::integrate()");

	return c;
}

float3 Integrator::directLight(const Isect &_isect) const
{
	float3 c = 0.0f;
	Isect lss;
	float pdf;
	float3 ldir;

	const float ifsamples = 1.0f / static_cast<float>(g_integratorLightSamples);

	for(uint i = 0; i < g_integratorLightSamples; i++)
	{
		float3 brdf;
		pdf = m_accel->getLightSample(_isect.p, lss);
		if(evalPath(_isect, lss, brdf))
		{
			c += lss.m->ke * brdf / pdf;
		}
	}
	
	return c * ifsamples;
}

bool Integrator::evalPath(const Isect &_pisect, const Isect &_lisect, float &_gt, float3 &_ldir) const
{
	float3 ldir = _lisect.p - _pisect.p;

	float lnl = -dot(ldir, _lisect.n);
	if(lnl <= 0.0f)
	{
		return false;
	}

	float lnp = dot(ldir, _pisect.n);
	if(lnp <= 0.0f)
	{
		return false;
	}

	float d = length(ldir);
	float id = 1.0f / d;
	float id4 = (id * id) * (id * id);
	ldir *= id;

	Ray sr(_pisect.p, ldir, d);
	if(m_accel->intersect(sr))
	{
		return false;
	}

	_gt = lnl * lnp * id4;
	_ldir = ldir;
	return true;
}

bool Integrator::evalPath(const Isect &_pisect, const Isect &_lisect, float3 &_brdf) const
{
	float3 ldir;
	float gt;

	if(!evalPath(_pisect, _lisect, gt, ldir))
	{
		return false;
	}

	_brdf =	m_brdf->f(_pisect, ldir) * gt;
	return true;
}

bool Integrator::evalPath(const Isect &_pisect, const Isect &_lisect,
						  float3 &_pbrdf, float3 &_lbrdf, float &_gt, float3 &_ldir) const
{
	if(!evalPath(_pisect, _lisect, _gt, _ldir))
	{
		return false;
	}

	_pbrdf = m_brdf->f(_pisect, _ldir);
	_lbrdf = m_brdf->f(_lisect, -_ldir);
	return true;
}
#if 1
std::shared_ptr<Path> Integrator::createLightpath(uint _bounces) const
{
	Isect isect;
	std::shared_ptr<Path> path = std::make_shared<Path>();
	float3 dir = 0.0f;
	bool rr = false;
	int bounces = _bounces;
	Ray r;

	float pdf = 1.0f;

	pdf = m_accel->getLightSample(dir, isect);
	check(pdf, "Integrator::createLightpath()");
	
	isect.v = isect.n;
	isect.t = 1.0f;
	float3 scale = 1.0f;
	path->addNode(isect, scale, pdf);

	pdf *= m_brdf->diffuseSample(isect, dir);

	check(pdf, "Integrator::createLightpath()");
	if(pdf <= 0.0f)
	{
		return path;
	}

	float dn = dot(isect.n, dir);
	if(dn <= 0.0f)
	{
		return path;
	}

	r = Ray(isect.p, dir);

	while(m_accel->intersect(r, isect))
	{
		//float vn = dot(isect.n, isect.v);

		//if(vn <= g_eps)
		//{
		//	break;
		//}

		//scale *= vn;
		scale *= dn;
		path->addNode(isect, scale, pdf);

		rr = --bounces <= 0;

		if(rr && rand_01i() > m_alpha)
		{
			break;
		}

		pdf *=  m_brdf->getSample(isect, dir);

		check(pdf, "Integrator::createLightpath()");
		if(pdf <= g_eps)
		{
			break;
		}

		if(rr)
		{
			pdf *= m_alpha;
		}

		scale *= m_brdf->f(isect, dir);
		check(scale, "Integrator::createLightpath()");

		dn = dot(isect.n, dir);
		if(dn <= 0.0f)
		{
			break;
		}
		r = Ray(isect.p, dir);
	}

	return path;
}
#else
std::shared_ptr<Path> Integrator::createLightpath(uint _bounces) const
{
	Isect isect;
	std::shared_ptr<Path> path = std::make_shared<Path>();
	float3 dir = 0.0f;
	bool rr = false;
	int bounces = _bounces;
	Ray r;

	float pdf = 1.0f;

	pdf = m_accel->getLightSample(dir, isect);
	check(pdf, "Integrator::createLightpath()");

	isect.v = isect.n;
	isect.t = 1.0f;
	float3 scale = 1.0f;
	path->addNode(isect, scale, pdf);

	pdf *= m_brdf->diffuseSample(isect, dir);

	check(pdf, "Integrator::createLightpath()");
	if(pdf <= 0.0f)
	{
		return path;
	}

	r = Ray(isect.p, dir);

	while(m_accel->intersect(r, isect))
	{
		float vn = dot(isect.n, isect.v);

		if(vn <= g_eps)
		{
			break;
		}

		scale *= vn;
		path->addNode(isect, scale, pdf);

		rr = --bounces <= 0;

		if(rr && rand_01i() > m_alpha)
		{
			break;
		}

		pdf *= m_brdf->getSample(isect, dir);

		check(pdf, "Integrator::createLightpath()");
		if(pdf <= g_eps)
		{
			break;
		}

		if(rr)
		{
			pdf *= m_alpha;
		}

		scale *= m_brdf->f(isect, dir);
		check(scale, "Integrator::createLightpath()");

		r = Ray(isect.p, dir);
	}

	return path;
}
#endif

std::shared_ptr<Path> Integrator::createViewpath(const Isect &_isect, const Ray &_ray, uint _bounces) const
{
	std::shared_ptr<Path> path = std::make_shared<Path>();

	Isect isect;
	isect.m = std::make_shared<Material>();
	isect.n = -_ray.dir;
	isect.p = _ray.origin;
	isect.v = isect.n;
	isect.t = 1.0f;
	
	float3 raydir;
	float pdf = 1.0f;
	float3 scale = 1.0f;
	bool rr = false;
	int bounces = _bounces;
	Ray r = _ray;
	
	path->addNode(isect, scale, pdf);
	isect = _isect;
	float dn = 1.0f;

	do
	{
		path->addNode(isect, scale, pdf);

		rr = --bounces <= 0;

		if(rr && rand_01() > m_alpha)
		{
			break;
		}
		
		pdf *= m_brdf->getSample(isect, raydir);
		check(pdf, "Integrator::createViewpath()");
		if(pdf <= g_eps)
		{
			break;
		}
		
		if(rr)
		{
			pdf *= m_alpha;
		}

		float nd = dot(raydir, isect.n);
		if(nd <= g_eps)
		{
			break;
		}
		scale *= dn;

		scale *= m_brdf->f(isect, raydir);
		check(scale, "Integrator::createViewpath()");

		r = Ray(isect.p, raydir);
	} 
	while(!g_quit && m_accel->intersect(r, isect));


	return path;
}

void Integrator::incLightSamples(uint _id)
{
	m_lightImg->incLightSamples(_id);
}