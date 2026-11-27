#include "ltintegrator.h"

float4 LTIntegrator::integrate(const Ray &_ray) const
{
	std::shared_ptr<Path> lightpath = createLightpath();
	Isect eye;
	eye.p = m_cam.pos;
	eye.m = std::make_shared<Material>();
	float3 l = lightpath->getNode(0).isect.m->ke;

	for(uint k = 0; k < lightpath->size(); k++)
	{
		Pathnode pn = lightpath->getNode(k);
		int i, j;
		float dA, d;
		float3 dir = (eye.p - pn.isect.p);
		float dn = dot(dir, pn.isect.n);
		if(dn <= 0.0f)
		{
			continue;
		}

		float ld = length(dir);
		dir /= ld;
		Ray ray(pn.isect.p, dir);
		if(!m_cam.connect(ray, i, j, dA, d))
		{
			continue;
		}

		Ray sr(pn.isect.p, dir, ld);
		if(m_accel->intersect(sr))
		{
			continue;
		}


		eye.n = m_cam.w;

		float3 brdf = m_brdf->f(pn.isect, dir);
		//if(!evalPath(pn.isect, eye, brdf))
		//{
		//	continue;
		//}

		//float ca = dot(dir, _camera.w);
		//float a = _camera.tanfov / _camera.fh;
		//float d = length2(_camera.left + static_cast<float>(i)* _camera.du + static_cast<float>(j)* _camera.dv);
		
		ld += d;
		ld *= ld;
		float3 c = l * dn * dA * pn.scale * brdf / (pn.pdf * ld);

		m_lightImg->addSample(i, j, float4(c, 1.0f), 0);

	}
	return float4(0.0f);
}

float4 LTIntegrator::Lin(const Isect &_isect, const Ray &_ray) const
{
	return float4(0.0f);
}