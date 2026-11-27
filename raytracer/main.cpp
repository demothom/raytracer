#include "sys.h"

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, PSTR pScmdline, int iCmdshow)
//int main(int argc, const char** argv)
{
	uint current_word = 0;
	_controlfp_s(&current_word, _DN_FLUSH, _MCW_DN);
	//_MM_SET_FLUSH_ZERO_MODE(_MM_FLUSH_ZERO_ON);

	Sys *sys = new Sys();
	if(sys->init())
	{
		sys->run();
	}
	return 0;
}