#include "renderer.h"


bool Renderer::init(std::shared_ptr<Integrator> _integrator)
{	
	m_integrator = _integrator;
	g_quit = false;

	m_waitingThreads = 0;
	m_busyThreads = 0;
	m_nextFrame = false;
	m_framecount = 0;
	m_lfc = 4;
	m_sm = 1;

	return true;
}


void Renderer::render(std::shared_ptr<Img> _img, const Camera &_camera)
{
	std::thread manager(&Renderer::manageP, this);
	manager.detach();

	for(uint i = 0; i < g_numThreads; i++)
	{
		std::thread renderer(&Renderer::renderP, this, i, _img, _camera);
		renderer.detach();
	}
}

void Renderer::frame()
{
#if INTEGRATOR != INTEGRATOR_IR
	if(m_framecount & m_lfc)
	{
		m_lfc <<= 1;
		m_sm++;
	}
	m_framecount++;
#endif

	m_integrator->frame();
}

void Renderer::manageP()
{
	const auto f0 = [this]()
	{
		return g_quit || m_waitingThreads >= g_numThreads;
	};
#if defined(THREAD_SYNC_PER_FRAME)
	const auto f1 = [this]()
	{
		return g_quit || m_busyThreads >= g_numThreads;
	};
#endif // THREAD_SYNC_PER_FRAME
	while(!g_quit)
	{
		// wait for renderthreads to start next frame
		std::unique_lock<std::mutex> ul0(m_framesync);
		m_manageCond.wait(ul0, f0);
		m_waitingThreads = 0;

		// prepare next frame
		frame();
#if defined(THREAD_SYNC_PER_FRAME)
		m_nextFrame.store(true);

		// back to work
		m_renderCond.notify_all();
		ul0.unlock();

		// wait until all threads are rendering again
		std::unique_lock<std::mutex> ul1(m_framesync);
		m_manageCond.wait(ul1, f1);
		m_busyThreads = 0;
		m_nextFrame.store(false);
#endif //THREAD_SYNC_PER_FRAME
	}

}

void Renderer::renderP(uint _id, std::shared_ptr<Img> _img, const Camera &_camera)
{
	setFTZ();

	if(!SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_BELOW_NORMAL))
	{
		std::stringstream ss;
		ss << "Renderer::renderP() - ThreadId: " << _id << " ";
		errorWin(ss.str());
	}


#if defined(THREAD_SYNC_PER_FRAME)
	const auto f = [this]()
	{
		return g_quit || m_nextFrame.load();
	};
	const auto notf = [f]()
	{
		return g_quit || !f();
	};
#endif //THREAD_SYNC_PER_FRAME
	
	srand((uint)(&_id));

	while(!g_quit)
	{
#if defined(THREAD_SYNC_PER_FRAME)
		// wait for preparation of the next frame
		std::unique_lock<std::mutex> ul(m_framesync);
		m_waitingThreads++;
		m_manageCond.notify_all();
		m_renderCond.wait(ul, f);
		ul.unlock();
		m_busyThreads++;
		m_manageCond.notify_all();
#else
		m_waitingThreads++;
		m_manageCond.notify_all();
#endif //THREAD_SYNC_PER_FRAME

#if defined(EXCLUSIVE_THREAD_COLS)
		for(uint j = _id; j < _img->getWidth(); j += g_numThreads)
#else //EXCLUSIVE_THREAD_COLS
		for(uint j = 0; j < _img->getWidth(); j++)
#endif //EXCLUSIVE_THREAD_COLS
		{
			for(uint i = 0; i < _img->getHeight(); i++)
			{
				float3 rdv, rdu;
				float4 c = 0.f;
				Ray r;

				if(g_quit)
				{
					return;
				}

				uint samples = g_rendererSamples * m_sm;
				for(uint k = 0; k < samples; k++)
				{
					c += m_integrator->integrate(_camera.getRay(i, j));
				}

				_img->addSample(i, j, c, _id);
			}
		}
	}
}

void Renderer::quit()
{
	g_quit = true;
}

