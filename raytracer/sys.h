#pragma once

#include <algorithm>
#include <chrono>

#include "raytracing\renderer.h"
#include "raytracing\ltrenderer.h"
#include "raytracing\aabbaccelerator.h"
#include "raytracing\ptintegrator.h"
#include "raytracing\bdptintegrator.h"
#include "raytracing\irintegrator.h"
#include "raytracing\ltintegrator.h"
#include "scene.h"
#include "window.h"
#include "input.h"
#include "dxrenderer.h"
#include "filereader.h"

class Sys
{
public:
	Sys();
	bool init();
	void run();	
	LRESULT CALLBACK msgHandler(HWND hwnd, UINT umsg, WPARAM wparam, LPARAM lparam);
private:
	bool createScene(std::shared_ptr<Scene> s, const std::string &path);
	bool createFromFile(std::shared_ptr<Scene> s, const std::string &path);
	void createCamera();
	bool frame();

	std::shared_ptr<Renderer> m_renderer;
	Camera m_cam;
	std::shared_ptr<Img> m_img, m_lightImg;
	std::shared_ptr<Window> m_window;
	std::shared_ptr<Input> m_input;
	std::shared_ptr<DXRenderer> m_dxrenderer;
};

static Sys *appHandle = 0;
