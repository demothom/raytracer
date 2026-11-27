#pragma once

#include <thread>
#include <atomic>
#include <condition_variable>

#include "integrator.h"
#include "..\img.h"
#include "..\camera.h"

class Renderer
{
public:
	virtual bool init(std::shared_ptr<Integrator> integrator);
	void render(std::shared_ptr<Img> img, const Camera &camera);
	void frame();
	void quit();

protected:
private:
	virtual void renderP(uint id, std::shared_ptr<Img> img, const Camera &camera);
	void manageP();

	std::shared_ptr<Integrator> m_integrator;

	uint64_t m_lfc;
	uint m_framecount;
	std::atomic<uint> m_waitingThreads, m_busyThreads, m_sm;
	std::condition_variable m_renderCond, m_manageCond;
	std::atomic<bool> m_nextFrame;
	std::mutex m_framesync, m_columnsync;
};

