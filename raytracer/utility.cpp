#include "utility.h"

//template <typename T>
//vector<T, 4> tonemap(vector<T, 4> _c)
//{
//	const vector<T, 4> tm = vector<T, 4>(static_cast<T>(0.2126), static_cast<T>(0.7152), static_cast<T>(0.0722), static_cast<T>(0.0));
//	T l = dot(tm, _c);
//	T nl = l * (1.0f + l * static_cast<T>(g_ilwhite2)) / (static_cast<T>(1.0f) + l);
//	T scale = nl / l;
//
//	return vector<T, 4>(scale * _c.xyz, _c.w);
//}

void setFTZ()
{
	uint current_word = 0;
	int err = _controlfp_s(&current_word, _DN_FLUSH, _MCW_DN);

	if(err)
	{
		errorWin("setFTZ()");
	}
}

void feclear()
{
	std::feclearexcept(FE_ALL_EXCEPT);
}

#define MSG_FEXEPT(x) if(std::fetestexcept(x)) \
					  {\
						  msg.append(#x).append("\n"); \
						  found = true; \
					  }\

void fetest()
{
	std::string msg;
	bool found = false;
	int t = std::fetestexcept(FE_ALL_EXCEPT);
	if(t)
	{
		return;
	}
	MSG_FEXEPT(FE_DIVBYZERO);
//	MSG_FEXEPT(FE_INEXACT);
	MSG_FEXEPT(FE_INVALID);
	MSG_FEXEPT(FE_OVERFLOW);
	MSG_FEXEPT(FE_UNDERFLOW);

	if(!found && !std::fetestexcept(FE_INEXACT))
	{
		msg.append("unknown float error");
	}
	errorGeneral("fetestexept()", msg);
	feclear();
}

#undef MSG_FEXEPT