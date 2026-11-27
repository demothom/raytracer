// from: http://cg.ibds.kit.edu

#pragma once
#ifndef HLSL_H
#define HLSL_H


#include "hlsl_def.h"
#include <math.h>
//#include <D3DX11.h>
//#include <D3DX10math.h>


#ifdef max
#undef max
#endif

#ifdef min
#undef min
#endif

#define VEC_EQUAL
#ifndef VEC_EQUAL
template <typename T, int N>
bool operator==(const vector<T, N> &_a, const vector<T, N> &_b)
{
    for(int i = 0; i < N; i++)
	{
        if(_a[i] != _b[i]) return false;
    }
    return true;
}
#else
template <typename T, int N>
vector<T, N> operator==(const vector<T, N> &_a, const vector<T, N> &_b)
{
	vector<T, N> v;
	for(int i = 0; i < N; i++)
	{
		v[i] = _a[i] == _b[i] ? (T)1 : (T)0;
	}
	return v;
}
#endif

#ifndef VEC_EQUAL
template <typename T, int N>
bool operator!=(const vector<T, N> &_a, const vector<T, N> &_b)
{
    for(int i = 0; i < N; i++)
	{
        if(_a[i] == _b[i]) return false;
    }
    return true;
}
#else
template <typename T, int N>
vector<T, N> operator!=(const vector<T, N> &_a, const vector<T, N> &_b)
{
	vector<T, N> v;
	for(int i = 0; i < N; i++)
	{
		v[i] = _a[i] != _b[i] ? (T)1 : (T)0;
	}
	return v;
}
#endif

template <typename T, int N>
vector<T, N> operator>(const vector<T, N> &_a, const vector<T, N> &_b)
{
    vector<T, N> v;
    for(int i = 0; i < N; i++)
	{
        v[i] = _a[i] > _b[i] ? (T)1 : (T)0;
    }
    return v;
}

template <typename T, int N>
vector<T, N> operator<(const vector<T, N> & _a, const vector<T, N> & _b)
{
    vector<T, N> v;
    for(int i = 0; i < N; i++) 
	{
        v[i] = _a[i] < _b[i] ? (T)1 : (T)0;
    }
    return v;
}


template <typename T, int N>
vector<T, N> operator>=(const vector<T, N> & _a, const vector<T, N> & _b)
{
    vector<T, N> v;
    for(int i = 0; i < N; i++)
	{
        v[i] = _a[i] >= _b[i] ? (T) 1 : (T)0;
    }
    return v;
}

template <typename T, int N>
vector<T, N> operator<=(const vector<T, N> & _a, const vector<T, N> & _b) 
{
    vector<T, N> v;
    for(int i = 0; i < N; i++) 
	{
        v[i] = _a[i] <= _b[i] ? (T)1 : (T)0;
    }
    return v;
}

template <typename T, int N>
inline vector<T, N> operator+(const vector<T, N> & _a) 
{
    return _a;
}

template <typename T, int N>
vector<T, N> operator-(const vector<T, N> & _a) 
{
    vector<T, N> v;
    for(int i = 0; i < N; i++) 
	{
        v[i] = -_a[i];
    }
    return v;
}

template <typename T, int N>
vector<T, N> operator+(const vector<T, N> & _a, const vector<T, N> & _b) 
{
    vector<T, N> v;
    for(int i = 0; i < N; i++)
	{
        v[i] = _a[i] + _b[i];
    }
    return v;
}

template <typename T, int N>
vector<T, N> operator+(const vector<T, N> & _a, T _k)
{
    vector<T, N> v;
    for(int i = 0; i < N; i++)
	{
        v[i] = _a[i] + _k;
    }
    return v;
}

template <typename T, int N>
vector<T, N> operator+(T _k, const vector<T, N> & _a)
{
    vector<T, N> v;
    for(int i = 0; i < N; i++)
	{
        v[i] = _a[i] + _k;
    }
    return v;
}

template <typename T, int N>
vector<T, N>& operator+=(vector<T, N> & _a, const vector<T, N> & _b)
{
    for(int i = 0; i < N; i++) 
	{
        _a[i] += _b[i];
    }
    return _a;
}

template <typename T, int N>
vector<T, N>& operator+=(vector<T, N> & _a, T _k) 
{
    for(int i = 0; i < N; i++) 
	{
        _a[i] += _k;
    }
    return _a;
}

template <typename T, int N>
vector<T, N> operator-(const vector<T, N> & _a, const vector<T, N> & _b)
{
    vector<T, N> v;
    for(int i = 0; i < N; i++) 
	{
        v[i] = _a[i] - _b[i];
    }
    return v;
}

template <typename T, int N>
vector<T, N> operator-(const vector<T, N> & _a, T _k)
{
    vector<T, N> v;
    for(int i = 0; i < N; i++)
	{
        v[i] = _a[i] - _k;
    }
    return v;
}

template <typename T, int N>
vector<T, N> operator-(T _k, const vector<T, N> & _a) 
{
    vector<T, N> v;
    for(int i = 0; i < N; i++) 
	{
        v[i] = _k - _a[i];
    }
    return v;
}

template <typename T, int N>
vector<T, N>& operator-=(vector<T, N> & _a, const vector<T, N> & _b)
{
    for(int i = 0; i < N; i++)
	{
        _a[i] -= _b[i];
    }
    return _a;
}

template <typename T, int N>
vector<T, N>& operator-=(vector<T, N> & _a, T _k) 
{
    for(int i = 0; i < N; i++) 
	{
        _a[i] -= _k;
    }
    return _a;
}

template <typename T, int N>
vector<T, N> operator*(const vector<T, N> & _a, const vector<T, N> & _b)
{
    vector<T, N> v;
    for(int i = 0; i < N; i++) 
	{
        v[i] = _a[i] * _b[i];
    }
    return v;
}

template <typename T, int N>
vector<T, N> operator*(const vector<T, N> &_a, T _k)
{
    vector<T, N> v;
    for(int i = 0; i < N; i++)
	{
        v[i] = _a[i] * _k;
    }
    return v;
}

template <typename T, int N>
vector<T, N> operator*(T _k, const vector<T, N> & _a)
{
    vector<T, N> v;
    for(int i = 0; i < N; i++)
	{
        v[i] = _a[i] * _k;
    }
    return v;
}


template <typename T, int N>
vector<T, N>& operator*=(vector<T, N> & _a, const vector<T, N> & _b)
{
    for(int i = 0; i < N; i++)
	{
        _a[i] *= _b[i];
    }
    return _a;
}

template <typename T, int N>
vector<T, N>& operator*=(vector<T, N> & _a, T _k)
{
    for(int i = 0; i < N; i++)
	{
        _a[i] *= _k;
    }
    return _a;
}

template <typename T, int N>
vector<T, N> operator/(const vector<T, N> & _a, const vector<T, N> & _b)
{
    vector<T, N> v;
    for(int i = 0; i < N; i++)
	{
        v[i] = _a[i] / _b[i];
    }
    return v;
}

template <typename T, int N>
vector<T, N> operator/(const vector<T, N> & _a, T _k) 
{
    vector<T, N> v;
    for(int i = 0; i < N; i++) 
	{
        v[i] = _a[i] / _k;
    }
    return v;
}

template <typename T, int N>
vector<T, N> operator/(T _k, const vector<T, N> & _a) 
{
    vector<T, N> v;
    for(int i = 0; i < N; i++)
	{
        v[i] = _k / _a[i];
    }
    return v;
}

