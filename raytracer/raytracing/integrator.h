#pragma once

#include "defraytracing.h"

#include "accelerator.h"
#include "path.h"
#include "brdf.h"
#include "phongbrdf.h"
#include "wardbrdf.h"
#include "testbrdf.h"
#include "..\img.h"
#include "..\camera.h"

class Integrator
{
public:
	Integrator();
	bool init(std::shared_ptr<Accelerator> accel, float alpha,
			  Camera cam, std::shared_ptr<Img> lightImg = nullptr);
	virtual void frame();
	virtual float4 integrate(const Ray &ray) const;
	void incLightSamples(uint id);
protected:
	virtual bool init();
	virtual float4 Lin(const Isect &_isect, const Ray &_ray) const = 0;
	float3 directLight(const Isect &_isect) const;
	bool evalPath(const Isect &pisect, const Isect &lisect, float3 &pbrdf) const;
	bool evalPath(const Isect &pisect, const Isect &lisect, float3 &pbrdf, float3 &lbrdf, float &gt, float3 &ldir) const;

	std::shared_ptr<Path> createLightpath(uint bounces = 0) const;
	std::shared_ptr<Path> createViewpath(const Isect &isect, const Ray &ray, uint bounces = 0) const;

	std::shared_ptr<Accelerator> m_accel;
	std::shared_ptr<BRDF> m_brdf;
	std::shared_ptr<Img> m_lightImg;
	Camera m_cam;

	float m_alpha, m_ialpha;
private:
	bool evalPath(const Isect &pisect, const Isect &lisect, float &gt, float3 &ldir) const;
};

