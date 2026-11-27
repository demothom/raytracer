#include "testbrdf.h"


TestBRDF::TestBRDF()
{
	m_phong = std::make_shared<PhongBRDF>();
	m_ward = std::make_shared<WardBRDF>();
	m_mdward = std::make_shared<MDWardBRDF>();

}


#define TESTBRDF_F_WARD
#define TESTBRDF_SAMPLE_WARD

float3 TestBRDF::f(const Isect &_isect, const float3 &_out) const
{
#ifdef TESTBRDF_F_WARD
	return m_mdward->f(_isect, _out);
#else
	return m_phong.f(_isect, _out);
#endif
}

float TestBRDF::specularSample(const Isect &_isect, float3 &_dir) const
{
#ifdef TESTBRDF_SAMPLE_WARD
	return m_mdward->getSample(_isect, _dir);
#else
	return m_phong.getSample(_isect, _dir);
#endif
}

float TestBRDF::pdfSpecular(const Isect &_isect, const float3 &_dir) const
{
#ifdef TESTBRDF_SAMPLE_WARD
	return m_mdward->pdfSpecular(_isect, _dir);
#else
	return m_phong.pdfSpecular(_isect, _dir);
#endif
}