template <typename T, int N>
vector<T, N>& operator/=(vector<T, N> & _a, const vector<T, N> & _b) 
{
    for(int i = 0; i < N; i++) 
	{
        _a[i] /= _b[i];
    }
    return _a;
}

template <typename T, int N>
vector<T, N>& operator/=(vector<T, N> & _a, T _k)
{
    for(int i = 0; i < N; i++)
	{
        _a[i] /= _k;
    }
    return _a;
}

template <typename T>
T abs(T _x) {
    return _x < (T)0 ? -_x : _x;
}

template <typename T, int N>
vector<T, N> abs(const vector<T, N> & _a) 
{
    vector<T, N> v;
    for (int i = 0; i < N; i++) 
	{
        v[i] = abs(_a[i]);
    }
    return v;
}

template <typename T, int N>
bool any(const vector<T, N> & _a) 
{
    for(int i = 0; i < N; i++)
	{
        if(_a[i]) return true;
    }
    return false;
}

template <typename T>
bool any(const T &_a)
{
	return _a;
}

template <typename T, int N>
bool all(const vector<T, N> & _a)
{
    for(int i = 0; i < N; i++)
	{
        if(!_a[i]) return false;
    }
    return true;
}

template <typename T>
bool all(const T &_a)
{
	return _a;
}

template <typename T, int N>
T dot(const vector<T, N> & _a, const vector<T, N> & _b) 
{
    T k = (T)0;
    for(int i = 0; i < N; i++) {
        k += _a[i] * _b[i];
    }
    return k;
}

template <typename T>
inline T clamp(T _x, T _a, T _b) 
{
    return _x < _a ? _a : _x > _b ? _b : _x;
}

template <typename T>
vector<T, 3> cross(const vector<T, 3> & _a, const vector<T, 3> & _b) 
{
    vector<T, 3> c;
    c[0] = _a[1] * _b[2] - _a[2] * _b[1];
    c[1] = _a[2] * _b[0] - _a[0] * _b[2];
    c[2] = _a[0] * _b[1] - _a[1] * _b[0];
    return c;
}

inline float degrees(float _x)
{
    return _x * 57.295779513082320876798154814105f;
}

template <typename T, int N>
T length(const vector<T, N> & _a) 
{
    return sqrt(dot(_a, _a));
}

template <typename T, int N>
T length_sqr(const vector<T, N> & _a)
{
    return dot(_a, _a);
}

template <typename T, int N>
T length2(const vector<T, N> & _a)
{
    return dot(_a, _a);
}

template <typename T, int N>
inline T distance_sqr(const vector<T, N> & _a, const vector<T, N> & _b)
{
    return length_sqr(_a - _b);
}

template <typename T>
T lerp(T _a, T _b, T _t)
{
#if 0
    // THIS IS FASTER
    return _a + (_b - _a) * _t;
#else
    // THIS IS MORE STABLE
    return _a * ((T)1 - _t) + _b * _t;
#endif
}

template <typename T, int N>
vector<T, N> lerp(const vector<T, N> & _a, const vector<T, N> & _b, const vector<T, N> & _t) 
{
    vector<T, N> c;
    for (int i = 0; i < N; i++) {
        c[i] = lerp(_a[i], _b[i], _t[i]);
    }
    return c;
}

template <typename T, int N>
vector<T, N> lerp(const vector<T, N> & _a, const vector<T, N> & _b, T _t)
{
    vector<T, N> c;
    for (int i = 0; i < N; i++) {
        c[i] = lerp(_a[i], _b[i], _t);
    }
    return c;
}

template <typename T>
T mix(T _a, T _b, T _t) 
{
    return lerp(_a, _b, _t);
}

template <typename T, int N>
vector<T, N> mix(const vector<T, N> & _a, const vector<T, N> & _b, const vector<T, N> & _t)
{
    return lerp(_a, _b, _t);
}

template <typename T, int N>
vector<T, N> mix(const vector<T, N> & _a, const vector<T, N> & _b, T _t)
{
    return lerp(_a, _b, _t);
}


template <typename T>
inline T kronecker(T _i, T _j)
{
    return _i == _j ? (T)1 : (T)0;
}


template <typename T>
inline T max(T _a, T _b) 
{
    return _a > _b ? _a : _b;
}


template <typename T>
inline T max(T _a, T _b, T _c)
{
	return max(max(_a, _b), _c);
}


template <typename T>
inline T max(T _a, T _b, T _c, T _d)
{
	return max(max(_a, _b), max(_c, _d));
}


template <typename T, int N>
vector<T, N> max(const vector<T, N> & _a, const vector<T, N> & _b) 
{
    vector<T, N> c;
    for (int i = 0; i < N; i++) {
        c[i] = max(_a[i], _b[i]);
    }
    return c;
}


template <typename T>
T max(const vector<T, 2> &_a)
{
	return max(_a.x, _a.y);
}


template <typename T>
T max(const vector<T, 3> &_a)
{
	return max(_a.x, _a.y, _a.z);
}


template <typename T>
T max(const vector<T, 4> &_a)
{
	return max(_a.x, _a.y, _a.z, _a.w);
}


template <typename T, int N>
T max(const vector<T, N> &_a)
{
	float s = max(_a.x, _a.y);
	for(int i = 2; i < N; i++)
	{
		s = max(s, _a[i]);
	}
	return s;
}

template <typename T>
inline T min(T _a, T _b) 
{
    return _a < _b ? _a : _b;
}

template <typename T>
inline T min(T _a, T _b, T _c)
{
	return min(min(_a, _b), _c);
}

template <typename T>
inline T min(T _a, T _b, T _c, T _d)
{
	return min(min(_a, _b), min(_c, _d));
}

template <typename T, int N>
vector<T, N> min(const vector<T, N> & _a, const vector<T, N> & _b)
{
    vector<T, N> c;
    for (int i = 0; i < N; i++) {
        c[i] = min(_a[i], _b[i]);
    }
    return c;
}

template <typename T>
T min(const vector<T, 2> &_a)
{
	return min(_a.x, _a.y);
}

template <typename T>
T min(const vector<T, 3> &_a)
{
	return min(_a.x, _a.y, _a.z);
}

template <typename T>
T min(const vector<T, 4> &_a)
{
	return min(_a.x, _a.y, _a.z, _a.w);
}

template <typename T, int N>
T min(const vector<T, N> &_a)
{
	float s = min(_a.x, _a.y);
	for(int i = 2; i < N; i++)
	{
		s = min(s, _a[i]);
	}
	return s;
}

template <typename T, int N>
vector<T, N> normalize(const vector<T, N> & _a) 
{
    return _a / length(_a);
}

template <typename T, int N>
vector<T, N> pow(const vector<T, N> & _a, const vector<T, N> & _b) 
{
    vector<T, N> c;
    for (int i = 0; i < N; i++)
	{
        c[i] = pow(_a[i], _b[i]);
    }
    return c;
}

template <typename T, int N>
vector<T, N> pow(const vector<T, N> & _a, T _k)
{
    vector<T, N> c;
    for (int i = 0; i < N; i++)
	{
        c[i] = pow(_a[i], _k);
    }
    return c;
}

