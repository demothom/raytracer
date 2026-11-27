#pragma once

#include <string>

#include "utility.h"

#ifdef max
#undef max
#endif

#ifdef min
#undef min
#endif

struct Material
{
	Material()
		: name(std::string("default"))
		, ka(0.0f)
		, kd(0.0f)
		, ks(0.0f)
		, ke(0.0f)
		, kt(0.0f)
		, ns(1.0f)
		, ni(1.0f)
	{
	}
	std::string getName() { return name;}

	void prepare()
	{
		alpha = 1.0f / sqrt(ns + 1.0f);
		alpha2 = 1.0f / (ns + 1.0f);
		ialpha2 = ns + 1.0f;
		inspp = 1.0f / (ns + 1.0f);

		float3 nf = max(float3(1.0f, kd + ks));
		kd /= nf;
		ks /= nf;

		p.x = (kd.x + kd.y + kd.z + g_eps) / 3.0f;
		p.y = (ks.x + ks.y + ks.z) / 3.0f;
		p.z = 0.0f;// length(kt);

		p /= (p.x + p.y + p.z);

	}

	std::string name;
	float3 ka;
	float3 kd;
	float3 ks;
	float3 ke;
	float3 kt;
	float ns;
	float ni;

	float alpha, alpha2, ialpha2, inspp;
	float3 p;
};