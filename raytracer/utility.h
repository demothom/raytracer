#pragma once

#include <thread>
#include <cstdlib>
#include <stdlib.h>
#include <limits>
#include <cfenv>
#include <iostream>
#include <string>

#include "error.h"
#include "geometry/hlsl.h"

#if 1
#if defined(_DEBUG)
#define MDEBUG
#endif
#else
#define MDEBUG
#endif


#if defined(_DEBUG)
#define NUMTHREADS 1
#else
#define NUMTHREADS 8
#endif



#define WIDTH 1024 - 512
#define HEIGHT 1024 - 256



//#define IMG_USE_DOUBLE

namespace
{
	const float g_eps = 1.0e-04f;
	const float g_2eps = 2.0f * g_eps;

	const float g_pi = 3.14159265358979323846f;
	const float g_pi2 = g_pi * g_pi;
	const float g_ipi = 1.0f / g_pi;
	const float g_ipi2 = 1.0f / g_pi2;

	const float irandmax = 1.0f / (float)RAND_MAX;
	const float irandmaxpp = 1.0f / ((float)RAND_MAX + 1);
	const float irandmax2pp = 1.0f / ((float)RAND_MAX + 2);

	const float g_lwhite = 1.0f;
	const float g_ilwhite2 = 1.0f / (g_lwhite * g_lwhite);

	const std::string g_projDir = std::string("c:/projects/legacy/raytracer/raytracer/");


	const uint g_numThreads = NUMTHREADS;

#if defined(_DEBUG)
	const uint g_width = max((WIDTH) >> 1, 512 + 256);
	const uint g_height = max((HEIGHT) >> 1, 512 + 0);
#else
	const uint g_width = WIDTH;
	const uint g_height = HEIGHT;
#endif

	const uint2 g_ncst_rw = uint2(g_numThreads, 256u / g_numThreads);
	const uint2 g_ncst_img = uint2(16u, 16u);

	bool g_quit;
}
// returns a random float in [0, RAND_MAX]
inline float randf() 
{
	return (float)rand();
}

// returns a random float in [0, 1]
inline float rand_01i()
{
	return randf() * irandmax; // e [0, 1]
}

// returns a random float in [0, 1)
inline float rand_01()
{ 
	return randf() * irandmaxpp; // e [0, 1)
}

// returns a random float in (0, 1)
inline float rand_01e()
{
	return (randf() + 1.0f) * irandmax2pp; // e (0, 1)
}

// returns a random float in [l, u)
inline float rand_lu(float _l, float _u)
{
	return rand_01() * (_u - _l) + _l;
}

// returns a random float in [0, u)
inline float rand_0u(float _u)
{
	return rand_01() * _u;
}

// returns a random float in [0, 2 * PI)
inline float rand_02pi()
{
	return rand_0u(2.0f * g_pi);
}

template<int N>
inline vector<float, N> rand_01()
{
	vector<float, N> v;
	for(int i = 0; i < N; i++)
	{
		v[i] = rand_01();
	}
	return v;
}

//
//template <typename T>
//vector<T, 4> tonemap(vector<T, 4> _c);
template <typename T>
vector<T, 4> tonemap(vector<T, 4> _c)
{
	return _c;
	const vector<T, 4> tm = vector<T, 4>(static_cast<T>(0.2126), static_cast<T>(0.7152), static_cast<T>(0.0722), static_cast<T>(0.0));
	T l = dot(tm, _c);
	T nl = l * (1.0f + l * static_cast<T>(g_ilwhite2)) / (static_cast<T>(1.0f) + l);
	T scale = nl / l;

	return vector<T, 4>(scale * _c.xyz, _c.w);
}

template <typename T>
void check(const T &_val, const std::string &_func)
{
#if defined(MDEBUG)

	int c = fpclassify(_val);
	bool err = false;
	std::string msg;

#define FPERRMSG(x) \
	case (x): \
		err = true; \
		msg.append(#x); \
		break;

	switch(c)
	{
		FPERRMSG(FP_INFINITE);
		FPERRMSG(FP_NAN);
		FPERRMSG(FP_SUBNORMAL);
	default:
		if(_val < T(-g_eps))
		{
			err = true;
			msg.append("val negative");
		}
		break;
	}

	if(err)
	{

		errorGeneral(_func, msg);
	}
	//if(any(_val < T(-g_eps)))
	//{
	//	errorGeneral(_func, "val negative!");
	//}
	//if(any(_val == T(std::numeric_limits<float>::quiet_NaN())))
	//{
	//	errorGeneral(_func, "val isNaN");
	//}
	//if(any(_val == T(std::numeric_limits<float>::infinity())))
	//{
	//	errorGeneral(_func, "val isInfty");
	//}
#endif
}


// sets the FZT bit to flush denormalized floats to zero
void setFTZ();

template <typename T, int N>
void check(const vector<T, N> &_val, const std::string &_func)
{
	for(int i = 0; i < N; i++)
	{
		check(_val[i], _func);
	}
}

// clears all floating point exception bits
void feclear();

// tests for floating point exceptions
void fetest();