template <typename T, int N>
inline vector<T, N> reflect(const vector<T, N> &_in, const vector<T, N> &_n)
{
	return normalize((T)2 * _n * dot(_n, -_in) + _in);
}

template <typename T, int N>
inline vector<T, N> mirror(const vector<T, N> &_in, const vector<T, N> &_n)
{
	return reflect(-_in, _n);
}

template <typename T, int N>
inline vector<T, N> project(const vector<T, N> &_v, const vector<T, N> &_n)
{
	return dot(_v, _n) * _n;
}

template <typename T, int N>
inline vector<T, N> orthoproject(const vector<T, N> &_v, const vector<T, N> &_n)
{
	return _v - project(_v, _n);
}

inline float radians(float _x) 
{
    return _x * 0.01745329251994329576923690768489f;
}

template <typename T>
inline T saturate(T _x)
{
    return clamp(_x, (T)0, (T)1);
}

template <typename T, int N>
vector<T, N> saturate(vector<T, N> _x)
{
	vector<T, N> v;
	for(int i = 0; i < N; i++)
	{
		v[i] = saturate(_x[i]);
	}
	return v;
}

/******************************************************************************/


template <typename T, int N> struct __vector_base {
    inline operator const T *() const {
        return (const T *) this;
    }

    inline operator T *() {
        return (T *) this;
    }

	template<typename S>
	operator vector<S, N>()
	{
		vector<S, N> v;
		vector<T, N> w = *static_cast<vector<T, N> *>(this);
		for(int i = 0; i < N; i++)
		{
			v[i] = static_cast<S>(w[i]);
		}

		return v;
	}

 //   T length()
	//{
	//	return sqrt(dot((vector<T, N>)(*this), (vector<T, N>)(*this)));
	//}

 //   T length_sqr()
	//{ 
	//	return dot((vector<T, N>)(*this), (vector<T, N>)(*this));
	//}

 //   void normalize()
	//{
	//	(vector<T, N>)(*this) /= this->length();
	//}

 //   vector<T, N> normalized()
	//{
	//	return (vector<T, N>)(*this) / this->length();
	//}
};

template <typename T>
struct vector<T, 2> : __vector_base<T, 2>
{
    T x, y;

    vector<T, 2>()                                                 
		: x((T)0),  y((T)0)  
	{
	}

    vector<T, 2>(T _k)                                             
		: x(_k),    y(_k)    
	{
	}

    vector<T, 2>(T _x, T _y)                                       
		: x(_x),    y(_y)    
	{
	}

    vector<T, 2>(const vector<T, 3> & _a)                          
		: x(_a.x),  y(_a.y)  
	{
	}

    vector<T, 2>(const vector<T, 4> & _a)                          
		: x(_a.x),  y(_a.y)  
	{
	}

    vector<T, 2>(const T * _a)                                     
		: x(_a[0]), y(_a[1]) 
	{
	}

    __READ_SWIZZLE_VEC2 // glsl_def.h

//    T length() 
//    {
//        return sqrt(dot((*this), (*this)));
//    }

//    void normalize()
//    {
//        (*this) /= length<T, 2>((*this));
//    }

//    vector<T, 2> normalized() 
//    {
//        return vector<T, 2>((*this) / length((*this)));
//    }
};

template <typename T>
struct vector<T, 3> : __vector_base<T, 3>
{
#ifdef RGBA_SWIZZLE
    union
	{
		T x, r;
	};

    union
	{
		T y, g;
	};

    union
	{ 
		T z, b;
	};
#else
    T x, y, z;
#endif
    vector<T, 3>()                                                 
		: x((T)0),  y((T)0),  z((T)0)  
	{
	}

    vector<T, 3>(T _k)                                             
		: x(_k),    y(_k),    z(_k)    
	{
	}

    vector<T, 3>(T _x, T _y)                                       
		: x(_x),    y(_y),    z((T)0)  
	{
	}

    vector<T, 3>(T _x, T _y, T _z)                                 
		: x(_x),    y(_y),    z(_z)    
	{
	}

    explicit vector<T, 3>(const vector<T, 2> & _a)                          
		: x(_a.x),  y(_a.y),  z((T)0)  
	{
	}

    vector<T, 3>(const vector<T, 2> & _a, T _z)                    
		: x(_a.x),  y(_a.y),  z(_z)    
	{
	}

    vector<T, 3>(T _x, const vector<T, 2> & _a)                    
		: x(_x),    y(_a.x),  z(_a.y)  
	{
	}

    vector<T, 3>(const vector<T, 4> & _a)                          
		: x(_a.x),  y(_a.y),  z(_a.z)  
	{
	}

    vector<T, 3>(const T * _a)                                     
		: x(_a[0]), y(_a[1]), z(_a[2]) 
	{
	}

    __READ_SWIZZLE_VEC3 // glsl_def.h

//    T length() 
//    {
//        return;
//    }

//    void normalize()
//    {
//        (*this) /= length<T, 3>((*this));
//    }

//    vector<T, 3> normalized()
//    {
//        return vector<T, 3>((*this) / length((*this)));
//    }
};

template <typename T>
struct vector<T, 4> : __vector_base<T, 4>
{
#ifdef RGBA_SWIZZLE
    union
	{
		T x, r;
	};

    union
	{ 
		T y, g;
	};

    union
	{
		T z, b;
	};

    union
	{
		T w, a;
	};
#else
    T x, y, z, w;
#endif
    vector<T, 4>()                                                 
		: x((T)0),  y((T)0),  z((T)0),  w((T)0) 
	{
	}

    vector<T, 4>(T _k)                                            
		: x(_k),    y(_k),    z(_k),    w(_k)    
	{
	}

    vector<T, 4>(T _x, T _y)                                       
		: x(_x),    y(_y),    z((T)0),  w((T)0)  
	{
	}

    vector<T, 4>(T _x, T _y, T _z)                                 
		: x(_x),    y(_y),    z(_z),    w((T)0)  
	{
	}

    vector<T, 4>(T _x, T _y, T _z, T _w)                           
		: x(_x),    y(_y),    z(_z),    w(_w)    
	{
	}

    vector<T, 4>(const vector<T, 2> & _a)                          
		: x(_a.x),  y(_a.y),  z((T)0),  w((T)0)  
	{
	}

    vector<T, 4>(const vector<T, 2> & _a, T _z)                    
		: x(_a.x),  y(_a.y),  z(_z),    w((T)0)  
	{
	}

    explicit vector<T, 4>(T _x, const vector<T, 2> & _a)                    
		: x(_x),    y(_a.x),  z(_a.y),  w((T)0)  
	{
	}

    vector<T, 4>(const vector<T, 2> & _a, T _z, T _w)              
		: x(_a.x),  y(_a.y),  z(_z),    w(_w)    
	{
	}

    vector<T, 4>(T _x, const vector<T, 2> & _a, T _w)              
		: x(_x),    y(_a.x),  z(_a.y),  w(_w)    
	{
	}

    vector<T, 4>(T _x, T _y, const vector<T, 2> & _a)              
		: x(_x),    y(_y),    z(_a.x),  w(_a.y)  
	{
	}

    vector<T, 4>(const vector<T, 2> & _a, const vector<T, 2> & _b) 
		: x(_a.x),  y(_a.y),  z(_b.x),  w(_b.y)  
	{
	}

    vector<T, 4>(const vector<T, 3> & _a)                          
		: x(_a.x),  y(_a.y),  z(_a.z),  w((T)0)  
	{
	}

