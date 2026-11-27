#pragma once

#include <windows.h>
#include <strsafe.h>
#include <string>

#define DXERROR
#ifdef DXERROR
	#include "dxerrordefs.h"
	#include <D3D11.h>
	#include <DXGItype.h>

#include <D3Dcompiler.h>
	#include <dxgi.h>
#endif

void errorGeneral(const std::string& _func, const std::string& _msg);
void errorWin(const std::string& _func);
#ifdef DXERROR
void errorDX(const std::string& _func, HRESULT _result);
#endif

#define CFNAME std::string(typeid(*this).name()) + std::string("::") + std::string(__FUNCTION__) + std::string("()")