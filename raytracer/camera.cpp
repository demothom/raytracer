#include "camera.h"

Camera::Camera(int _width, int _height)
	: width(_width)
	, height(_height)
{
}

Camera::Camera(int _width, int _height,
			   const float3 &_pos, const float3 &_up, const float3 &_lookAt,
			   float _fov)
	: width(_width)
	, height(_height)
	, pos(_pos)
	, lookAt(_lookAt)
	, up(_up)
	, fov(_fov)
{
	w = normalize(lookAt - pos);
	u = normalize(up - dot(up, w) * w);
	v = cross(w, u);

	fw = static_cast<float>(_width);
	fh = static_cast<float>(_height);
	aspect = fw / fh;
	tanfov = tan(fov * 0.5f);
	t = tanfov * float2(1.0f / fh, 1.0f / fw);
	du = -2.0f * t.x * u;
	dv = 2.0f * t.y * aspect * v;
	left = w + tanfov * (u - aspect * v);
}

void Camera::getONS(float3 &_u, float3 &_v, float3 &_w) const
{
	_u = u;
	_v = v;
	_w = w;
}

Ray Camera::getRay(int _i, int _j) const
{
	float3 dir = left + static_cast<float>(_i) * du + static_cast<float>(_j) * dv;
	dir += rand_01() * du + rand_01() * dv;

	return Ray(pos, normalize(dir));
}

bool Camera::connect(const Ray &_ray, int &_i, int  &_j, float &_dA, float &_d) const
{
	float3 d = float3(-dot(_ray.dir, v), dot(_ray.dir, u), -dot(_ray.dir, w));

	if(d.z <= 0.0f)
	{
		return false;
	}

	float s = dot(w, d);

	d.x /= (d.z * aspect * tanfov);
	d.y /= (d.z * tanfov);

	if(abs(d.x) > 1.0f || abs(d.y) > 1.0f)
	{
		return false;
	}

	_i = static_cast<int>((d.y + 1.0f) * 0.5f * (fh - 1.0f));
	_j = static_cast<int>((d.x + 1.0f) * 0.5f * (fw - 1.0f));
	float costheta4 = 1.0f /(d.z * d.z);
	//_dA = 4.0f * tanfov * tanfov * aspect;// *dot(w, _ray.dir);
	float lcf2 = log(cos(fov * 0.5f));
	lcf2 *= lcf2;
	float isa = .5f * atan(aspect * tanfov * tanfov 
							/ (2.0f * sqrt(4.0f + (aspect * aspect + 1.0f) * tanfov * tanfov)));
	_dA = costheta4 * fw * fh * isa / (tanfov * tanfov * tanfov);
	_d = 1.0f / d.z;

	return true;

}