    vector<T, 4>(const vector<T, 3> & _a, T _w)                    
		: x(_a.x),  y(_a.y),  z(_a.z),  w(_w)    
	{
	}

    explicit vector<T, 4>(T _x, const vector<T, 3> & _a)                    
		: x(_x),    y(_a.x),  z(_a.y),  w(_a.z)  
	{
	}

    vector<T, 4>(const T * _a)                                     
		: x(_a[0]), y(_a[1]), z(_a[2]), w(_a[3]) 
	{
	}

    __READ_SWIZZLE_VEC4 // glsl_def.h

 //   T length()
	//{
 //       return length<T, 4>((*this));
 //   }

 //   void normalize()
	//{
 //       (*this) /= length<T, 4>((*this));
 //   }

 //   vector<T, 4> normalized() 
	//{
 //       return vector<T, 4>((*this) / length((*this)));
 //   }
};

/******************************************************************************/
/*                                                                            */
/******************************************************************************/

template <typename T, int M, int N>
struct matrix;

//template <typename T>
//struct quaternion : vector<T, 4> 
//{
//    quaternion()
//		: vector<T, 4>((T)1, vector<T, 3>((T)0)) 
//	{
//	}
//
//    quaternion(vector<T, 3> _axis, T _angle)
//		: vector<T, 4>(cos(_angle), sin(_angle) * normalize(_axis)) 
//	{
//	}
//
//    quaternion conjugate() 
//	{
//		y = -y;
//		z = -z;
//		w = -w;
//	}
//};

template <typename T, int M, int N>
bool operator==(const matrix<T, M, N> & _a, const matrix<T, M, N> & _b) 
{
    for (int i = 0; i < M; i++) 
	{
        for (int j = 0; j < N; j++) 
		{
            if (_a[i][j] != _b[i][j])
			{
                return false;
            }
        }
    }

    return true;
}

template <typename T, int M, int N>
bool operator!=(const matrix<T, M, N> & _a, const matrix<T, M, N> & _b)
{
    for (int i = 0; i < M; i++)
	{
        for (int j = 0; j < N; j++) 
		{
            if (_a[i][j] != _b[i][j])
			{
                return true;
            }
        }
    }

    return false;
}

template <typename T, int M, int N>
matrix<T, M, N> operator+(const matrix<T, M, N> & _a, const matrix<T, M, N> & _b)
{
    matrix<T, M, N> c;
    for(int i = 0; i < M; i++)
	{
        for(int j = 0; j < N; j++) 
		{
            c[i][j] = _a[i][j] + _b[i][j];
        }
    }
    return c;
}

template <typename T, int M, int N>
matrix<T, M, N>& operator+=(matrix<T, M, N> & _a, const matrix<T, M, N> & _b)
{
    for(int i = 0; i < M; i++)
	{
        for(int j = 0; j < N; j++)
		{
            _a[i][j] += _b[i][j];
        }
    }
    return _a;
}

template <typename T, int M, int N>
matrix<T, M, N> operator-(const matrix<T, M, N> & _a, const matrix<T, M, N> & _b)
{
    matrix<T, M, N> c;
    for (int i = 0; i < M; i++)
	{
        for (int j = 0; j < N; j++) 
		{
            c[i][j] = _a[i][j] - _b[i][j];
        }
    }
    return c;
}

template <typename T, int M, int N>
matrix<T, M, N>& operator-=(matrix<T, M, N> & _a, const matrix<T, M, N> & _b)
{
    for (int i = 0; i < M; i++)
	{
        for (int j = 0; j < N; j++)
		{
            _a[i][j] -= _b[i][j];
        }
    }
    return _a;
}

/*
template <typename T, int M, int N>
matrix<T, M, N> operator*(const matrix<T, M, N> & _a, const matrix<T, M, N> & _b)
{
    matrix<T, M, N> c;
    for (int i = 0; i < M; i++)
	{
        for (int j = 0; j < N; j++)
		{
            c[i][j] = _a[i][j] * _b[i][j];
        }
    }
    return c;
}*/

template <typename T, int M, int N, int O>
matrix<T, M, N> operator*(const matrix<T, M, O> & _a, const matrix<T, O, N> & _b) 
{
    matrix<T, M, N> c;
    for(int i = 0; i < M; i++)
	{
        for(int j = 0; j < N; j++)
		{
            c[i][j] = (T)0;
            for(int k = 0; k < O; k++)
			{
                c[i][j] += _a[i][k] * _b[k][j];
            }
        }
    }
    return c;
}

template <typename T, int M>
matrix<T, M, M>& operator*=(matrix<T, M, M> & _a, const matrix<T, M, M> & _b)
{
    matrix<T, M, M> c;
    for(int i = 0; i < M; i++)
	{
        for(int j = 0; j < M; j++)
		{
            c[i][j] = (T)0;
            for(int k = 0; k < M; k++) 
			{
                c[i][j] += _a[i][k] * _b[k][j];
            }
        }
    }
    for(int i = 0; i < M; i++)
	{
        for(int j = 0; j < M; j++)
		{
            _a[i][j] = c[i][j];
        }
    }
    return _a;
}

template <typename T, int M, int N>
matrix<T, M, N> operator*(const matrix<T, M, N> & _a, T _k) 
{
    matrix<T, M, N> c;
    for (int i = 0; i < M; i++)
	{
        for (int j = 0; j < N; j++)
		{
            c[i][j] = _a[i][j] * _k;
        }
    }
    return c;
}

template <typename T, int M, int N>
matrix<T, M, N> operator*(T _k, const matrix<T, M, N> & _b) 
{
    matrix<T, M, N> c;
    for (int i = 0; i < M; i++)
	{
        for (int j = 0; j < N; j++)
		{
            c[i][j] = _k * _b[i][j];
        }
    }
    return c;
}

template <typename T, int M, int N>
matrix<T, M, N>& operator*=(matrix<T, M, N> & _a, T _k)
{
    for(int i = 0; i < M; i++)
	{
        for(int j = 0; j < N; j++)
		{
            _a[i][j] *= _k;
        }
    }
    return _a;
}

template <typename T, int M, int N>
vector<T, M> operator*(const matrix<T, M, N> & _a, const vector<T, N> & _b)
{
    vector<T, M> v;
    for(int i = 0; i < M; i++)
	{
        v[i] = (T)0;
        for(int j = 0; j < N; j++)
		{
            v[i] += _a[i][j] * _b[j];
        }
    }
    return v;
}

template <typename T, int M, int N>
vector<T, N> operator*(const vector<T, M> & _a, const matrix<T, M, N> & _b)
{
    vector<T, N> v;
    for(int i = 0; i < N; i++)
	{
        v[i] = (T)0;
        for(int j = 0; j < M; j++)
		{
            v[i] += _a[j] * _b[j][i];
        }
    }
    return v;
}

/******************************************************************************/

template <typename T, int M, int N>
struct __matrix_element 
{
    matrix<T, M, N> & m;
    int i;
    int j;

    inline __matrix_element(matrix<T, M, N> & _m, int _i, int _j)
		: m(_m), i(_i), j(_j) 
	{
    }

    inline __matrix_element & operator=(const T & _t)
	{
        ((T *) &m)[i + M * j] = _t;
        return *this;
    }

    inline operator const T &() const
	{
        return ((const T *) &m)[i + M * j];
    }

