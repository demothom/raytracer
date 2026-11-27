#include "ltrenderer.h"

bool LTRenderer::init(std::shared_ptr<Integrator> _integrator)
{
	m_integrator = _integrator;
	g_quit = false;

	return true;
}


void LTRenderer::renderP(uint _id, std::shared_ptr<Img> _img, const Camera &_camera)
{
	setFTZ();

	if(!SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_BELOW_NORMAL))
	{
		std::stringstream ss;
		ss << "Renderer::renderP() - ThreadId: " << _id << " ";
		errorWin(ss.str());
	}

	while(!g_quit)
	{
		m_integrator->incLightSamples(_id);
		m_integrator->integrate(Ray());
	}
}