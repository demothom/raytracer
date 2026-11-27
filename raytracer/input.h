#pragma once

#include "geometry/hlsl.h"

class Input
{
public:
	Input(void);
	
	void keyUp(uint _key);
	void keyDown(uint _key);
	bool isKeyDown(uint _key);

private:
	bool m_keys[256];
};