    inline operator T &()
	{
        return ((T *) &m)[i + M * j];
    }

};

/******************************************************************************/

template <typename T, int M, int N>
struct __matrix_row
{
    matrix<T, M, N> & m;
    int i;

    inline __matrix_row(matrix<T, M, N> & _m, int _i) : m(_m), i(_i)
	{
    }

    inline const __matrix_element<T, M, N> operator[](int _j) const 
	{
        return __matrix_element<T, M, N>(m, i, _j);
    }

    inline __matrix_element<T, M, N> operator[](int _j)
	{
        return __matrix_element<T, M, N>(m, i, _j);
    }

    inline __matrix_row & operator=(const vector<T, M> & _v)
	{
        for (int j = 0; j < N; j++)
		{
            m[i][j] = _v[j];
        }
        return *this;
    }

};

template <typename T, int M, int N>
bool operator==(const __matrix_row<T, M, N> & _a, const vector<T, N> & _v)
{
    for (int j = 0; j < N; j++)
	{
        if (_a[j] != _v[j])
		{
            return false;
        }
    }

    return true;
}

template <typename T, int M, int N>
bool operator!=(const __matrix_row<T, M, N> & _a, const vector<T, N> & _v)
{
    for (int i = 0; i < N; i++)
	{
        if (_a[i] != _v[i])
		{
            return true;
        }
    }

    return false;
}

template <typename T, int M, int N>
bool operator==(const vector<T, N> & _v, const __matrix_row<T, M, N> & _a)
{
    for (int j = 0; j < N; j++)
	{
        if (_v[j] != _a[j])
		{
            return false;
        }
    }

    return true;
}

template <typename T, int M, int N>
bool operator!=(const vector<T, N> & _v, const __matrix_row<T, M, N> & _a)
{
    for (int i = 0; i < N; i++)
	{
        if (_v[i] != _a[i])
		{
            return true;
        }
    }

    return false;
}

/******************************************************************************/

template <typename T, int M, int N>
struct __matrix_base 
{
    inline const __matrix_row<T, M, N> operator[](int _i) const
	{
        return __matrix_row<T, M, N>(*(matrix<T, M, N> *) this, _i);
    }

    inline __matrix_row<T, M, N> operator[](int _i)
	{
        return __matrix_row<T, M, N>(*(matrix<T, M, N> *) this, _i);
    }

    inline operator const T *() const
	{
        return (const T *) this;
    }

    inline operator T *() const
	{
        return (T *) this;
    }
};

/******************************************************************************/

template <typename T>
struct matrix<T, 2, 2> : __matrix_base<T, 2, 2>
{
    T __00, __10, __01, __11;

    matrix()
	{
    }

    matrix(T _k) 
		: __00(_k), __10(_k)
		, __01(_k), __11(_k)
	{
    }

    matrix(T _00, T _01, T _10, T _11)
		: __00(_00), __10(_10)
		, __01(_01), __11(_11)
	{
    }

	void identity()
	{
		__10 = __01 = (T)0;
		__00 = __11 = (T)1;
	}
};

/******************************************************************************/

template <typename T>
struct matrix<T, 2, 3> : __matrix_base<T, 2, 3>
{
    T __00, __10;
    T __01, __11;
    T __02, __12;

    matrix() 
	{
    }

    matrix(T _k)
		: __00(_k), __10(_k)
		, __01(_k), __11(_k)
		, __02(_k), __12(_k)
	{
    }

    matrix(T _00, T _01, T _02, T _10, T _11, T _12)
		: __00(_00), __10(_10)
		, __01(_01), __11(_11)
		, __02(_02), __12(_12) 
	{
    }

	void identity()
	{
		__10 = __01 = __02 = __12 = (T)0;
		__00 = __11 = (T)1;
	}
};

/******************************************************************************/

template <typename T>
struct matrix<T, 3, 2> : __matrix_base<T, 3, 2>
{
    T __00, __10, __20;
    T __01, __11, __21;

    matrix() {
    }

    matrix(T _k)
		: __00(_k), __10(_k), __20(_k)
		, __01(_k), __11(_k), __21(_k)
	{
    }

    matrix(T _00, T _01, T _10, T _11, T _20, T _21)
		: __00(_00), __10(_10), __20(_20)
		, __01(_01), __11(_11), __21(_21)
	{
    }

	void identity()
	{
		__10 = __01 = __20 = __21 = (T)0;
		__00 = __11 = (T)1;
	}
};

/******************************************************************************/

template <typename T>
struct matrix<T, 3, 3> : __matrix_base<T, 3, 3>
{
    T __00, __10, __20;
    T __01, __11, __21;
    T __02, __12, __22;

    matrix()
	{
    }

    matrix(T _k)
		: __00(_k), __10(_k), __20(_k)
		, __01(_k), __11(_k), __21(_k)
		, __02(_k), __12(_k), __22(_k)
	{
    }

    matrix(T _00, T _01, T _02, T _10, T _11, T _12, T _20, T _21, T _22)
		: __00(_00), __10(_10), __20(_20)
		, __01(_01), __11(_11), __21(_21)
		, __02(_02), __12(_12), __22(_22)
	{
    }

	matrix(const vector<T, 3> &_v0, const vector<T, 3> &_v1, const vector<T, 3> &_v2)
		: __00(_v0[0]), __10(_v0[1]), __20(_v0[2])
		, __01(_v1[0]), __11(_v1[1]), __21(_v1[2])
		, __02(_v2[0]), __12(_v2[1]), __22(_v2[2])
	{
	}

	void identity()
	{
		__10 = __20 = (T)0;
		__01 = __21 = (T)0;
		__02 = __12 = (T)0;
		__00 = __11 = __22 = (T)1;
	}
};

/******************************************************************************/

template <typename T>
struct matrix<T, 4, 4> : __matrix_base<T, 4, 4>
{
    T __00, __10, __20, __30;
    T __01, __11, __21, __31;
    T __02, __12, __22, __32;
    T __03, __13, __23, __33;

    matrix()
	{
    }

    matrix(T _k)
		: __00(_k), __10(_k), __20(_k), __30(_k)
		, __01(_k), __11(_k), __21(_k), __31(_k)
		, __02(_k), __12(_k), __22(_k), __32(_k)
		, __03(_k), __13(_k), __23(_k), __33(_k)
	{
    }

    matrix(T _00, T _01, T _02, T _03, T _10, T _11, T _12, T _13, T _20, T _21, T _22, T _23, T _30, T _31, T _32, T _33)
		: __00(_00), __10(_10), __20(_20), __30(_30)
		, __01(_01), __11(_11), __21(_21), __31(_31)
		, __02(_02), __12(_12), __22(_22), __32(_32)
		, __03(_03), __13(_13), __23(_23), __33(_33)
	{
    }

	matrix(const vector<T, 4> &_v0, const vector<T, 4> &_v1, const vector<T, 4> &_v2, const vector<T, 4> &_v3)
		: __00(_v0[0]), __10(_v0[1]), __20(_v0[2]), __30(_v0[3])
		, __01(_v1[0]), __11(_v1[1]), __21(_v1[2]), __31(_v1[3])
		, __02(_v2[0]), __12(_v2[1]), __22(_v2[2]), __32(_v2[3])
		, __03(_v3[0]), __13(_v3[1]), __23(_v3[2]), __33(_v3[3])
	{
	}

