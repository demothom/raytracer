#include "filereader.h"

Filereader::Filereader(const std::string &_folder)
	: m_folder(_folder)
{
}

bool Filereader::readFace(std::ifstream &_fin, std::shared_ptr<Scene> _scene) const
{
	idx3 index;
	std::vector<uint3> indices;
	char input;
	bool eol = false;
	while(!eol)
	{
		index = (idx)0;
		_fin >> index.x; // vertex
		if(_fin.peek() == '/')
		{
			_fin.get();
			if(_fin.peek() != '/')
			{
				_fin >> index.y; // texture
			}
			if(_fin.peek() == '/')
			{
				_fin.get();
				_fin >> index.z; // normal
			}
		}
		indices.push_back(index);
		while(_fin.peek() == ' ') // skip whitespace
		{
			_fin.get();
		}
		input = _fin.peek();
		eol = input == '\r' || input == '\n' || _fin.eof();
	}

	if(indices.size() != 3 && indices.size() != 4) 
	{
		errorGeneral(CFNAME, "invalid amount of indices");
		return false;
	}

	if(indices.size() == 3)
	{
		uint3 p, n, t;
		for(uint i = 0; i < indices.size(); i++)
		{
			p[i] = indices[i].x + m_vo;
			t[i] = indices[i].y + m_no;
			n[i] = indices[i].z + m_to;
		}
		_scene->makeTriangle(p, n, t, m_materialIndex);
	}
	else
	{
		uint4 p, n, t;
		for(uint i = 0; i < indices.size(); i++)
		{
			p[i] = indices[i].x + m_vo;
			t[i] = indices[i].y + m_no;
			n[i] = indices[i].z + m_to;
		}
		_scene->makeQuad(p, n, t, m_materialIndex);
	}
	return true;
}

bool Filereader::readMaterials(const std::string& _path, std::shared_ptr<Scene> _scene) const
{
	char input;
	int materialCount = 0;
	std::ifstream fin;
	std::shared_ptr<Material> m = std::make_shared<Material>();

	fin.open(_path.c_str());
	if(fin.fail())
	{		
		errorGeneral("Filereader::readMaterials()", "Could not open file: " + _path);
		return false;
	}

	while(!fin.eof())
	{
		fin.get(input);
		while(input == ' ' || input == '\t')
		{
			fin.get(input);
		}
		switch(input)
		{
		case 'n':
			if(materialCount > 0)
			{
				_scene->addMaterial(m);
				m = std::make_shared<Material>();
			}
			while(fin.get() != ' ');
			fin >> m->name;
			materialCount++;
			break;
		case 'K':
			fin.get(input);
			switch(input)
			{
			case 'a':
				fin >> m->ka.x;
				fin >> m->ka.y;
				fin >> m->ka.z;
				break;
			case 'd':
				fin >> m->kd.x;
				fin >> m->kd.y;
				fin >> m->kd.z;
				break;
			case 's':
				fin >> m->ks.x;
				fin >> m->ks.y;
				fin >> m->ks.z;
				break;
			}
			break;
		case 'N':
			fin.get(input);
			//switch(input)
			//{
			//case 's':
			//	fin >> m.ns;
			//	break;
			//}
			
			if(input == 's')
			{
				fin >> m->ns;
			}
			break;
		}
		while(input != '\n' && !fin.eof())
		{
			fin.get(input);
		}
	}
	if(materialCount > 0)
	{
		_scene->addMaterial(m);
	}
	fin.close();
	return true;
}

bool Filereader::read(const std::string &_filename, std::shared_ptr<Scene> _scene, bool _skipgroups)
{
	m_vo = _scene->numVertices() - 1;
	m_no = _scene->numNormals() - 1;
	m_to = _scene->numTexCoords() - 1;

	char input;
	std::string path = m_folder + _filename;
	std::string name;
	std::ifstream fin;
	float3 v;

	fin.open(path.c_str());
	if(fin.fail())
	{
		errorGeneral("Filereader::readMaterials()", "Could not open file: " + path);
		return false;
	}

	while(!fin.eof())
	{
		fin.get(input);
		switch(input)
		{
		case 'v':
			fin.get(input);
			switch(input)
			{
			case ' ':
				fin >> v.x;
				fin >> v.y;
				fin >> v.z;
				_scene->addVertex(v);
				break;
			case 'n':
				fin >> v.x;
				fin >> v.y;
				fin >> v.z;
				_scene->addNormal(v);
				break;
			case 't':
				fin >> v.x;
				fin >> v.y;
				float2 coord = float2(v.xy);
				_scene->addTexCoord(coord);
				break;
			}
			break;
		case 'm':
			while(fin.get() != ' ');
			fin >> name;
			path = m_folder + name;
			//std::cout << path << std::endl;
			readMaterials(path, _scene);
			break;
		case 'f':
			readFace(fin, _scene);
			break;
		case 'u':
			while(fin.get() != ' ');
			fin >> name;
			m_materialIndex = _scene->findMaterial(name);
			break;
		case 'o':
		case 'g':
			if(!_skipgroups)
			{
				fin.get();
				fin >> name;
				_scene->addGroup(std::make_shared<SceneObjGroup>(name));
			}
			break;
		}
		
		while(input != '\n' && !fin.eof())
		{
			input = fin.get();
		}
		//fin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
	}
	fin.close();
	return true;
}
