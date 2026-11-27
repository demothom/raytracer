#include "bdptintegrator.h"

#if 1

float4 BDPTIntegrator::Lin(const Isect &_isect, const Ray &_ray) const
{
	float3 c = 0.0f;
	//Isect isect = _isect;
	std::shared_ptr<Path> lightpath = createLightpath();
	std::shared_ptr<Path> viewpath = createViewpath(_isect, _ray);
	std::vector<PathCont> pc;
	for(uint k = 0; k < viewpath->size() + lightpath->size(); k++)
	{
		pc.emplace_back();
	}

	c += _isect.m->ke;
	//pc[1].set(_isect.m->ke, 1.0f);
	float3 l = lightpath->getNode(0).isect.m->ke;
	//pc[2].set(directLight(_isect), 1.0f);

	for(uint i = 1; i < viewpath->size(); i++)
	{

		//if(i >= 3) break;
		Pathnode vpn = viewpath->getNode(i);
		Pathnode lpn = lightpath->getNode(0);

		float3 vbrdf;
		if(evalPath(vpn.isect, lpn.isect, vbrdf))
		{
			pc[i + 1].set(l * vpn.scale * vbrdf /*/ static_cast<float>(i)*/, vpn.pdf * lpn.pdf);

			//	
			//float3 ldir = normalize(lpn.isect.p - vpn.isect.p);
			//Pathnode pn[2];
			//float pdf = /*lpn.pdf **/ m_brdf->pdfDiffuse(lpn.isect, ldir);
			//pn[0] = vpn;

			//for(uint k = i; k > 0; k--)
			//{
			//	pn[1] = viewpath->getNode(k - 1);
			//	pc[i + 1].set(0.0f, pn[1].pdf * pdf);
			//	pn[0] = pn[1];
			//	pdf *= m_brdf->pdfSum(pn[0].isect, pn[0].isect.v) * m_alpha;
			//}
		}

		

		for(uint j = 1; j < lightpath->size(); j++)
		{
			//if(j >= 4) break;
			lpn = lightpath->getNode(j);
			float3 lbrdf, ldir;
			float gt;
			if(!evalPath(vpn.isect, lpn.isect, vbrdf, lbrdf, gt, ldir))
			{
				continue;
			}

			float3 brdf = vpn.scale * lpn.scale * vbrdf * lbrdf;

			pc[i + j + 1].set(l * brdf * gt/* / static_cast<float>(i + j + 1)*/, vpn.pdf * lpn.pdf);

	//		continue;

			Pathnode pn[2];
			float pdf = vpn.pdf * m_brdf->pdfSum(vpn.isect, ldir) * m_alpha;
			pn[0] = lpn;

			for(uint k = j; k > 0; k--)
			{
				pn[1] = lightpath->getNode(k - 1);
				pc[i + j + 1].set(0.0f, pn[1].pdf * pdf);
				pn[0] = pn[1];
				pdf *= m_brdf->pdfSum(pn[0].isect, pn[0].isect.v) * m_alpha;
				if(pdf <= g_eps)
				{
					//break;
				}
			}
			
			pdf = lpn.pdf * m_brdf->pdfSum(lpn.isect, -ldir) * m_alpha;
			pn[0] = vpn;

			for(uint k = i; k > 0; k--)
			{
				pn[1] = viewpath->getNode(k - 1);
				pc[i + j + 1].set(0.0f, pn[1].pdf * pdf);
				pn[0] = pn[1];
				pdf *= m_brdf->pdfSum(pn[0].isect, pn[0].isect.v) * m_alpha;
				if(pdf <= g_eps)
				{
					//break;
				}
			}
		}
	}

	for(uint k = 1; k < pc.size(); k++)
	{
		//if(k > 5) break;
		c += pc[k].eval();// / static_cast<float>(k);
	check(c, "BDPTIntegrator::Lin()");
	}

	check(c, "BDPTIntegrator::Lin()");

	return float4(c, 1.0f);
}

#elif 1

float4 BDPTIntegrator::Lin(const Isect &_isect, const Ray &_ray) const
{
	float3 c = 0.0f;
	std::shared_ptr<Path> lightpath = createLightpath();
	std::shared_ptr<Path> viewpath = createViewpath(_isect, _ray);
	
	c += _isect.m->ke;// +directLight(_isect);
	for(uint i = 1; i < viewpath->size(); i++)
	{
		Pathnode vpn = viewpath->getNode(i);
		Pathnode lpn = lightpath->getNode(0);

		float3 l = lpn.isect.m->ke * vpn.scale / vpn.pdf;
		c += l / lpn.pdf * evalLight(vpn.isect, lpn.isect) / static_cast<float>(i + 1);

		check(c, "BDPTIntegrator::Lin()");

		for(uint j = 1; j < lightpath->size(); j++)
		{
			lpn = lightpath->getNode(j);
			c += l * lpn.scale / lpn.pdf * evalLight(vpn.isect, lpn.isect, true) / static_cast<float>(j + i + 1);

			check(c, "BDPTIntegrator::Lin()");
		}
	}

	check(c, "BDPTIntegrator::Lin()");

	return float4(c, 1.0f);
}

#else

float3 BDPTIntegrator::Lin(Isect &_isect) const
{
	float3 c = 0.0f;
	Isect isect = _isect;
	std::shared_ptr<Path> lightpath = createLightpath();

	Ray r;
	r.scale = float3(1.0f);
	float pdf, rn;
	uint eyePathSize = 1;

	c += isect.m->ke;
	do
	{
		//if(eyePathSize >= 2) break;

		Pathnode pn = lightpath->getNode(0);
		float3 l = pn.isect.m->ke;
		c += l / pn.pdf * evalLight(isect, pn.isect) / static_cast<float>(eyePathSize);

		check(c, "BDPTIntegrator::Lin()");

		for(uint j = 1; j < lightpath->size(); j++)
		{
			//if(j >= 3) break;

			Pathnode pn = lightpath->getNode(j);
			c += l * pn.brdf / pn.pdf * evalLight(isect, pn.isect, true) / static_cast<float>(j + eyePathSize);

			check(c, "BDPTIntegrator::Lin()");
		}

		float3 raydir;
		pdf = m_brdf->getSample(isect, raydir);
		rn = dot(isect.n, raydir);

		if(rn < g_eps || pdf < g_eps || rand_01i() > m_alpha)
		{
			break;
		}

		pdf *= m_alpha;

		r.scale *= m_brdf->f(isect, raydir) * rn / pdf;
		r = Ray(isect.p, raydir, r.scale);

		eyePathSize++;
	} while(!g_quit && m_accel->intersect(r, isect));

	check(c, "BDPTIntegrator::Lin()");

	return c;
}
#endif