    operator matrix<T, 3, 3>() const
	{
        return matrix<T, 3, 3>(__00, __01, __02, __10, __11, __12, __20, __21, __22);
    }

	void identity()
	{
		__10 = __20 = __30 = (T)0;
		__01 = __21 = __31 = (T)0;
		__02 = __12 = __32 = (T)0;
		__03 = __13 = __23 = (T)0;
		__00 = __11 = __22 = __33 = (T)1;
	}

	//D3DXMATRIX toD3DXMATRIX()
	//{
	//	return D3DXMATRIX(__00, __01, __02, __03, __10, __11, __12, __13, __20, __21, __22, __23, __30, __31, __32, __33);
	//}
};

typedef unsigned int uint;
typedef uint idx;

typedef vector<float, 1> float1;
typedef vector<float, 2> float2;
typedef vector<float, 3> float3;
typedef vector<float, 4> float4;

typedef vector<int, 2> int2;
typedef vector<int, 3> int3;
typedef vector<int, 4> int4;

typedef vector<uint, 2> uint2;
typedef vector<uint, 3> uint3;
typedef vector<uint, 4> uint4;

typedef vector<idx, 2> idx2;
typedef vector<idx, 3> idx3;
typedef vector<idx, 4> idx4;

typedef matrix<float, 2, 2> float2x2;
typedef matrix<float, 2, 3> float2x3;
typedef matrix<float, 2, 4> float2x4;

typedef matrix<float, 3, 2> float3x2;
typedef matrix<float, 3, 3> float3x3;
typedef matrix<float, 3, 4> float3x4;

typedef matrix<float, 4, 2> float4x2;
typedef matrix<float, 4, 3> float4x3;
typedef matrix<float, 4, 4> float4x4;

typedef vector<float, 2> vec2;
typedef vector<float, 3> vec3;
typedef vector<float, 4> vec4;

typedef matrix<float, 2, 2> mat2;
typedef matrix<float, 3, 3> mat3;
typedef matrix<float, 4, 4> mat4;

#undef __READ_SWIZZLE2
#undef __READ_SWIZZLE3
#undef __READ_SWIZZLE4


/******************************************************************************/
/*                                                                            */
/******************************************************************************/

template <typename T>
vector<T, 3> operator*(const matrix<T, 4, 4> &_a, const vector<T, 3> &_b)
{
	vector<T, 3> v;
	for(int i = 0; i < 3; i++)
	{
		v[i] = (T)0;
		for(int j = 0; j < 3; j++)
		{
			v[i] += _a[i][j] * _b[j];
		}
	}
	return v;
}

template <typename T>
T determinant(const matrix<T, 2, 2> & _a)
{
    return _a.__00 * _a.__11 - _a.__01 * _a.__10;
}

template <typename T>
T determinant(const matrix<T, 3, 3> & _a)
{
    return
        _a.__11 * (_a.__00 * _a.__22 - _a.__20 * _a.__02) +
        _a.__12 * (_a.__01 * _a.__20 - _a.__21 * _a.__00) +
        _a.__10 * (_a.__02 * _a.__21 - _a.__22 * _a.__00);
}

template <typename T>
T determinant(const matrix<T, 4, 4> & _a)
{
    return
        _a.__00 * ((_a.__22 * _a.__33 * _a.__11 + _a.__32 * _a.__13 * _a.__21 + _a.__12 * _a.__23 * _a.__31) -
                   (_a.__32 * _a.__23 * _a.__11 + _a.__12 * _a.__33 * _a.__21 + _a.__22 * _a.__13 * _a.__31)) +
        _a.__10 * ((_a.__32 * _a.__23 * _a.__01 + _a.__02 * _a.__33 * _a.__21 + _a.__22 * _a.__03 * _a.__31) -
                   (_a.__22 * _a.__33 * _a.__01 + _a.__32 * _a.__03 * _a.__21 + _a.__02 * _a.__23 * _a.__31)) +
        _a.__20 * ((_a.__12 * _a.__33 * _a.__01 + _a.__32 * _a.__03 * _a.__11 + _a.__02 * _a.__13 * _a.__31) -
                   (_a.__32 * _a.__13 * _a.__01 + _a.__02 * _a.__33 * _a.__11 + _a.__12 * _a.__03 * _a.__31)) +
        _a.__30 * ((_a.__22 * _a.__13 * _a.__01 + _a.__02 * _a.__23 * _a.__11 + _a.__12 * _a.__03 * _a.__21) -
                   (_a.__12 * _a.__23 * _a.__01 + _a.__22 * _a.__03 * _a.__11 + _a.__02 * _a.__13 * _a.__21));
}

template <typename T, int M, int N, int O>
matrix<T, M, N> mul(const matrix<T, M, O> & _a, const matrix<T, O, N> & _b)
{
    matrix<T, M, N> c;
    for (int i = 0; i < M; i++)
	{
        for (int j = 0; j < N; j++)
		{
            c[i][j] = (T) 0;
            for (int k = 0; k < O; k++)
			{
                c[i][j] += _a[i][k] * _b[k][j];
            }
        }
    }
    return c;
}

template <typename T, int M, int N>
vector<T, N> mul(const vector<T, M> & _a, const matrix<T, M, N> & _b)
{
    vector<T, N> c;
    for (int j = 0; j < N; j++)
	{
        c[j] = (T) 0;
        for (int i = 0; i < M; i++)
		{
            c[j] += _a[i] * _b[i][j];
        }
    }
    return c;
}

template <typename T, int M, int N>
vector<T, M> mul(const matrix<T, M, N> & _a, const vector<T, N> & _b)
{
    vector<T, N> c;
    for (int i = 0; i < M; i++)
	{
        c[i] = (T) 0;
        for (int j = 0; j < N; j++)
		{
            c[i] += _a[i][j] * _b[j];
        }
    }
    return c;
}

template <typename T, int M, int N>
matrix<T, N, M> transpose(const matrix<T, M, N> & _a)
{
    matrix<T, N, M> b;
    for (int i = 0; i < M; i++)
	{
        for (int j = 0; j < N; j++)
		{
            b[j][i] = _a[i][j];
        }
    }
    return b;
}

template <typename T>
matrix<T, 3, 3> transpose(const matrix<T, 3, 3> & _a)
{
    matrix<T, 3, 3> b;
    b.__00 = _a.__00;
    b.__10 = _a.__01;
    b.__20 = _a.__02;
    b.__01 = _a.__10;
    b.__11 = _a.__11;
    b.__21 = _a.__12;
    b.__02 = _a.__20;
    b.__12 = _a.__21;
    b.__22 = _a.__22;
    return b;
}

template <typename T, int M, int N>
const matrix<T, N, M> adjoint(const matrix<T, M, N> & _a)
{
    matrix<T, N, M> b;
    for (int i = 0; i < M; i++)
	{
        for (int j = 0; j < N; j++)
		{
            int s = 1 - 2 * ((i ^ j) & 1);
            b[j][i] = (T)s * cofactor(_a, i, j);
        }
    }
    return b;
}

