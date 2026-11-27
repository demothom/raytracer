#include "sys.h"

const std::string g_folder = std::string(g_projDir + "obj/");
const std::string g_filename = std::string("statue.obj");


Sys::Sys()
{
}

bool Sys::init()
{
	float alpha = 0.8f;
	srand((uint)time(NULL));


	m_img = std::make_shared<Img>();
	if(!m_img->init(g_width, g_height))
	{
		return false;
	}

	m_lightImg = std::make_shared<Img>();
	if(!m_lightImg->init(g_width, g_height))
	{
		return false;
	}

	m_window = std::make_shared<Window>();
	if(!m_window->init(m_img->getExtent(), false))
	{
		return false;
	}
	m_input = std::make_shared<Input>();

	std::shared_ptr<Scene> scene = std::make_shared<Scene>();
	if(!scene->init())
	{
		return false;
	}

	createCamera();
#if 0
	createScene(scene, g_filename);
#else
	createFromFile(scene, g_filename);
#endif

	m_dxrenderer = std::make_shared<DXRenderer>();
	if(!m_dxrenderer->init(m_window->getHWND(), m_window->getExtent(), true, false, m_img, m_lightImg))
	{
		return false;
	}

	std::shared_ptr<Accelerator> accel = std::make_shared<AABBAccelerator>(scene);
	accel->build();
#if INTEGRATOR == INTEGRATOR_IR
	std::shared_ptr<Integrator> integrator = std::make_shared<IRIntegrator>();
#elif INTEGRATOR == INTEGRATOR_BDPT
	std::shared_ptr<Integrator> integrator = std::make_shared<BDPTIntegrator>();
#elif INTEGRATOR == INTEGRATOR_LT
	std::shared_ptr<Integrator> integrator = std::make_shared<LTIntegrator>();
#else
	std::shared_ptr<Integrator> integrator = std::make_shared<PTIntegrator>();
#endif
	if(!integrator->init(accel, alpha, m_cam, m_lightImg))
	{
		return false;
	}
#if INTEGRATOR == INTEGRATOR_LT
	m_renderer = std::make_shared<LTRenderer>();
#else
	m_renderer = std::make_shared<Renderer>();
#endif
	if(!m_renderer->init(integrator))
	{
		return false;
	}

	appHandle = this;

	return true;
}

void Sys::run()
{
	feclear();
	std::thread renderthread(&Renderer::render, m_renderer, m_img, m_cam);

	MSG msg;
	bool done;

	ZeroMemory(&msg, sizeof(MSG));

	done = false;
	while(!done)
	{
		if(PeekMessage(&msg, NULL, 0, 0, PM_REMOVE)) {
			TranslateMessage(&msg);
			DispatchMessage(&msg);
		}
		done = (msg.message == WM_QUIT) || !frame();
	}
	m_renderer->quit();
	renderthread.join();
	std::string output_filename = std::string("output.pfm");
	m_img->writeToFile(output_filename);

	m_window.reset();
	//system("start HDRShop.exe output.pfm");
}

LRESULT CALLBACK Sys::msgHandler(HWND _hwnd, UINT _umsg, WPARAM _wparam, LPARAM _lparam)
{
	LRESULT result = 0;

	switch(_umsg) {
	case WM_KEYDOWN:
		m_input->keyDown(static_cast<uint>(_wparam));
		break;
	case WM_KEYUP:
		m_input->keyUp(static_cast<uint>(_wparam));
		break;
	default:
		result = DefWindowProc(_hwnd, _umsg, _wparam, _lparam);
	}

	return result;
}

bool Sys::frame()
{
	static auto lastt = std::chrono::high_resolution_clock::now();
	auto duration = std::chrono::high_resolution_clock::now() - lastt;
	auto millisec = std::chrono::duration_cast<std::chrono::milliseconds>(duration);
	if(millisec > decltype(millisec)(16))
	{
		lastt = std::chrono::high_resolution_clock::now();
		return m_dxrenderer->frame();
	}
	return true;
}


