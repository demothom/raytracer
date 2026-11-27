#pragma once

#include <string>
#include <fstream>
#include <sstream>
#include <iostream>
#include <vector>
#include <mutex>
#include <atomic>
#include <condition_variable>
#include <algorithm>
#include <queue>
#include <memory>

#include "raytracing\defraytracing.h"


#ifdef IMG_USE_DOUBLE
typedef vector<double, 4> double4;

double4 operator+(const double4 &_left, const float4 &_right);
double4 &operator+=(double4 &_left, const float4 &_right);
#else
typedef float4 double4;
#endif

class Img
{
public:
	Img();
	~Img(void);

	bool init(uint w, uint h);
	void setPixel(uint i, uint j, float4 c);
	void setPixel(uint2 pos, float4 c);
	virtual bool addSample(uint i, uint j, float4 c, uint id);
	bool addSample(uint2 pos, float4 c, uint id);
	double4 getPixel(uint i, uint j) const;
	double4 getPixel(uint2 pos) const;
	void getColum(uint j, double4 *dest) const;
	void getNewData(double4 *dest);
	const uint2 * getrwpos() const;
	float getNumLightSamples() const;
	void incLightSamples(uint id);
	void addLightImg(std::shared_ptr<Img> lightImg);
	void reset();
	uint getWidth() const;
	uint getHeight() const;
	uint2 getExtent() const;
	bool writeToFile(const std::string &path);
	void flipY();

private:
	struct Pixel
	{
		Pixel(const float4 &c, uint i, uint j, uint id) 
			: p(i, j), c(c), id(id)
		{
		};
		uint2 p;
		float4 c;
		uint id;
	};

	void addToPixel(uint i, uint j, float4 color);
	void manageP();
	void writeNewPixels();
	
	std::vector<bool> m_wcs[2];

	// queue for pixels to be added to the image
	std::vector<Pixel> m_pqueue[g_numThreads];

	std::condition_variable m_readCond, m_manageCond;
	std::mutex m_readsync, m_writesync[g_numThreads];
	std::atomic<bool> m_writing, m_reading;

	uint w, h;
	double4 * m_pixels;
	uint2 m_lwp[g_numThreads]; // last written pixel coordinates

	double m_numLightSamples;
	uint m_nls[g_numThreads]; // num lightsamples per thread
#if !defined(EXCLUSIVE_THREAD_ACCESS)
	std::mutex m_mtx;
#endif
};