template <typename T, int M, int N>
T cofactor(const matrix<T, M, N> & _a, int _i, int _j)
{
    matrix<T, M - 1, N - 1> b;

    for (int jj = 0; jj < _j; jj++)
	{
        for (int ii = 0; ii < _i; ii++)
		{
            b[ii][jj] = _a[ii][jj];
        }
    }

    for (int jj = _j + 1; jj < N; jj++)
	{
        for (int ii = 0; ii < _i; ii++)
		{
            b[ii][jj - 1] = _a[ii][jj];
        }
    }

    for (int jj = 0; jj < _j; jj++)
	{
        for (int ii = _i + 1; ii < M; ii++)
		{
            b[ii - 1][jj] = _a[ii][jj];
        }
    }

    for (int jj = _j + 1; jj < N; jj++)
	{
        for (int ii = _i + 1; ii < M; ii++)
		{
            b[ii - 1][jj - 1] = _a[ii][jj];
        }
    }

    return determinant(b);
}

template <typename T>
T cofactor(const matrix<T, 2, 2> & _a, int _i, int _j) 
{
    return _a[1 - _i][1 - _j];
}

template <typename T>
matrix<T, 4, 4> frustum(T _x0, T _x1, T _y0, T _y1, T _z0, T _z1)
{
    return matrix<T, 4, 4>(
          (T)2 * _z0 / (_x1 - _x0),                      (T)0,                     (T)0, (T)0,
                              (T)0,  (T)2 * _z0 / (_y1 - _y0),                     (T)0, (T)0,
         (_x0 + _x1) / (_x0 - _x1), (_y0 + _y1) / (_y0 - _y1),        _z1 / (_z1 - _z0), (T)1,
                              (T)0,                      (T)0, -_z1 * _z0 / (_z1 - _z0), (T)0
    );
}

template <typename T, int M, int N>
const matrix<T, M, N> ident()
{
    matrix<T, M, N> a;
    for (int i = 0; i < M; i++)
	{
        for (int j = 0; j < N; j++) 
		{
            a[i][j] = kronecker((T)i, (T)j);
        }
    }
    return a;
}

template <int N>
const matrix<float, N, N> ident()
{
	return ident<float, N, N>();
}


template <typename T>
inline const matrix<T, 4, 4> invert(const matrix<T, 4, 4> & _a)
{
    T _zzww = _a[2][2] * _a[3][3];
    T _wzzw = _a[3][2] * _a[2][3];
    T _yzww = _a[1][2] * _a[3][3];
    T _wzyw = _a[3][2] * _a[1][3];
    T _yzzw = _a[1][2] * _a[2][3];
    T _zzyw = _a[2][2] * _a[1][3];
    T _xzww = _a[0][2] * _a[3][3];
    T _wzxw = _a[3][2] * _a[0][3];
    T _xzzw = _a[0][2] * _a[2][3];
    T _zzxw = _a[2][2] * _a[0][3];
    T _xzyw = _a[0][2] * _a[1][3];
    T _yzxw = _a[1][2] * _a[0][3];

    T _zxwy = _a[2][0] * _a[3][1];
    T _wxzy = _a[3][0] * _a[2][1];
    T _yxwy = _a[1][0] * _a[3][1];
    T _wxyy = _a[3][0] * _a[1][1];
    T _yxzy = _a[1][0] * _a[2][1];
    T _zxyy = _a[2][0] * _a[1][1];
    T _xxwy = _a[0][0] * _a[3][1];
    T _wxxy = _a[3][0] * _a[0][1];
    T _xxzy = _a[0][0] * _a[2][1];
    T _zxxy = _a[2][0] * _a[0][1];
    T _xxyy = _a[0][0] * _a[1][1];
    T _yxxy = _a[1][0] * _a[0][1];

    matrix<T, 4, 4> b;

    b[0][0] = ((_zzww * _a[1][1] + _wzyw * _a[2][1] + _yzzw * _a[3][1]) - (_wzzw * _a[1][1] + _yzww * _a[2][1] + _zzyw * _a[3][1]));
    b[0][1] = ((_wzzw * _a[0][1] + _xzww * _a[2][1] + _zzxw * _a[3][1]) - (_zzww * _a[0][1] + _wzxw * _a[2][1] + _xzzw * _a[3][1]));
    b[0][2] = ((_yzww * _a[0][1] + _wzxw * _a[1][1] + _xzyw * _a[3][1]) - (_wzyw * _a[0][1] + _xzww * _a[1][1] + _yzxw * _a[3][1]));
    b[0][3] = ((_zzyw * _a[0][1] + _xzzw * _a[1][1] + _yzxw * _a[2][1]) - (_yzzw * _a[0][1] + _zzxw * _a[1][1] + _xzyw * _a[2][1]));
    b[1][0] = ((_wzzw * _a[1][0] + _yzww * _a[2][0] + _zzyw * _a[3][0]) - (_zzww * _a[1][0] + _wzyw * _a[2][0] + _yzzw * _a[3][0]));
    b[1][1] = ((_zzww * _a[0][0] + _wzxw * _a[2][0] + _xzzw * _a[3][0]) - (_wzzw * _a[0][0] + _xzww * _a[2][0] + _zzxw * _a[3][0]));
    b[1][2] = ((_wzyw * _a[0][0] + _xzww * _a[1][0] + _yzxw * _a[3][0]) - (_yzww * _a[0][0] + _wzxw * _a[1][0] + _xzyw * _a[3][0]));
    b[1][3] = ((_yzzw * _a[0][0] + _zzxw * _a[1][0] + _xzyw * _a[2][0]) - (_zzyw * _a[0][0] + _xzzw * _a[1][0] + _yzxw * _a[2][0]));
    b[2][0] = ((_zxwy * _a[1][3] + _wxyy * _a[2][3] + _yxzy * _a[3][3]) - (_wxzy * _a[1][3] + _yxwy * _a[2][3] + _zxyy * _a[3][3]));
    b[2][1] = ((_wxzy * _a[0][3] + _xxwy * _a[2][3] + _zxxy * _a[3][3]) - (_zxwy * _a[0][3] + _wxxy * _a[2][3] + _xxzy * _a[3][3]));
    b[2][2] = ((_yxwy * _a[0][3] + _wxxy * _a[1][3] + _xxyy * _a[3][3]) - (_wxyy * _a[0][3] + _xxwy * _a[1][3] + _yxxy * _a[3][3]));
    b[2][3] = ((_zxyy * _a[0][3] + _xxzy * _a[1][3] + _yxxy * _a[2][3]) - (_yxzy * _a[0][3] + _zxxy * _a[1][3] + _xxyy * _a[2][3]));
    b[3][0] = ((_yxwy * _a[2][2] + _zxyy * _a[3][2] + _wxzy * _a[1][2]) - (_yxzy * _a[3][2] + _zxwy * _a[1][2] + _wxyy * _a[2][2]));
    b[3][1] = ((_xxzy * _a[3][2] + _zxwy * _a[0][2] + _wxxy * _a[2][2]) - (_xxwy * _a[2][2] + _zxxy * _a[3][2] + _wxzy * _a[0][2]));
    b[3][2] = ((_xxwy * _a[1][2] + _yxxy * _a[3][2] + _wxyy * _a[0][2]) - (_xxyy * _a[3][2] + _yxwy * _a[0][2] + _wxxy * _a[1][2]));
    b[3][3] = ((_xxyy * _a[2][2] + _yxzy * _a[0][2] + _zxxy * _a[1][2]) - (_xxzy * _a[1][2] + _yxxy * _a[2][2] + _zxyy * _a[0][2]));

    T det = _a[0][0] * b[0][0] + _a[1][0] * b[0][1] + _a[2][0] * b[0][2] + _a[3][0] * b[0][3];

    b[0][0] /= det;
    b[0][1] /= det;
    b[0][2] /= det;
    b[0][3] /= det;
    b[1][0] /= det;
    b[1][1] /= det;
    b[1][2] /= det;
    b[1][3] /= det;
    b[2][0] /= det;
    b[2][1] /= det;
    b[2][2] /= det;
    b[2][3] /= det;
    b[3][0] /= det;
    b[3][1] /= det;
    b[3][2] /= det;
    b[3][3] /= det;

    return b;
}