LRESULT CALLBACK WndProc(HWND _hwnd, UINT _umsg, WPARAM _wparam, LPARAM _lparam)
{
	int result = 0;

	switch(_umsg) {
	case WM_DESTROY:
		PostQuitMessage(0);
		break;
	case WM_CLOSE:
		PostQuitMessage(0);
		break;
	default:
		result = appHandle->msgHandler(_hwnd, _umsg, _wparam, _lparam);
	}

	return result;
}



bool Sys::createScene(std::shared_ptr<Scene> _s, const std::string &_path)
{
	float floorY = 0.0f;

#if 0
	Filereader r(g_folder);
	if(!r.read(_path, _s))
	{
		SetCurrentDirectory(g_projDir.c_str());
		if(!r.read(_path, _s))
		{
			return false;
		}
	}

	std::shared_ptr<SceneObjGroup> g = _s->getRoot();
	g->normalize();
	floorY = g->getAABB()->getCenter().y - 0.5f * g->getAABB()->getExtent().y;

	g->transform(rotation_y(0.25f * g_pi));

#endif



	const uint numMaterials = 4;
	std::shared_ptr<Material> m[numMaterials];
	uint mi[numMaterials];

	m[0] = std::make_shared<Material>();
	m[0]->name = "red_floor";
	m[0]->ka = 0.0f;
	m[0]->kd = 1.0f * float3(0.3f, 0.1f, .1f);
	m[0]->ks = 0.f;
	m[0]->ke = 0.0f;
	m[0]->ns = 64.0f;

	m[1] = std::make_shared<Material>();
	m[1]->name = "blue_sphere";
	m[1]->ka = 0.0f;
	m[1]->kd = 1.0f * float3(.1f, 0.1f, 0.25f);
	m[1]->ks = 1.0f;
	m[1]->ke = 0.0f;
	m[1]->ns = 64.0f;

	m[2] = std::make_shared<Material>();
	m[2]->name = "blue_light";
	m[2]->ka = 0.0f;
	m[2]->kd = 0.0f;
	m[2]->ks = 0.0f;
	m[2]->ke = 64.0f * float3(.8f, .8f, 1.f);
	m[2]->ns = 0.0f;

	m[3] = std::make_shared<Material>();
	m[3]->name = "white_light";
	m[3]->ka = 0.0f;
	m[3]->kd = 0.0f;
	m[3]->ks = 0.0f;
	m[3]->ke = 1.0f * float3(1.0f, 1.0f, 1.0f);
	m[3]->ns = 0.0f;

	for(uint i = 0; i < numMaterials; i++)
	{
		mi[i] = _s->addMaterial(m[i]);
	}

	float lighth = .5f;
	float3 room = float3(5.0f, 5.125f - 1.0f, 5.0f);
	float3 roomw = float3(6.0f, 2.5f - 1.0f, 6.0f);
	float3 p = float3(room.x, -1.0f, room.z);
	float3 l = float3(1.0f, room.y - lighth, 1.0f);

	uint v[16];
	uint n[7];

	// floor
	v[0] = _s->addVertex(float3(p.x, p.y, p.z)); //1
	v[1] = _s->addVertex(float3(-p.x, p.y, -p.z)); //2
	v[2] = _s->addVertex(float3(p.x, p.y, -p.z)); //3
	v[3] = _s->addVertex(float3(-p.x, p.y, p.z)); //4

	// cube light
	v[4] = _s->addVertex(float3(l.x, l.y, -l.z)); //5
	v[5] = _s->addVertex(float3(-l.x, l.y, l.z)); //6
	v[6] = _s->addVertex(float3(l.x, l.y, l.z)); //7
	v[7] = _s->addVertex(float3(-l.x, l.y, -l.z)); //8

	l.y += lighth;

	v[8] = _s->addVertex(float3(l.x, l.y, -l.z)); //9
	v[9] = _s->addVertex(float3(-l.x, l.y, l.z)); //10
	v[10] = _s->addVertex(float3(l.x, l.y, l.z)); //11
	v[11] = _s->addVertex(float3(-l.x, l.y, -l.z)); //12


	// wall
	v[12] = _s->addVertex(float3(roomw.x, roomw.y, roomw.z)); //13
	v[13] = _s->addVertex(float3(-roomw.x, roomw.y, roomw.z)); //14
	v[14] = _s->addVertex(float3(roomw.x, room.y - roomw.y - 1.0f, roomw.z)); //15
	v[15] = _s->addVertex(float3(-roomw.x, room.y - roomw.y - 1.0f, roomw.z)); //16

	n[0] = _s->addNormal(float3(-1.0f, 0.0f, 0.0f)); //1
	n[1] = _s->addNormal(float3(1.0f, 0.0f, 0.0f)); //2
	n[2] = _s->addNormal(float3(0.0f, -1.0f, 0.0f)); //3
	n[3] = _s->addNormal(float3(0.0f, 1.0f, 0.0f)); //4
	n[4] = _s->addNormal(float3(0.0f, 0.0f, -1.0f)); //5
	n[5] = _s->addNormal(float3(0.0f, 0.0f, 1.0f)); //6
	n[6] = _s->addNormal(normalize(float3(0.0f, roomw.z - room.z, -roomw.y))); //7

	idx3 p0 = idx3(v[1], v[0], v[2]);
	idx3 p1  = idx3( v[3],  v[0],  v[1]);
	idx3 n0  = n[3];
	idx3 t0  = idx3( 0,  0,  0);

	idx3 p2 = idx3(v[5], v[4], v[6]);
	idx3 p3 = idx3(v[7], v[4], v[5]);
	idx3 n1  = n[2];

	idx3 p4 = idx3(v[9], v[6], v[10]);
	idx3 p5 = idx3(v[5], v[6], v[9]);
	idx3 n2  = n[5];

	idx3 p6 = idx3(v[11], v[5], v[9]);
	idx3 p7 = idx3(v[7], v[5], v[11]);
	idx3 n3  = n[0];

	idx3 p8 = idx3(v[8], v[7], v[11]);
	idx3 p9 = idx3(v[4], v[7], v[8]);
	idx3 n4  = n[4];

	idx3 p10 = idx3(v[10], v[4], v[8]);
	idx3 p11 = idx3(v[6], v[4], v[10]);
	idx3 n5  = n[1];

	idx3 p12 = idx3(v[11], v[10], v[8]);
	idx3 p13 = idx3(v[9], v[10], v[11]);
	idx3 n6  = n[3];

	idx3 p14 = idx3(v[12], v[3], v[13]);
	idx3 p15 = idx3(v[0], v[3], v[12]);
	idx3 n7  = n[6];

	idx3 p16 = idx3(v[14], v[13], v[15]);
	idx3 p17 = idx3(v[12], v[13], v[14]);

	mat4 upperwalltr = translation<float>(float3(0.0f, room.y, 0.0f)) * rotation_x<float>(g_pi);
	
	//floor
	_s->addGroup(std::make_shared<SceneObjGroup>("floor"));
	_s->makeTriangle( p0, n0, t0, mi[0]);
	_s->makeTriangle( p1, n0, t0, mi[0]);

#if 1
	mat4 tr = translation(float3(0.0f, -1.0f, 0.0f));
	uint mwm = 3;

	//ceiling
	_s->addGroup(std::make_shared<SceneObjGroup>("ceiling"));
	_s->makeTriangle(p0, n0, t0, mi[0]);
	_s->makeTriangle(p1, n0, t0, mi[0]);
	_s->getActiveGroup()->transform(tr * upperwalltr);

	//wall
	_s->addGroup(std::make_shared<SceneObjGroup>("lowerfrontwall"));
	_s->makeTriangle(p14, n7, t0, mi[0]);
	_s->makeTriangle(p15, n7, t0, mi[0]);

	_s->addGroup(std::make_shared<SceneObjGroup>("lowerleftwall"));
	_s->makeTriangle(p14, n7, t0, mi[0]);
	_s->makeTriangle(p15, n7, t0, mi[0]);
	_s->getActiveGroup()->transform(rotation_y<float>(0.5f * g_pi));

	_s->addGroup(std::make_shared<SceneObjGroup>("lowerbackwall"));
	_s->makeTriangle(p14, n7, t0, mi[0]);
	_s->makeTriangle(p15, n7, t0, mi[0]);
	_s->getActiveGroup()->transform(rotation_y<float>(g_pi));

	_s->addGroup(std::make_shared<SceneObjGroup>("lowerrightwall"));
	_s->makeTriangle(p14, n7, t0, mi[0]);
	_s->makeTriangle(p15, n7, t0, mi[0]);
	_s->getActiveGroup()->transform(rotation_y<float>(-0.5f * g_pi));

	_s->addGroup(std::make_shared<SceneObjGroup>("upperfrontwall"));
	_s->makeTriangle(p14, n7, t0, mi[0]);
	_s->makeTriangle(p15, n7, t0, mi[0]);
	_s->getActiveGroup()->transform(tr * rotation_y<float>(g_pi) * upperwalltr);

	_s->addGroup(std::make_shared<SceneObjGroup>("upperleftwall"));
	_s->makeTriangle(p14, n7, t0, mi[0]);
	_s->makeTriangle(p15, n7, t0, mi[0]);
	_s->getActiveGroup()->transform(tr * rotation_y<float>(0.5f * g_pi) * upperwalltr);

	_s->addGroup(std::make_shared<SceneObjGroup>("upperbackwall"));
	_s->makeTriangle(p14, n7, t0, mi[0]);
	_s->makeTriangle(p15, n7, t0, mi[0]);
	_s->getActiveGroup()->transform(tr * upperwalltr);

	_s->addGroup(std::make_shared<SceneObjGroup>("upperrightwall"));
	_s->makeTriangle(p14, n7, t0, mi[0]);
	_s->makeTriangle(p15, n7, t0, mi[0]);
	_s->getActiveGroup()->transform(tr * rotation_y<float>(-0.5f * g_pi) * upperwalltr);

	_s->addGroup(std::make_shared<SceneObjGroup>("middlefrontwall"));
	_s->makeTriangle(p16, n4, t0, mi[2]);
	_s->makeTriangle(p17, n4, t0, mi[2]);

	_s->addGroup(std::make_shared<SceneObjGroup>("middleleftwall"));
	_s->makeTriangle(p16, n4, t0, mi[2]);
	_s->makeTriangle(p17, n4, t0, mi[2]);
	_s->getActiveGroup()->transform(rotation_y<float>(0.5f * g_pi));

	_s->addGroup(std::make_shared<SceneObjGroup>("middlebackwall"));
	_s->makeTriangle(p16, n4, t0, mi[2]);
	_s->makeTriangle(p17, n4, t0, mi[2]);
	_s->getActiveGroup()->transform(rotation_y<float>(g_pi));

	_s->addGroup(std::make_shared<SceneObjGroup>("middlerightwall"));
	_s->makeTriangle(p16, n4, t0, mi[2]);
	_s->makeTriangle(p17, n4, t0, mi[2]);
	_s->getActiveGroup()->transform(rotation_y<float>(-0.5f * g_pi));
#endif

#if 0
	_s->addGroup(std::make_shared<SceneObjGroup>("squarelight"));
	_s->makeTriangle( p2, n1, t0, 3);
	_s->makeTriangle( p3, n1, t0, 3);

	_s->makeTriangle( p4, n2, t0, 1);
	_s->makeTriangle( p5, n2, t0, 1);

	_s->makeTriangle( p6, n3, t0, 1);
	_s->makeTriangle( p7, n3, t0, 1);

	_s->makeTriangle( p8, n4, t0, 1);
	_s->makeTriangle( p9, n4, t0, 1);

	_s->makeTriangle(p10, n5, t0, 1);
	_s->makeTriangle(p11, n5, t0, 1);

	_s->makeTriangle(p12, n6, t0, 1);
	_s->makeTriangle(p13, n6, t0, 1);
#endif
	
	uint numGroups = 0;

	float rs = .25f;
	float rbs = 1.0f;
	float rc = rbs + 2.0f * rs;
	uint numSpheres = 0;
	uint sm = 2;
	float angle = 2.0f * g_pi / numSpheres;

	for(uint k = 0; k < numGroups; k++)
	{
		for(uint j = 0; j < numGroups; j++)
		{
			uint group0 = _s->addGroup(std::make_shared<SceneObjGroup>());
			_s->setActiveGroup(group0);


			for(uint i = 0; i < numSpheres; i++)
			{
				float3 c = float3(rc * cos(i * angle), p.y + 3.0f * rbs, rc * sin(i * angle));
				_s->addObject(std::make_shared<Sphere>(c, rs, m[sm]));
				//_s->addObject(std::make_shared<Point>(c, m[sm]));
			}

			float3 t;
			t.x = roomw.x * (2.0f * (float)(k + 1) / (float)(numGroups + 1) - 1.0f);
			t.y = 0.0f;
			t.z = roomw.z * (2.0f * (float)(j + 1) / (float)(numGroups + 1) - 1.0f);

			_s->addObject(std::make_shared<Sphere>(float3(0.0f, p.y + rbs, 0.0f), rbs, _s->getMaterial(2)));
			_s->getGroup(group0)->transform(translation<float>(t));
		}
	}

	m_cam.fov = 0.35f * g_pi;
	m_cam.up = normalize(float3(.0f, 1.0f, .0f));
	m_cam.pos = -1.f * float3(2.f, 0.0f, 2.f);
	m_cam.lookAt = float3(.0f, 0.0f, .0f);

	return true;
}

