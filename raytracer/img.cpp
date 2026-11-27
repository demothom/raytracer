#include "img.h"

#if defined(IMG_USE_DOUBLE)
double4 operator+(const double4 &_left, const float4 &_right)
{
	double4 v;
	for(uint i = 0; i < 4; i++)
	{
		v[i] = _left[i] + static_cast<double>(_right[i]);
	}
	return v;
}

double4 &operator+=(double4 &_left, const float4 &_right)
{
	for(uint i = 0; i < 4; i++)
	{
		_left[i] += static_cast<double>(_right[i]);
	}
	return _left;
}
#endif

Img::Img()
	: w(0u)
	, h(0u)
	, m_pixels(NULL)
	, m_numLightSamples(0.)
{
}

bool Img::init(uint _w, uint _h)
{

	w = _w;
	h = _h;

	m_pixels = new double4[w * h];
	if(!m_pixels)
	{
		errorGeneral("Img::init()", "new double4[]");
		return false;
	}

	reset();

	for(uint i = 0; i < g_numThreads; i++)
	{
		m_lwp[i] = uint2(0u, 0u);
	}

	m_writing = false;
	m_reading = false;

	std::thread manager(&Img::manageP, this);
	manager.detach();

	return true;
}


Img::~Img(void)
{
	delete[] m_pixels;
}

void Img::setPixel(uint _i, uint _j, float4 _color)
{
	m_pixels[_i + _j * h] = _color;
}

void Img::setPixel(uint2 _pos, float4 _color)
{
	setPixel(_pos.x, _pos.y, _color);
}


bool Img::addSample(uint _i, uint _j, float4 _color, uint _id)
{
	check(_color, "Img::addSample()");

	std::unique_lock<std::mutex> ul(m_writesync[_id]);
	m_pqueue[_id].push_back(Pixel(_color, _i, _j, _id));
	m_manageCond.notify_all();
	return true;
}

void Img::addToPixel(uint _i, uint _j, float4 _color)
{
	m_pixels[_i + _j * h] += _color;
}

bool Img::addSample(uint2 _pos, float4 _color, uint _id)
{
	return addSample(_pos.x, _pos.y, _color, _id);
}

double4 Img::getPixel(uint _i, uint _j) const
{
	double4 c = m_pixels[_i + _j * h];
	return c;
}

const uint2 * Img::getrwpos() const
{
	return m_lwp;
}

double4 Img::getPixel(uint2 _pos) const
{
	return getPixel(_pos.x, _pos.y);
}


void Img::reset()
{
	//for(uint i = 0; i < w * h; i++)
	//{
	//	m_pixels[i] = double4(0.0, 0.0, 0.0, 0.0);
	//}

	memset(m_pixels, 0, w * h * sizeof(double4));
	memset(m_nls, 0, g_numThreads * sizeof(uint));

	m_wcs[0].assign(w, false);
	m_wcs[1].assign(w, false);
}

uint Img::getWidth() const
{
	return w;
}

uint Img::getHeight() const
{
	return h;
}

uint2 Img::getExtent() const
{
	return uint2(w, h);
}

bool Img::writeToFile(const std::string &_path)
{
	FILE *fout;
	errno_t err = ::fopen_s(&fout, _path.c_str(), "wb");
	if(err)
	{
		errorGeneral("Img::writeToFile()", "Could not open file: " + _path);
		return false;
	}
		
	float *img = new float[w * h * 3];
	flipY();

	for(uint j = 0; j < w; j++)
	{
		for(uint i = 0; i < h; i++)
		{
			double4 c = tonemap(m_pixels[i + j * h]);
			for(uint k = 0; k < 3; k++)
			{
				//switch to row-major for HDR-Shop
				img[(i * w + j) * 3 + k] = static_cast<float>(c[k] / c.w);
			}
		}
	}

	::fprintf(fout, "PF\n");
	::fprintf(fout, "%u %u\n", w, h);
	::fprintf(fout, "-1\n");
	size_t written = ::fwrite(img, 3*sizeof(float), w * h, fout);

	if(written != size_t(w * h))
	{
		std::stringstream wss;

		wss << "Failed to complete write operation, " << (uint)written << " of " << w * h << " values written!";
		errorGeneral("Img::writeToFile() - fwrite()",  wss.str());
		return false;
	}

	delete[] img;
	img = 0;

	fclose(fout);
	return true;
}

void Img::flipY()
{
	double4 *img = new double4[w * h];

	for(uint i = 0; i < h; i++)
	{
		for(uint j = 0; j < w; j++)
		{
			img[i + j * h] = m_pixels[(h - i - 1) + j * h];
		}
	}
	double4 *tmp = m_pixels;
	m_pixels = img;
	img = tmp;
	
	delete[] img;
	img = 0;
}

void Img::getColum(uint _j, double4 *_dest) const
{
	std::memcpy(_dest + _j * h, m_pixels + _j * h, h * sizeof(double4));
}

void Img::getNewData(double4 *_dest)
{
	auto waitForWrite = [this]()
	{
		return !m_writing;
	};

	std::unique_lock<std::mutex> ul(m_readsync);
	if(m_writing)
	{
		m_readCond.wait(ul, waitForWrite);
	}
	m_reading = true;
	ul.unlock();
	m_manageCond.notify_all();

	std::vector<uint> cols;

	for(uint i = 0; i < w; i++)
	{
		if(1 || m_wcs[0][i] || m_wcs[1][i])
		{
			cols.push_back(i);
		}
	}

	m_wcs[1].swap(m_wcs[0]);
	m_wcs[0].assign(w, false);

	for(uint i = 0; i < cols.size(); i++)
	{
		memcpy(_dest + cols[i] * h, m_pixels + cols[i] * h, h * sizeof(double4));
	}

	m_reading = false;
	m_manageCond.notify_all();
}

void Img::manageP()
{
	auto waitForRead = [this]()
	{
		return !m_reading;
	};

	auto notWaitForRead = [&waitForRead]()
	{
		return !waitForRead();
	};

	while(!g_quit)
	{
		std::unique_lock<std::mutex> ul1(m_readsync);
		if(m_reading)
		{
			m_manageCond.wait(ul1, waitForRead);
		}
		m_writing = true;

		writeNewPixels();
		m_writing = false;
		ul1.unlock();
		m_readCond.notify_all();

		std::unique_lock<std::mutex> ul2(m_readsync);
		m_manageCond.wait(ul2, notWaitForRead);
	}
}

void Img::writeNewPixels()
{
	for(uint i = 0; i < g_numThreads; i++)
	{
		std::unique_lock<std::mutex> ul(m_writesync[i]);
		for(uint j = 0; j < m_pqueue[i].size(); j++)
		{
			Pixel px = m_pqueue[i][j];
			addToPixel(px.p.x, px.p.y, px.c);
			m_lwp[i] = px.p;
			m_wcs[0][px.p.y] = true;
		}

		m_pqueue[i].clear();
		m_numLightSamples += static_cast<double>(m_nls[i]);
		m_nls[i] = 0;
	}
}

float Img::getNumLightSamples() const
{
	return static_cast<float>(m_numLightSamples);
}

void Img::addLightImg(std::shared_ptr<Img> _lightImg)
{
	
}

void Img::incLightSamples(uint _id)
{
	m_nls[_id]++;
}