#pragma once
#include "renderer.h"
#include "ltintegrator.h"

class LTRenderer :	public Renderer
{
public:
	virtual bool init(std::shared_ptr<Integrator> integrator) override;
private:
	virtual void renderP(uint id, std::shared_ptr<Img> img, const Camera &camera) override;
	std::shared_ptr<Integrator> m_integrator;
};