template <typename T, int N>
inline const matrix<T, N, N> invert(const matrix<T, N, N> & _a)
{
    return ((T)1 / determinant(_a)) * adjoint(_a);
}

template <typename T>
matrix<T, 4, 4> perspective(T _fovy, T _aspect, T _z0, T _z1)
{
    T y1 = _z0 * tan(_fovy / (T)2);
    T y0 = -y1;
    T x1 = _aspect * y1;
    T x0 = -x1;
    return frustum<T>(x0, x1, y0, y1, _z0, _z1);
}

template <typename T, int M, int N>
matrix<T, M, N> rotation_x(T _angle)
{
    T ca = cos(_angle);
    T sa = sin(_angle);

    matrix<T, M, N> a = ident<T, M, N>();
    a[1][1] = +ca;
    a[1][2] = +sa;
    a[2][1] = -sa;
    a[2][2] = +ca;
    return a;
}

template <typename T>
matrix<T, 4, 4> rotation_x(T _angle)
{
	return rotation_x<T, 4, 4>(_angle);
}

template <typename T, int M, int N>
matrix<T, M, N> rotation_y(T _angle)
{
    T ca = cos(_angle);
    T sa = sin(_angle);

    matrix<T, M, N> a = ident<T, M, N>();
    a[0][0] = +ca;
    a[0][2] = -sa;
    a[2][0] = +sa;
    a[2][2] = +ca;
    return a;
}

template <typename T>
matrix<T, 4, 4> rotation_y(T _angle)
{
	return rotation_y<T, 4, 4>(_angle);
}

template <typename T, int M, int N>
matrix<T, M, N> rotation_z(T _angle)
{
    T ca = cos(_angle);
    T sa = sin(_angle);

    matrix<T, M, N> a = ident<T, M, N>();
    a[0][0] = +ca;
    a[0][1] = +sa;
    a[1][0] = -sa;
    a[1][1] = +ca;
    return a;
}

template <typename T>
matrix<T, 4, 4> rotation_z(T _angle)
{
	return rotation_z<T, 4, 4>(_angle);
}

template <typename T, int M, int N>
matrix<T, M, N> scale(const vector<T, 3> & _s)
{
    matrix<T, M, N> a = ident<T, M, N>();
    for (int i = 0; i < 3; i++)
	{
        a[i][i] = _s[i];
    }
    return a;
}

template <typename T>
matrix<T, 4, 4> scale(const vector<T, 3> &_s)
{
	matrix<T, 4, 4> a = 0.0f;
	a[0][0] = _s.x;
	a[1][1] = _s.y;
	a[2][2] = _s.z;
	a[3][3] = (T)1;
}


template <typename T>
matrix<T, 4, 4> scale(T _s)
{
	matrix<T, 4, 4> a = 0.0f;
	a[0][0] = _s;
	a[1][1] = _s;
	a[2][2] = _s;
	a[3][3] = (T)1;
	return a;
}

template <typename T, int M, int N>
matrix<T, 4, 4> translationCOL(const vector<T, 3> & _t)
{
    matrix<T, M, N> a = ident<T, M, N>();
    for (int j = 0; j < 3; j++)
	{
        a[3][j] = _t[j];
    }
    return a;
}

template <typename T>
matrix<T, 4, 4> translation(const vector<T, 3> & _t)
{
    matrix<T, 4, 4> a = ident<T, 4, 4>();
    for (int j = 0; j < 3; j++)
	{
        a[j][3] = _t[j];
    }
    return a;
}


template <typename T>
matrix <T, 4, 4> rotationYawPitchRoll(T _yaw, T _pitch, T _roll)
{
	matrix<T, 4, 4> a = matrix<T, 4, 4>((T)0);
	a[0][0] =  cos(_roll)  *  cos(_yaw)   + sin(_roll) * sin(_pitch) * sin(_yaw);
	a[0][1] =  sin(_roll)  *  cos(_pitch);
	a[0][2] =  cos(_roll)  * -sin(_yaw)   + sin(_roll) * sin(_pitch) * cos(_yaw);
	a[1][0] = -sin(_roll)  *  cos(_yaw)   + cos(_roll) * sin(_pitch) * sin(_yaw);
	a[1][1] =  cos(_roll)  *  cos(_pitch);
	a[1][2] =  sin(_roll)  *  sin(_yaw)   + cos(_roll) * sin(_pitch) * cos(_yaw);
	a[2][0] =  cos(_pitch) *  sin(_yaw);
	a[2][1] = -sin(_pitch);
	a[2][2] =  cos(_pitch) *  cos(_yaw);
	a[3][3] = (T)1;

	return a;
}

template <typename T>
matrix<T, 4, 4> rotationYawPitchRoll(vector<T, 3> &_ypr)
{
	return rotationYawPitchRoll(_ypr[0], _ypr[1], _ypr[2]);
}

template <typename T>
matrix<T, 4, 4> lookAtLH(vector<T, 3> &_eye, vector<T, 3> &_at, vector<T, 3> &_up)
{
	matrix<T, 4, 4> a;
	vector<T, 3> zaxis = normalize(_at - _eye);
	vector<T, 3> xaxis = normalize(cross(_up, zaxis));
	vector<T, 3> yaxis = cross(zaxis, xaxis);

	for(int i = 0; i < 3; i++)
	{
		a[i][0] = xaxis[i];
		a[i][1] = yaxis[i];
		a[i][2] = zaxis[i];
		a[i][3] = (T)0;
	}

	a[3][0] = -dot(xaxis, _eye);
	a[3][1] = -dot(yaxis, _eye);
	a[3][2] = -dot(zaxis, _eye);
	a[3][3] = (T)1;

	return a;
}

template <typename T>
matrix <T, 4, 4> othoLH(T _width, T _height, T _near, T _far)
{
	return frustum(-_width/(T)2, _width/(T)2, _height/(T)2, -_height/(T)2, _near, _far);
}

template <typename T>
matrix<T, 3, 3> tangentSpaceMatrix(const vector<T, 3> &_n)
{
	vector<T, 3> ny = _n;
	//vector<T, 3> nt = vector<T, 3>(_isect.n.y, _isect.n.z, -_isect.n.x);
	vector<T, 3> nt;
	vector<T, 3> absny = abs(ny);
	float mny = min(absny);
	if(mny == absny.x)
	{
		nt = vector<T, 3>(0.0f, -ny.z, ny.y);
	}
	else if(mny == absny.y)
	{
		nt = vector<T, 3>(-ny.z, 0.0f, ny.x);
	}
	else
	{
		nt = vector<T, 3>(-ny.y, ny.x, 0.0f);
	}

	vector<T, 3> nx = normalize(cross(nt, ny));
	vector<T, 3> nz = cross(nx, ny);

	return matrix<T, 3, 3>(nx, ny, nz);
}


#endif