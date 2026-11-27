#include "window.h"


Window::Window()
	: m_hwnd(NULL)
	, m_pos(0, 0)
	, m_screenRes(GetSystemMetrics(SM_CXSCREEN), GetSystemMetrics(SM_CYSCREEN))
{
}

bool Window::init(uint2 _ext, bool _fullscreen)
{
	m_ext = _ext;
	m_fullscreen = _fullscreen;
	m_hinstance = GetModuleHandle(NULL);

	m_appname = std::wstring(L"cs_test");

	m_wc.style = CS_HREDRAW | CS_VREDRAW | CS_OWNDC;
	m_wc.lpfnWndProc = WndProc;
	m_wc.cbClsExtra = 0;
	m_wc.cbWndExtra = 0;
	m_wc.hInstance = m_hinstance;
	m_wc.hIcon = LoadIcon(NULL, IDI_WINLOGO);
	m_wc.hIconSm = m_wc.hIcon;
	m_wc.hCursor = LoadCursor(NULL, IDC_ARROW);
	m_wc.hbrBackground = (HBRUSH)GetStockObject(BLACK_BRUSH);
	m_wc.lpszMenuName = NULL;
	m_wc.lpszClassName = m_appname.c_str();
	m_wc.cbSize = sizeof(WNDCLASSEX);
	
	if(!RegisterClassEx(&m_wc))
	{
		errorWin("Window::init() - RegisterClassEx()");
		return false;
	}

	if(m_fullscreen)
	{
		memset(&m_settings, 0, sizeof(m_settings));
		m_settings.dmSize = sizeof(m_settings);
		m_settings.dmPelsWidth = (unsigned long)m_ext.x;
		m_settings.dmPelsHeight = (unsigned long)m_ext.y;
		m_settings.dmBitsPerPel = 32;
		m_settings.dmFields = DM_BITSPERPEL | DM_PELSWIDTH | DM_PELSHEIGHT;

		ChangeDisplaySettings(&m_settings, CDS_FULLSCREEN);
	}
	else
	{
		m_pos = (m_screenRes - m_ext) / 2u;
	}

	RECT rc = {m_pos.x, m_pos.y, m_pos.x + m_ext.x, m_pos.y + m_ext.y};
	AdjustWindowRect(&rc, WS_OVERLAPPEDWINDOW, FALSE);
		
	m_hwnd = CreateWindow(/*WS_EX_APPWINDOW,*/ m_appname.c_str(), m_appname.c_str(),
		//WS_CLIPSIBLINGS | WS_CLIPCHILDREN | WS_POPUP,
		WS_OVERLAPPEDWINDOW,
		rc.left, rc.top, rc.right - rc.left, rc.bottom - rc.top,
		//m_pos.x, m_pos.y, m_ext.x, m_ext.y,
		NULL, NULL, m_hinstance, NULL);

	if(m_hwnd == NULL)
	{
		errorWin("Window::init() - CreateWindowEx()");
		return false;
	}

	ShowWindow(m_hwnd, SW_SHOW);
	SetForegroundWindow(m_hwnd);
	SetFocus(m_hwnd);

	//ShowCursor(false);
	return true;
}


Window::~Window(void)
{
	ShowCursor(true);
	if(m_fullscreen) ChangeDisplaySettings(NULL, 0);
	DestroyWindow(m_hwnd);
	m_hwnd = NULL;

	UnregisterClass(m_appname.c_str(), m_hinstance);
	m_hinstance = NULL;
}


HINSTANCE Window::getInstance()
{
	return m_hinstance;
}

HWND Window::getHWND()
{
	return m_hwnd;
}


uint2 Window::getPos()
{
	return m_pos;
}

uint2 Window::getExtent()
{
	return m_ext;
}

bool Window::isFullscreen()
{
	return m_fullscreen;
}