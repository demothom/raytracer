#pragma once

#include <Windows.h>
#include <string>

#include "error.h"
#include "geometry\hlsl.h"

class Window
{
public:
	Window();
	~Window();

	bool init(uint2 ext, bool fullscreen);
	HINSTANCE getInstance();
	HWND getHWND();
	uint2 getPos();
	uint2 getExtent();
	bool isFullscreen();

private:
	std::wstring m_appname;
	WNDCLASSEX m_wc;
	DEVMODE m_settings;
	HINSTANCE m_hinstance;
	HWND m_hwnd;
	uint2 m_pos;
	uint2 m_ext;
	uint2 m_screenRes;
	bool m_fullscreen;
};


LRESULT CALLBACK WndProc(HWND _hwnd, UINT _umsg, WPARAM _wparam, LPARAM _lparam);