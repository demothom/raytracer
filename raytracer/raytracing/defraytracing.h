#pragma once

#include "..\utility.h"

#define INTEGRATOR_PT 0
#define INTEGRATOR_BDPT 1
#define INTEGRATOR_IR 2
#define INTEGRATOR_LT 3
#define INTEGRATOR 0

#define PHONGBRDF 0
#define WARDBRDF 1
#define MDWARDBRDF 2
#define INTEGRATOR_BRDF 1

#define VIEWPATH_BOUNCES 8
#define LIGHTPATH_BOUNCES 8

#if defined(_DEBUG)
#define RENDERER_SAMPLES 1
#define INTEGRATOR_LIGHT_SAMPLES 4
#define NUM_LIGHT_PATHS_PER_THREAD 8
#define NUM_LIGHT_THREADS 1
#else
#if INTEGRATOR == INTEGRATOR_IR
#define RENDERER_SAMPLES 1
#else
#define RENDERER_SAMPLES 64
#endif
#define INTEGRATOR_LIGHT_SAMPLES 8
#define NUM_LIGHT_PATHS_PER_THREAD 32
#define NUM_LIGHT_THREADS 8
#endif

#if NUMTHREADS > 1
#define EXCLUSIVE_THREAD_COLS
#define EXCLUSIVE_THREAD_ACCESS
//#define THREAD_SYNC_PER_FRAME
#endif

#if !defined(THREAD_SYNC_PER_FRAME) && INTEGRATOR == INTEGRATOR_IR
#define THREAD_SYNC_PER_FRAME
#endif

#if !defined(EXCLUSIVE_THREAD_COLS)
#define EXCLUSIVE_THREAD_ACCESS
#endif

namespace
{
	const uint g_rendererSamples = RENDERER_SAMPLES;

	const uint g_integratorLightSamples = INTEGRATOR_LIGHT_SAMPLES;

	const uint g_viewpathBounces = VIEWPATH_BOUNCES;
	const uint g_lightpathBounces = LIGHTPATH_BOUNCES;

	const uint g_numLightThreads = NUM_LIGHT_THREADS;
	const uint g_numLightPathsPerThread = NUM_LIGHT_PATHS_PER_THREAD;
	const uint g_numLightPaths = g_numLightPathsPerThread * g_numLightThreads;

}