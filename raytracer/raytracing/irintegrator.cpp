#include "irintegrator.h"

bool IRIntegrator::init()
{
	m_framecount = 0;
	m_lfc = 4;
	m_lpm = 1;
	m_nlpm = 1;

#if NUM_LIGHT_THREADS > 1
	std::vector<std::thread> threads;
	for(uint i = 0; i < g_numLightThreads; i++)
	{
		threads.emplace_back(&IRIntegrator::createLightpathsP, this, i);
	}
	for(auto &t : threads)
	{
		t.join();
	}
#else
	std::thread t(&IRIntegrator::createLightpathsP, this, 0);
	t.join();
#endif
	return true;
}

void IRIntegrator::frame()
{
	const auto creatorThreadsDone = [this]()
	{
		return m_creatorThreadsTerminated >= g_numLightThreads;
	};

	std::unique_lock<std::mutex> ul(m_mtx);

	m_lpm = m_nlpm;
	if(!creatorThreadsDone())
	{
		m_lpcond.wait(ul, creatorThreadsDone);
	}

	m_lightpaths.clear();
	for(uint i = 0; i < g_numLightThreads; i++)
	{
		for(uint j = 0; j < g_numLightPathsPerThread * m_lpm; j++)
		{
			m_lightpaths.push_back(m_nextLightpaths[i][j]);
		}
	}

	if(m_framecount & m_lfc)
	{
		m_lfc <<= 1;
		m_nlpm++;
	}
	m_framecount++;

	ul.unlock();
	m_creatorThreadsTerminated = 0;

	for(uint i = 0; i < g_numLightThreads; i++)
	{
		std::thread t(&IRIntegrator::createLightpathsP, this, i);
		t.detach();
	}
}

float4 IRIntegrator::Lin(const Isect &_isect, const Ray &_ray) const
{
	float3 c = 0.0f;
	Isect isect = _isect;

	for(uint i = 0; i < g_numLightPaths * m_lpm; i++)
	{	
		Pathnode pn = m_lightpaths[i]->getNode(0);
		float3 l = pn.isect.m->ke;
		float3 pbrdf;
		if(evalPath(isect, pn.isect, pbrdf))
		{
			c += l * pbrdf / pn.pdf;
		}
		
		check(c, "IRIntegrator::Lin()");

		for(uint j = 1; j < m_lightpaths[i]->size(); j++)
		{
			pn = m_lightpaths[i]->getNode(j);
			float3 lbrdf;
			float gt;
			float3 ldir = float3();
			if(evalPath(isect, pn.isect, pbrdf, lbrdf, gt, ldir))
			{
				c += l * pbrdf * lbrdf * pn.scale * gt / pn.pdf;
			}
			check(c, "IRIntegrator::Lin()");

			// if(j >= 4) break;
		}
	}

	return float4(isect.m->ke * static_cast<float>(g_numLightPaths * m_lpm) + c, static_cast<float>(g_numLightPaths * m_lpm));
}


void IRIntegrator::createLightpathsP(uint _id)
{
	setFTZ();

	srand((uint)&_id);

	std::lock_guard<std::mutex> lg(m_mtx);
	m_nextLightpaths[_id].clear();
	for(uint i = 0; i < g_numLightPathsPerThread * m_nlpm; i++)
	{
		m_nextLightpaths[_id].push_back(createLightpath());
	}

	m_creatorThreadsTerminated++;
	m_lpcond.notify_all();
}