bool Sys::createFromFile(std::shared_ptr<Scene> _s, const std::string &_path)
{

	float floorY = 0.0f;

#if 1
	Filereader r(g_folder);
	if(!r.read(_path, _s))
	{
		SetCurrentDirectoryW(std::wstring(g_projDir.begin(), g_projDir.end()).c_str());
		if(!r.read(_path, _s))
		{
			return false;
		}
	}

	std::shared_ptr<SceneObjGroup> g = _s->getRoot();
	g->normalize();
	//g->moveAboveOrigin();
	g->transform(rotation_y(0.5f * g_pi));

#endif
	Material m;
	idx um;

	_s->addGroup(std::make_shared<SceneObjGroup>("spherelights"));

	float lr = 1.0f;
	float3 lp = float3(2.5f, 5.0f, 2.5f);

	m.name = "bluelight";
	m.kd = 1.0f;
	m.ks = 0.0f;
	m.ke = 32.0f * float3(0.8f, 0.8f, 1.0f);
	m.ns = 1.f;
	um = _s->addMaterial(std::make_shared<Material>(m));
	_s->addObject(std::make_shared<Sphere>(1.f * lp, lr, _s->getMaterial(um)));
	//_s->addObject(std::make_shared<Point>(1.f * lp, _s->getMaterial(um)));

	m.name = "yellowlight";
	m.kd = 1.0f;
	m.ks = 0.0f;
	m.ke = 24.f * float3(1.0f, 1.0f, .8f);
	m.ns = 1.f;
	um = _s->addMaterial(std::make_shared<Material>(m));
	//_s->addObject(std::make_shared<Sphere>(1.f * float3(-lp.z, lp.y, lp.x), lr, _s->getMaterial(um)));
	//_s->addObject(std::make_shared<Point>(1.f * float3(-lp.z, lp.y, lp.x), _s->getMaterial(um)));

	float roomext = 5.0f;
	float3 p = float3(roomext, roomext, roomext);
	idx fvi[8];
	// floor
	fvi[0] = _s->addVertex(float3(p.x, floorY,  p.z));
	fvi[1] = _s->addVertex(float3(-p.x, floorY, -p.z));
	fvi[2] = _s->addVertex(float3( p.x, floorY, -p.z));
	fvi[3] = _s->addVertex(float3(-p.x, floorY,  p.z));

	fvi[4] = _s->addVertex(float3( p.x,  p.y,  p.z));
	fvi[5] = _s->addVertex(float3(-p.x,  p.y, -p.z));
	fvi[6] = _s->addVertex(float3( p.x,  p.y, -p.z));
	fvi[7] = _s->addVertex(float3(-p.x,  p.y,  p.z));

	idx fni[6];
	fni[0] = _s->addNormal(float3( 0.0f,  0.0f, -1.0f));
	fni[1] = _s->addNormal(float3( 0.0f,  0.0f,  1.0f));
	fni[2] = _s->addNormal(float3( 0.0f, -1.0f,  0.0f));
	fni[3] = _s->addNormal(float3( 0.0f,  1.0f,  0.0f));
	fni[4] = _s->addNormal(float3(-1.0f,  0.0f,  0.0f));
	fni[5] = _s->addNormal(float3( 1.0f,  0.0f,  0.0f));

	_s->addGroup(std::make_shared<SceneObjGroup>("room"));
	std::shared_ptr<Material> rm[6];
	uint rmi[3];
	uint rmidx = 0;
	rm[rmidx] = std::make_shared<Material>();
	rm[rmidx]->name = "floor";
	rm[rmidx]->kd = 1.f * float3(0.16f, 0.16f, 0.46f);
	rm[rmidx]->ks = float3(0.0f);
	rm[rmidx]->ns = 128.f;

	rmi[rmidx] = _s->addMaterial(rm[rmidx]);

#if 1	
	// floor
	_s->makeTriangle(uint3(fvi[0], fvi[1], fvi[3]), uint3(fni[3]), uint3(0u), rmi[rmidx]);
	_s->makeTriangle(uint3(fvi[0], fvi[2], fvi[1]), uint3(fni[3]), uint3(0u), rmi[rmidx]);
#if 1
	rmidx++;
	rm[rmidx] = std::make_shared<Material>();
	rm[rmidx]->name = "walls";
	rm[rmidx]->kd = 1.0f * float3(0.46f, 0.46f, 0.46f);
	rm[rmidx]->ks = float3(0.f);
	rm[rmidx]->ns = 64.f;

	rmi[rmidx] = _s->addMaterial(rm[rmidx]);
	
	// back
	_s->makeTriangle(uint3(fvi[2], fvi[5], fvi[1]), uint3(fni[1]), uint3(0u), rmi[rmidx]);
	_s->makeTriangle(uint3(fvi[2], fvi[6], fvi[5]), uint3(fni[1]), uint3(0u), rmi[rmidx]);

	// right
	_s->makeTriangle(uint3(fvi[0], fvi[6], fvi[2]), uint3(fni[4]), uint3(0u), rmi[rmidx]);
	_s->makeTriangle(uint3(fvi[0], fvi[4], fvi[6]), uint3(fni[4]), uint3(0u), rmi[rmidx]);

	// front
	_s->makeTriangle(uint3(fvi[3], fvi[4], fvi[0]), uint3(fni[0]), uint3(0u), rmi[rmidx]);
	_s->makeTriangle(uint3(fvi[3], fvi[7], fvi[4]), uint3(fni[0]), uint3(0u), rmi[rmidx]);

	// left
	_s->makeTriangle(uint3(fvi[1], fvi[7], fvi[3]), uint3(fni[5]), uint3(0u), rmi[rmidx]);
	_s->makeTriangle(uint3(fvi[1], fvi[5], fvi[7]), uint3(fni[5]), uint3(0u), rmi[rmidx]);

	rmidx++;

	rm[rmidx] = std::make_shared<Material>();
	rm[rmidx]->name = "ceiling";
	rm[rmidx]->kd = 1.0f * float3(0.46f, 0.16f, 0.16f);
	rm[rmidx]->ks = float3(0.f);
	rm[rmidx]->ns = 64.f;

	rmi[rmidx] = _s->addMaterial(rm[rmidx]);
	// ceiling
	_s->makeTriangle(uint3(fvi[5], fvi[6], fvi[4]), uint3(fni[2]), uint3(0u), rmi[rmidx]);
	_s->makeTriangle(uint3(fvi[5], fvi[4], fvi[7]), uint3(fni[2]), uint3(0u), rmi[rmidx]);

	rmidx -= 2;
#endif
#endif
#if 0

	//float3 lcenter = float3(0.8125f, 0.125f, 0.0f);
	float3 lext = roomext * float3(0.015625f, 0.125f, 0.125f);
	float3 lcenter = float3(0.0f, roomext - lext.y, 0.0f);
	float3 lmin = -lext;
	float3 lmax = lext;

	Material nb;
	nb.name = "box";
	nb.kd = 1.0f * float3(0.56f, 0.16f, 0.16f);
	nb.ks = float3(0.f);
	nb.ns = 0.f;
	um = _s->addMaterial(std::make_shared<Material>(nb));

	idx tp[8];
	tp[0] = _s->addVertex(float3(lmin.x, lmin.y, lmin.z));
	tp[1] = _s->addVertex(float3(lmin.x, lmin.y, lmax.z));
	tp[2] = _s->addVertex(float3(lmax.x, lmin.y, lmin.z));
	tp[3] = _s->addVertex(float3(lmax.x, lmin.y, lmax.z));

	tp[4] = _s->addVertex(float3(lmin.x, lmax.y, lmin.z));
	tp[5] = _s->addVertex(float3(lmin.x, lmax.y, lmax.z));
	tp[6] = _s->addVertex(float3(lmax.x, lmax.y, lmin.z));
	tp[7] = _s->addVertex(float3(lmax.x, lmax.y, lmax.z));

	uint lightbox = _s->addGroup(std::make_shared<SceneObjGroup>("lightbox"));
	// bottom
	_s->makeTriangle(uint3(tp[1], tp[0], tp[2]), uint3(fni[2]), uint3(0u), rmi[rmidx]);
	_s->makeTriangle(uint3(tp[1], tp[2], tp[3]), uint3(fni[2]), uint3(0u), rmi[rmidx]);

	// top
	_s->makeTriangle(uint3(tp[4], tp[5], tp[7]), uint3(fni[3]), uint3(0u), rmi[rmidx]);
	_s->makeTriangle(uint3(tp[4], tp[7], tp[6]), uint3(fni[3]), uint3(0u), rmi[rmidx]);

	// front
	_s->makeTriangle(uint3(tp[5], tp[1], tp[3]), uint3(fni[1]), uint3(0u), rmi[rmidx]);
	_s->makeTriangle(uint3(tp[5], tp[3], tp[7]), uint3(fni[1]), uint3(0u), rmi[rmidx]);

	// left
	_s->makeTriangle(uint3(tp[4], tp[0], tp[1]), uint3(fni[4]), uint3(0u), rmi[rmidx]);
	_s->makeTriangle(uint3(tp[4], tp[1], tp[5]), uint3(fni[4]), uint3(0u), rmi[rmidx]);

	// back
	_s->makeTriangle(uint3(tp[6], tp[2], tp[0]), uint3(fni[0]), uint3(0u), rmi[rmidx]);
	_s->makeTriangle(uint3(tp[6], tp[0], tp[4]), uint3(fni[0]), uint3(0u), rmi[rmidx]);

	Material nl;
	nl.name = "boxlight";
	nl.ka = 0.0f;
	nl.kd = 1.0f;
	nl.ks = 0.0f;
	nl.ke = 32.f * float3(.8f, .8f, 1.f);
	nl.ns = 0.0f;
	um = _s->addMaterial(std::make_shared<Material>(nl));

	// right <- light
	_s->makeTriangle(uint3(tp[7], tp[3], tp[2]), uint3(fni[5]), uint3(0u), um);
	_s->makeTriangle(uint3(tp[7], tp[2], tp[6]), uint3(fni[5]), uint3(0u), um);

	std::shared_ptr<SceneObjGroup> lbg = _s->getGroup(lightbox);
	lbg->transform(translation(lcenter));
	lbg->transform(rotation_z(0.5f * g_pi));
#endif
#if 0
	Material ns;
	ns.name = "sphere";
	ns.kd = .2f * float3(.8f, .2f, .2f);
	ns.ks = float3(0.8f);
	ns.ns = 32.f;
	um = _s->addMaterial(std::make_shared<Material>(ns));

	//_s->makeTriangle(tp, uint3(tn), uint3(0u), um);
	float sr = 1.f;
	_s->addObject(std::make_shared<Sphere>(float3(0.0f, sr, 0.0f), sr, _s->getMaterial(um)));
#endif

	m_cam = Camera(m_img->getWidth(), m_img->getHeight(),
				   1.f * float3(0.f, 1.f, 2.f), normalize(float3(.0f, 1.0f, .0f)), float3(0.0f, 1.2f, .0f),
				   0.5f * g_pi);
	//m_cam.fov = 0.4f * g_pi;
	//m_cam.up = normalize(float3(.0f, 1.0f, .0f));
	//m_cam.pos = 1.f * float3(0.f, 1.0f, 4.f);
	//m_cam.lookAt = float3(0.0f, 0.0f, .0f);

	return true;
}

void Sys::createCamera()
{
}