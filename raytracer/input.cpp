#include "input.h"


Input::Input(void)
{
	for(int i = 0; i < 256; i++) m_keys[i] = false;
}


void Input::keyUp(uint _key)
{
	m_keys[_key] = false;
}

void Input::keyDown(uint _key)
{
	m_keys[_key] = true;
}

bool Input::isKeyDown(uint _key)
{
	return m_keys[_key];
}
