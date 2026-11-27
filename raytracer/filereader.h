#pragma once

#include <fstream>
#include <iostream>
#include <sstream>

#include "error.h"
#include "scene.h"
#include "geometry\primitives.h"

class Filereader
{
public:
	Filereader(const std::string &_folder);
	bool read(const std::string &_path, std::shared_ptr<Scene> _scene, bool _skipgroups = false);
private:
	bool readFace(std::ifstream &_fin, std::shared_ptr<Scene> _scene) const;
	bool readMaterials(const std::string &_path, std::shared_ptr<Scene> _scene) const;

	idx m_materialIndex;
	std::string m_folder;

	uint m_vo;
	uint m_no;
	uint m_to;
};
