#pragma once

#include <mutex>
#include <atomic>
#include <condition_variable>

#include "integrator.h"

class IRIntegrator : public Integrator
{
public:
	virtual void frame() override;
private:
	virtual bool init() override;
	float4 Lin(const Isect &isect, const Ray &ray) const override;

	void createLightpathsP(uint id);

	uint64_t m_lfc;
	uint m_lpm, m_nlpm, m_framecount;
	std::vector<std::shared_ptr<Path>> m_lightpaths;
	std::vector<std::shared_ptr<Path>> m_nextLightpaths[g_numLightThreads];

	mutable std::condition_variable m_lpcond;
	mutable std::atomic<uint> m_creatorThreadsTerminated;
	mutable std::mutex m_mtx;
};

