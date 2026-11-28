#include "Gnd.h"
#include <browedit/BrowEdit.h>
#include <browedit/util/Util.h>
#include <browedit/util/FileIO.h>
#include <browedit/math/AABB.h>
#include <browedit/Node.h>
#include <browedit/Map.h>
#include <browedit/components/Rsw.h>
#include <browedit/components/GndRenderer.h>
#include <browedit/actions/CubeHeightChangeAction.h>
#include <browedit/actions/CubeTileChangeAction.h>
#include <browedit/actions/WaterSplitChangeAction.h>
#include <browedit/actions/GndVersionChangeAction.h>
#include <browedit/actions/GndTextureActions.h>
#include <browedit/actions/GroupAction.h>
#include <iostream>
#include <fstream>
#include <FastNoiseLite.h>
#include <glm/gtc/type_ptr.hpp>

Gnd::Gnd(const std::string& fileName, Rsw* rsw)
{
	auto file = util::FileIO::open(fileName);
	if (!file)
	{
		width = 0;
		height = 0;
		std::cerr << "GND: Unable to open gnd file: " << fileName<< std::endl;
		return;
	}
	std::cout<< "GND: Reading gnd file" << std::endl;
	char header[4];
	file->read(header, 4);
	if (header[0] == 'G' && header[1] == 'R' && header[2] == 'G' && header[3] == 'N')
	{
		file->read(reinterpret_cast<char*>(&version), sizeof(short));
		version = util::swapShort(version);
	}
	else
	{
		version = 0;
		std::cerr<< "GND: Invalid GND file, attempting to load" << std::endl;
	}
	std::cout << std::hex << "Gnd: Version 0x" << version << std::endl << std::dec;

	int textureCount = 0;

	if (version > 0)
	{
		file->read(reinterpret_cast<char*>(&width), sizeof(int));
		file->read(reinterpret_cast<char*>(&height), sizeof(int));
		file->read(reinterpret_cast<char*>(&tileScale), sizeof(float));
		file->read(reinterpret_cast<char*>(&textureCount), sizeof(int));
		file->read(reinterpret_cast<char*>(&maxTexName), sizeof(int)); //80
	}
	else
	{
		file->seekg(0, std::ios_base::beg);//TODO: test this
		file->read(reinterpret_cast<char*>(&textureCount), sizeof(int));
		file->read(reinterpret_cast<char*>(&width), sizeof(int));
		file->read(reinterpret_cast<char*>(&height), sizeof(int));
	}

	textures.reserve(textureCount);
	for (int i = 0; i < textureCount; i++)
	{
		Texture* texture = new Texture();
		texture->file = util::FileIO::readString(file, 40);
		texture->name = util::FileIO::readString(file, 40);
		//texture->texture = new Texture("data/texture/" + texture->file); //TODO: cached loader
		textures.push_back(texture);
	}


	if (version > 0)
	{
		int lightmapCount;
		file->read(reinterpret_cast<char*>(&lightmapCount), sizeof(int));
		file->read(reinterpret_cast<char*>(&lightmapWidth), sizeof(int));
		file->read(reinterpret_cast<char*>(&lightmapHeight), sizeof(int));
		file->read(reinterpret_cast<char*>(&gridSizeCell), sizeof(int));

		//Fix lightmap format if it was invalid. by Henko
		if (lightmapWidth == 0 || lightmapHeight == 0 || gridSizeCell == 0)
		{
			std::cerr << "GND: Invalid Lightmap Format in " << fileName << ".gnd" << std::endl;
			lightmapWidth = 8;
			lightmapHeight = 8;
			gridSizeCell = 1;
		}

		lightmaps.reserve(lightmapCount);
		for (int i = 0; i < lightmapCount; i++)
		{
			Lightmap* lightmap = new Lightmap(this);
			file->read((char*)lightmap->data, lightmapWidth*lightmapHeight*4);
			lightmaps.push_back(lightmap);
		}

		int tileCount;
		file->read(reinterpret_cast<char*>(&tileCount), sizeof(int));
		std::cout << "GND: Tilecount: " << tileCount << std::endl;
		tiles.reserve(tileCount);
		for (int i = 0; i < tileCount; i++)
		{
			Tile* tile = new Tile();

			file->read(reinterpret_cast<char*>(&tile->v1.x), sizeof(float));
			file->read(reinterpret_cast<char*>(&tile->v2.x), sizeof(float));
			file->read(reinterpret_cast<char*>(&tile->v3.x), sizeof(float));
			file->read(reinterpret_cast<char*>(&tile->v4.x), sizeof(float));
			file->read(reinterpret_cast<char*>(&tile->v1.y), sizeof(float));
			file->read(reinterpret_cast<char*>(&tile->v2.y), sizeof(float));
			file->read(reinterpret_cast<char*>(&tile->v3.y), sizeof(float));
			file->read(reinterpret_cast<char*>(&tile->v4.y), sizeof(float));

			file->read(reinterpret_cast<char*>(&tile->textureIndex), sizeof(short));
			unsigned short lightmapIndex;
			file->read(reinterpret_cast<char*>(&lightmapIndex), sizeof(unsigned short));
			tile->lightmapIndex = lightmapIndex;

			if (tile->lightmapIndex < 0 || tile->lightmapIndex == (unsigned short)-1)
			{
				std::cout << "GND: Lightmapindex < 0" << std::endl;
				tile->lightmapIndex = 0;
			}

			if (tile->textureIndex < 0 || tile->textureIndex >= textureCount)
			{
				std::cout << "GND: TextureIndex < 0" << std::endl;
				tile->textureIndex = 0;
			}

			tile->color.b = (unsigned char)file->get();
			tile->color.g = (unsigned char)file->get();
			tile->color.r = (unsigned char)file->get();
			tile->color.a = (unsigned char)file->get();
			tiles.push_back(tile);
		}
		
		cubes.resize(width, std::vector<Cube*>(height, NULL));
		for (int y = 0; y < height; y++)
		{
			for (int x = 0; x < width; x++)
			{
				Cube* cube = new Cube();
				file->read(reinterpret_cast<char*>(&cube->h1), sizeof(float));
				file->read(reinterpret_cast<char*>(&cube->h2), sizeof(float));
				file->read(reinterpret_cast<char*>(&cube->h3), sizeof(float));
				file->read(reinterpret_cast<char*>(&cube->h4), sizeof(float));
				cube->calcNormal();

				

				if (version >= 0x0106)
				{
					file->read(reinterpret_cast<char*>(&cube->tileUp), sizeof(int));
					file->read(reinterpret_cast<char*>(&cube->tileFront), sizeof(int));
					file->read(reinterpret_cast<char*>(&cube->tileSide), sizeof(int));
					for (int i = 0; i < 3; i++)
						if (cube->tileIds[i] < 0)
							cube->tileIds[i] = -1;
				}
				else
				{
					short up, side, front, unknown;
					file->read(reinterpret_cast<char*>(&up), sizeof(short));
					file->read(reinterpret_cast<char*>(&front), sizeof(short));
					file->read(reinterpret_cast<char*>(&side), sizeof(short));
					file->read(reinterpret_cast<char*>(&unknown), sizeof(short));

					cube->tileUp = up;
					cube->tileSide = side;
					cube->tileFront = front;
					for(int i = 0; i < 3; i++)
						if (cube->tileIds[i] < 0)
							cube->tileIds[i] = -1;
				}

				if (cube->tileUp >= (int)tiles.size() || cube->tileUp < -1)
				{
					std::cout << "GND: Wrong value for tileup at " << x << ", " << y << ", Found " << cube->tileUp << ", but only " << tiles.size() << " tiles found" << std::endl;
					cube->tileUp = -1;
				}
				if (cube->tileSide >= (int)tiles.size() || cube->tileSide < -1)
				{
					std::cout << "GND: Wrong value for tileside at " << x << ", " << y << std::endl;
					cube->tileSide = -1;
				}
				if (cube->tileFront >= (int)tiles.size() || cube->tileFront < -1)
				{
					std::cout << "GND: Wrong value for tilefront at " << x << ", " << y << std::endl;
					cube->tileFront = -1;
				}

				cubes[x][y] = cube;
			}
		}
	}
	else
	{
		cubes.resize(width, std::vector<Cube*>(height, NULL));
		for (int y = 0; y < height; y++)
		{
			for (int x = 0; x < width; x++)
			{
				Cube* cube = new Cube();

				int textureUp = -1;
				int textureFront = -1;
				int textureSide = -1;

				file->read(reinterpret_cast<char*>(&textureUp), sizeof(int));
				file->read(reinterpret_cast<char*>(&textureFront), sizeof(int));
				file->read(reinterpret_cast<char*>(&textureSide), sizeof(int));

				file->read(reinterpret_cast<char*>(&cube->h1), sizeof(float));
				file->read(reinterpret_cast<char*>(&cube->h2), sizeof(float));
				file->read(reinterpret_cast<char*>(&cube->h3), sizeof(float));
				file->read(reinterpret_cast<char*>(&cube->h4), sizeof(float));

				char buf[132];
				file->read(buf, 4); // dunno?

				if (textureUp > -1)
				{
					cube->tileUp = (int)tiles.size();
					Tile* t = new Tile();
					tiles.push_back(t);
					for(int i = 0; i < 4; i++)
						file->read(reinterpret_cast<char*>(glm::value_ptr(t->texCoords[i])), 2 * sizeof(float));
					t->textureIndex = textureUp;
				}
				if (textureSide > -1)
				{
					cube->tileSide = (int)tiles.size();
					Tile* t = new Tile();
					tiles.push_back(t);
					for (int i = 0; i < 4; i++)
						file->read(reinterpret_cast<char*>(glm::value_ptr(t->texCoords[i])), 2 * sizeof(float));
					t->textureIndex = textureSide;
				}
				if (textureFront > -1)
				{
					cube->tileFront = (int)tiles.size();
					Tile* t = new Tile();
					tiles.push_back(t);
					for (int i = 0; i < 4; i++)
						file->read(reinterpret_cast<char*>(glm::value_ptr(t->texCoords[i])), 2 * sizeof(float));
					t->textureIndex = textureFront;
				}
				cubes[x][y] = cube;
			}
		}
	}
	if (version >= 0x108 && rsw) {
		auto water = Rsw::Water();
		rsw->water.zones.clear();	// Gnd water takes over whatever RSW says

		file->read(reinterpret_cast<char*>(&water.height), sizeof(float));
		file->read(reinterpret_cast<char*>(&water.type), sizeof(int));
		file->read(reinterpret_cast<char*>(&water.amplitude), sizeof(float));
		file->read(reinterpret_cast<char*>(&water.waveSpeed), sizeof(float));
		file->read(reinterpret_cast<char*>(&water.wavePitch), sizeof(float));
		file->read(reinterpret_cast<char*>(&water.textureAnimSpeed), sizeof(int));

		file->read(reinterpret_cast<char*>(&rsw->water.splitWidth), sizeof(int));
		file->read(reinterpret_cast<char*>(&rsw->water.splitHeight), sizeof(int));

		rsw->water.zones.resize(rsw->water.splitWidth, std::vector<Rsw::Water>(rsw->water.splitHeight));

		for (int y = 0; y < rsw->water.splitHeight; y++) {
			for (int x = 0; x < rsw->water.splitWidth; x++) {
				file->read(reinterpret_cast<char*>(&water.height), sizeof(float));

				if (version >= 0x109) {
					file->read(reinterpret_cast<char*>(&water.type), sizeof(int));
					file->read(reinterpret_cast<char*>(&water.amplitude), sizeof(float));
					file->read(reinterpret_cast<char*>(&water.waveSpeed), sizeof(float));
					file->read(reinterpret_cast<char*>(&water.wavePitch), sizeof(float));
					file->read(reinterpret_cast<char*>(&water.textureAnimSpeed), sizeof(int));
				}

				rsw->water.zones[x][y] = water;
			}
		}
	}

	delete file;
	std::cout << "GND: Done reading gnd file" << std::endl;

	for (int x = 0; x < width; x++)
		for (int y = 0; y < height; y++)
			cubes[x][y]->calcNormals(this, x, y);
	std::cout << "GND: Done calculating normals" << std::endl;
}

Gnd::Gnd(int width, int height)
{
	this->width = width;
	this->height = height;
	this->version = 0x0107;
	this->lightmapWidth = 8;
	this->lightmapHeight = 8;
	this->gridSizeCell = 1;

	Lightmap* l = new Lightmap(this);
	lightmaps.push_back(l);


	cubes.resize(width, std::vector<Cube*>(height, NULL));
	for (int y = 0; y < height; y++)
	{
		for (int x = 0; x < width; x++)
		{
			Cube* cube = new Cube();
			for(int i = 0; i < 4; i++)
				cube->heights[i] = 0;
			for (int i = 0; i < 3; i++)
				cube->tileIds[i] = -1;
			cube->normal = glm::vec3(0, -1, 0);
			for(int i = 0; i < 4; i++)
				cube->normals[i] = glm::vec3(0, -1, 0);
			cubes[x][y] = cube;
		}
	}

}


Gnd::~Gnd()
{
	for (auto t : textures)
		delete t;
	for (auto l : lightmaps)
		delete l;
	for (auto t : tiles)
		delete t;
	for (auto r : cubes)
		for (auto c : r)
			delete c;
}

void Gnd::save(const std::string& fileName, Rsw *rsw)
{
	std::ofstream file(fileName.c_str(), std::ios_base::binary | std::ios_base::out);
	if (!file.is_open())
	{
		std::cerr << "GND: Unable to open gnd file: " << fileName << std::endl;
		return;
	}
	std::cout << "GND: Reading gnd file" << std::endl;
	char header[4] = { 'G', 'R', 'G', 'N'};
	file.write(header, 4);
	version = util::swapShort(version);
	file.write(reinterpret_cast<char*>(&version), sizeof(short));
	version = util::swapShort(version);

	int textureCount = (int)textures.size();
	if (version > 0)
	{
		file.write(reinterpret_cast<char*>(&width), sizeof(int));
		file.write(reinterpret_cast<char*>(&height), sizeof(int));
		file.write(reinterpret_cast<char*>(&tileScale), sizeof(float));
		file.write(reinterpret_cast<char*>(&textureCount), sizeof(int));
		file.write(reinterpret_cast<char*>(&maxTexName), sizeof(int)); //80
	}
	else
	{
		file.put(0); file.put(0); file.put(0); file.put(0); file.put(0); file.put(0);
		file.write(reinterpret_cast<char*>(&width), sizeof(int));
		file.write(reinterpret_cast<char*>(&height), sizeof(int));
		file.write(reinterpret_cast<char*>(&textureCount), sizeof(int));
	}

	for (auto texture : textures)
	{
		util::FileIO::writeString(file, texture->file, 40);
		util::FileIO::writeString(file, texture->name, 40);
	}

	if (version > 0)
	{
		int lightmapCount = (int)lightmaps.size();
		file.write(reinterpret_cast<char*>(&lightmapCount), sizeof(int));
		file.write(reinterpret_cast<char*>(&lightmapWidth), sizeof(int));
		file.write(reinterpret_cast<char*>(&lightmapHeight), sizeof(int));
		file.write(reinterpret_cast<char*>(&gridSizeCell), sizeof(int));

		for (auto lightmap : lightmaps)
			file.write((char*)lightmap->data, lightmapWidth*lightmapHeight*4);

		int tileCount = (int)tiles.size();
		file.write(reinterpret_cast<char*>(&tileCount), sizeof(int));
		for (auto tile : tiles)
		{
			file.write(reinterpret_cast<char*>(&tile->v1.x), sizeof(float));
			file.write(reinterpret_cast<char*>(&tile->v2.x), sizeof(float));
			file.write(reinterpret_cast<char*>(&tile->v3.x), sizeof(float));
			file.write(reinterpret_cast<char*>(&tile->v4.x), sizeof(float));
			file.write(reinterpret_cast<char*>(&tile->v1.y), sizeof(float));
			file.write(reinterpret_cast<char*>(&tile->v2.y), sizeof(float));
			file.write(reinterpret_cast<char*>(&tile->v3.y), sizeof(float));
			file.write(reinterpret_cast<char*>(&tile->v4.y), sizeof(float));

			file.write(reinterpret_cast<char*>(&tile->textureIndex), sizeof(short));
			unsigned short lightmapIndex;
			if (tile->lightmapIndex < -1 || tile->lightmapIndex > std::numeric_limits<unsigned short>::max())
				std::cout << "ERROR, LIGHTMAP INDEX OUT OF BOUNDS" << std::endl;
			lightmapIndex = tile->lightmapIndex;
			file.write(reinterpret_cast<char*>(&lightmapIndex), sizeof(unsigned short));


			if (tile->lightmapIndex < 0 || tile->lightmapIndex == (unsigned short)-1)
			{
				std::cout << "GND: Lightmapindex < 0" << std::endl;
				tile->lightmapIndex = 0;
			}

			file.put(tile->color.b);
			file.put(tile->color.g);
			file.put(tile->color.r);
			file.put(tile->color.a);
		}

		for (int y = 0; y < height; y++)
		{
			for (int x = 0; x < width; x++)
			{
				Cube* cube = cubes[x][y];
				file.write(reinterpret_cast<char*>(&cube->h1), sizeof(float));
				file.write(reinterpret_cast<char*>(&cube->h2), sizeof(float));
				file.write(reinterpret_cast<char*>(&cube->h3), sizeof(float));
				file.write(reinterpret_cast<char*>(&cube->h4), sizeof(float));

				if (version >= 0x0106)
				{
					file.write(reinterpret_cast<char*>(&cube->tileUp), sizeof(int));
					file.write(reinterpret_cast<char*>(&cube->tileFront), sizeof(int));
					file.write(reinterpret_cast<char*>(&cube->tileSide), sizeof(int));
				}
				else
				{
					unsigned short up, side, front;
					up = cube->tileUp;
					front = cube->tileFront;
					side = cube->tileSide;


					file.write(reinterpret_cast<char*>(&up), sizeof(unsigned short));
					file.write(reinterpret_cast<char*>(&front), sizeof(unsigned short));
					file.write(reinterpret_cast<char*>(&side), sizeof(unsigned short));

				}
			}
		}
		if (version >= 0x108 && rsw) {
			auto water = rsw->water.zones.size() == 0 ? Rsw::Water() : rsw->water.zones[0][0];

			file.write(reinterpret_cast<char*>(&water.height), sizeof(float));
			file.write(reinterpret_cast<char*>(&water.type), sizeof(int));
			file.write(reinterpret_cast<char*>(&water.amplitude), sizeof(float));
			file.write(reinterpret_cast<char*>(&water.waveSpeed), sizeof(float));
			file.write(reinterpret_cast<char*>(&water.wavePitch), sizeof(float));
			file.write(reinterpret_cast<char*>(&water.textureAnimSpeed), sizeof(int));
			file.write(reinterpret_cast<char*>(&rsw->water.splitWidth), sizeof(int));
			file.write(reinterpret_cast<char*>(&rsw->water.splitHeight), sizeof(int));

			for (int y = 0; y < rsw->water.splitHeight; y++) {
				for (int x = 0; x < rsw->water.splitWidth; x++) {
					water = rsw->water.zones[x][y];

					file.write(reinterpret_cast<char*>(&water.height), sizeof(float));

					if (version >= 0x109) {
						file.write(reinterpret_cast<char*>(&water.type), sizeof(int));
						file.write(reinterpret_cast<char*>(&water.amplitude), sizeof(float));
						file.write(reinterpret_cast<char*>(&water.waveSpeed), sizeof(float));
						file.write(reinterpret_cast<char*>(&water.wavePitch), sizeof(float));
						file.write(reinterpret_cast<char*>(&water.textureAnimSpeed), sizeof(int));
					}
				}
			}
		}
	}
	else
	{
		//TODO: port code...too lazy for now
	}
	std::cout << "GND: Done saving GND" << std::endl;
}

glm::vec3 Gnd::rayCastLightmap(const math::Ray& ray, int cx, int cy, int xMin, int yMin, int xMax, int yMax, float rayOffset)
{
	if (cubes.size() == 0)
		return glm::vec3(std::numeric_limits<float>::max());

	if (xMax == -1)
		xMax = (int)cubes.size();
	if (yMax == -1)
		yMax = (int)cubes[0].size();

	xMin = glm::max(0, xMin);
	yMin = glm::max(0, yMin);
	xMax = glm::min(xMax, (int)cubes.size());
	yMax = glm::min(yMax, (int)cubes[0].size());

	float f = 0;
	
	// Tokei:
	// Some explanation for this...
	// Instead of testing the collision from the ray against every gnd cube, the algorithm below
	// draws a "2d" line, on the xz coordinate system. The line is the ray we're testing, and we simply 
	// move along the line until we reach the next gnd cube.
	// 
	// For additional optimization, we also check for the Y position every time we hit a new cube.
	// If the Y position is greater than any of the vertex of the cube (+ walls), then we skip the cube.
	// The Y position is kept for the next cube check to avoid recalculating the values. This only works
	// if the Y position goes up on the axis, which is (theoretically) always the case. It is very useful
	// since maps tend to have many flat cubes and we can skip the majority of them.
	
	glm::vec2 dir(ray.dir.x, ray.dir.z);
	dir = glm::normalize(dir);

	// Cannot collide with another cube directly above itself.
	if (glm::abs(ray.dir.x) < 0.001f && glm::abs(ray.dir.z) < 0.001f)
		return glm::vec3(std::numeric_limits<float>::max());

	const float cellSize = 10.0f;

	// Ray line function on the xz plane: y = xz_a * x + xz_b
	// It is used to check the y (height) value of the ray when you reach a new cube.
	float xz_a = ray.dir.x == 0 ? 1 : ray.dir.z / ray.dir.x;
	float xz_b = ray.origin.z - xz_a * ray.origin.x;

	glm::ivec2 step(dir.x > 0 ? 1 : (dir.x < 0 ? -1 : 0), dir.y > 0 ? 1 : (dir.y < 0 ? -1 : 0));
	glm::vec2 origin(ray.origin.x, ray.origin.z);

	float tDeltaX = (step[0] != 0) ? glm::abs(cellSize / dir.x) : INFINITY;
	float tDeltaY = (step[1] != 0) ? glm::abs(cellSize / dir.y) : INFINITY;

	float nextBoundaryX = step[0] > 0 ? (cx + 1) * cellSize : cx * cellSize;
	float nextBoundaryZ = step[1] > 0 ? (height - cy + 1) * cellSize : (height - cy) * cellSize;

	float tMaxX = (step[0] != 0) ? (nextBoundaryX - ray.origin.x) / dir.x : INFINITY;
	float tMaxY = (step[1] != 0) ? (nextBoundaryZ - ray.origin.z) / dir.y : INFINITY;
	
	if (tMaxX < 0) tMaxX = 0;
	if (tMaxY < 0) tMaxY = 0;

	glm::vec2 cubeCollision(ray.origin.x, ray.origin.z);

	float xz_ray_length = glm::length(glm::vec2(ray.dir.x, ray.dir.z));
	float y = -ray.origin.y;
	float distance = 0;

	do {
		Gnd::Cube* cube = cubes[cx][cy];

		// Check if y value is below the highest point of the cube
		if ((cube->tileUp != -1 && (ray.dir.y <= 0 || (y > glm::min(cube->h1, glm::min(cube->h2, glm::min(cube->h3, cube->h4))))))
			|| (cube->tileSide != -1 && cx < width - 1 && (ray.dir.y <= 0 || (y > glm::min(cube->h2, glm::min(cube->h4, glm::min(cubes[cx + 1][cy]->h1, cubes[cx + 1][cy]->h3))))))
			|| (cube->tileFront != -1 && cy < height - 1 && (ray.dir.y <= 0 || (y > glm::min(cube->h3, glm::min(cube->h4, glm::min(cubes[cx][cy + 1]->h2, cubes[cx][cy + 1]->h1))))))
			) {
			distance = glm::length(cubeCollision - origin);
			
			if (distance == 0) {
				y = -ray.origin.y;
			}
			else {
				y = -ray.dir.y * (distance / xz_ray_length) - ray.origin.y;
			}

			if (cube->tileUp != -1 && (ray.dir.y <= 0 || (y > glm::min(cube->h1, glm::min(cube->h2, glm::min(cube->h3, cube->h4))))))
			{
				glm::vec3 v1(10 * cx, -cube->h3, 10 * height - 10 * cy);
				glm::vec3 v2(10 * cx + 10, -cube->h4, 10 * height - 10 * cy);
				glm::vec3 v3(10 * cx, -cube->h1, 10 * height - 10 * cy + 10);
				glm::vec3 v4(10 * cx + 10, -cube->h2, 10 * height - 10 * cy + 10);

				{
					std::array<glm::vec3, 3> v{ v4, v2, v1 };
					if (ray.LineIntersectPolygon(v, f))
						if (f >= rayOffset)
							return ray.origin + f * ray.dir;
				}
				{
					std::array<glm::vec3, 3> v{ v4, v1, v3 };
					if (ray.LineIntersectPolygon(v, f))
						if (f >= rayOffset)
							return ray.origin + f * ray.dir;
				}
			}
			if (cube->tileSide != -1 && cx < width - 1 && (ray.dir.y <= 0 || (y > glm::min(cube->h2, glm::min(cube->h4, glm::min(cubes[cx + 1][cy]->h1, cubes[cx + 1][cy]->h3))))))
			{
				glm::vec3 v1(10 * cx + 10, -cube->h2, 10 * height - 10 * cy + 10);
				glm::vec3 v2(10 * cx + 10, -cube->h4, 10 * height - 10 * cy);
				glm::vec3 v3(10 * cx + 10, -cubes[cx + 1][cy]->h1, 10 * height - 10 * cy + 10);
				glm::vec3 v4(10 * cx + 10, -cubes[cx + 1][cy]->h3, 10 * height - 10 * cy);

				{
					std::array<glm::vec3, 3> v{ v4, v2, v1 };
					if (ray.LineIntersectPolygon(v, f))
						if (f >= rayOffset)
							return ray.origin + f * ray.dir;
				}
				{
					std::array<glm::vec3, 3> v{ v4, v1, v3 };
					if (ray.LineIntersectPolygon(v, f))
						if (f >= rayOffset)
							return ray.origin + f * ray.dir;
				}
			}
			if (cube->tileFront != -1 && cy < height - 1 && (ray.dir.y <= 0 || (y > glm::min(cube->h3, glm::min(cube->h4, glm::min(cubes[cx][cy + 1]->h2, cubes[cx][cy + 1]->h1))))))
			{
				glm::vec3 v1(10 * cx, -cube->h3, 10 * height - 10 * cy);
				glm::vec3 v2(10 * cx + 10, -cube->h4, 10 * height - 10 * cy);
				glm::vec3 v4(10 * cx + 10, -cubes[cx][cy + 1]->h2, 10 * height - 10 * cy);
				glm::vec3 v3(10 * cx, -cubes[cx][cy + 1]->h1, 10 * height - 10 * cy);

				{
					std::array<glm::vec3, 3> v{ v4, v2, v1 };
					if (ray.LineIntersectPolygon(v, f))
						if (f >= rayOffset)
							return ray.origin + f * ray.dir;
				}
				{
					std::array<glm::vec3, 3> v{ v4, v1, v3 };
					if (ray.LineIntersectPolygon(v, f))
						if (f >= rayOffset)
							return ray.origin + f * ray.dir;
				}
			}
		}

		// Advance to the next cell
		if (tMaxX < tMaxY) {
			tMaxX += tDeltaX;

			if (step[0] > 0)
				cubeCollision.x = cellSize * (cx + 1);
			else
				cubeCollision.x = cellSize * cx;

			cubeCollision.y = xz_a * cubeCollision.x + xz_b;

			cx += step[0];
		}
		else {
			tMaxY += tDeltaY;

			if (step[1] > 0)
				cubeCollision.y = cellSize * (height - cy + 1);
			else
				cubeCollision.y = cellSize * (height - cy);

			if (dir[0] != 0)
				cubeCollision.x = (cubeCollision.y - xz_b) / xz_a;

			cy -= step[1];
		}
	} while (cx >= xMin && cx < xMax && cy >= yMin && cy < yMax);

	return glm::vec3(std::numeric_limits<float>::max());
}

glm::vec3 Gnd::rayCast(const math::Ray& ray, bool emptyTiles, int xMin, int yMin, int xMax, int yMax, float rayOffset)
{
	if (cubes.size() == 0)
		return glm::vec3(std::numeric_limits<float>::max());

	if (xMax == -1)
		xMax = (int)cubes.size();
	if (yMax == -1)
		yMax = (int)cubes[0].size();

	xMin = glm::max(0, xMin);
	yMin = glm::max(0, yMin);
	xMax = glm::min(xMax, (int)cubes.size());
	yMax = glm::min(yMax, (int)cubes[0].size());

	const int chunkSize = 10;

	std::vector<glm::vec3> collisions;
	float f = 0;
	for (auto xx = xMin; xx < xMax; xx += chunkSize)
	{
		for (auto yy = yMin; yy < yMax; yy += chunkSize)
		{
			math::AABB box(glm::vec3(10 * (xx - 1), -999999, 10 * height - 10 * ((yy + chunkSize + 1))), glm::vec3(10 * (xx + chunkSize + 1), 999999, 10 * height - (10 * (yy - 1))));
			if (!box.hasRayCollision(ray, -999999, 9999999))
				continue;
			for (int x = xx; x < glm::min(width, xx + chunkSize); x++)
			{
				for (int y = yy; y < glm::min(height, yy + chunkSize); y++)
				{
					Gnd::Cube* cube = cubes[x][y];

					if (cube->tileUp != -1 || emptyTiles)
					{
						glm::vec3 v1(10 * x, -cube->h3, 10 * height - 10 * y);
						glm::vec3 v2(10 * x + 10, -cube->h4, 10 * height - 10 * y);
						glm::vec3 v3(10 * x, -cube->h1, 10 * height - 10 * y + 10);
						glm::vec3 v4(10 * x + 10, -cube->h2, 10 * height - 10 * y + 10);

						{
							std::array<glm::vec3, 3> v{ v4, v2, v1 };
							if (ray.LineIntersectPolygon(v, f))
								if (f >= rayOffset)
									collisions.push_back(ray.origin + f * ray.dir);
						}
						{
							std::array<glm::vec3, 3> v{ v4, v1, v3 };
							if (ray.LineIntersectPolygon(v, f))
								if (f >= rayOffset)
									collisions.push_back(ray.origin + f * ray.dir);
						}
					}
					if (cube->tileSide != -1 && x < width - 1)
					{
						glm::vec3 v1(10 * x + 10, -cube->h2, 10 * height - 10 * y + 10);
						glm::vec3 v2(10 * x + 10, -cube->h4, 10 * height - 10 * y);
						glm::vec3 v3(10 * x + 10, -cubes[x + 1][y]->h1, 10 * height - 10 * y + 10);
						glm::vec3 v4(10 * x + 10, -cubes[x + 1][y]->h3, 10 * height - 10 * y);

						{
							std::array<glm::vec3, 3> v{ v4, v2, v1 };
							if (ray.LineIntersectPolygon(v, f))
								if (f >= rayOffset)
									collisions.push_back(ray.origin + f * ray.dir);
						}
						{
							std::array<glm::vec3, 3> v{ v4, v1, v3 };
							if (ray.LineIntersectPolygon(v, f))
								if (f >= rayOffset)
									collisions.push_back(ray.origin + f * ray.dir);
						}
					}
					if (cube->tileFront != -1 && y < height - 1)
					{
						glm::vec3 v1(10 * x, -cube->h3, 10 * height - 10 * y);
						glm::vec3 v2(10 * x + 10, -cube->h4, 10 * height - 10 * y);
						glm::vec3 v4(10 * x + 10, -cubes[x][y + 1]->h2, 10 * height - 10 * y);
						glm::vec3 v3(10 * x, -cubes[x][y + 1]->h1, 10 * height - 10 * y);

						{
							std::array<glm::vec3, 3> v{ v4, v2, v1 };
							if (ray.LineIntersectPolygon(v, f))
								if (f >= rayOffset)
									collisions.push_back(ray.origin + f * ray.dir);
						}
						{
							std::array<glm::vec3, 3> v{ v4, v1, v3 };
							if (ray.LineIntersectPolygon(v, f))
								if (f >= rayOffset)
									collisions.push_back(ray.origin + f * ray.dir);
						}
					}
				}
			}
		}
	}

	if(collisions.size() == 0)
		return glm::vec3(std::numeric_limits<float>::max());

	std::sort(collisions.begin(), collisions.end(), [&ray](const glm::vec3& a, const glm::vec3& b) {
		return glm::distance(a, ray.origin) < glm::distance(b, ray.origin);
		});
	return collisions[0];
}


void Gnd::makeLightmapsUnique(bool silent)
{
	makeTilesUnique();
	cleanLightmaps(silent);
	std::set<int> taken;
	for (Tile* t : tiles)
	{
		if (t->lightmapIndex != -1 && taken.find(t->lightmapIndex) == taken.end())
			taken.insert(t->lightmapIndex);
		else
		{
			Lightmap* l;
			if(t->lightmapIndex == -1)
				l = new Lightmap(this);
			else
				l = new Lightmap(*lightmaps[t->lightmapIndex]);
			t->lightmapIndex = (int)lightmaps.size();
			lightmaps.push_back(l);
		}
	}
	node->getComponent<GndRenderer>()->setChunksDirty();
	node->getComponent<GndRenderer>()->gndShadowDirty = true;

}

void Gnd::makeLightmapsClear()
{
	lightmaps.clear();
	Lightmap* l = new Lightmap(this);
	lightmaps.push_back(l);

	for (Tile* t : tiles)
		t->lightmapIndex = 0;
	node->getComponent<GndRenderer>()->setChunksDirty();
	node->getComponent<GndRenderer>()->gndShadowDirty = true;

}

void Gnd::makeLightmapsDiffRes(int rx, int ry)
{
	this->lightmapWidth = rx;
	this->lightmapHeight = ry;
	for (auto l : lightmaps)
		delete l;
	lightmaps.clear();
	Lightmap* l = new Lightmap(this);
	lightmaps.push_back(l);

	for (Tile* t : tiles)
		t->lightmapIndex = 0;
	node->getComponent<GndRenderer>()->gndShadowDirty = true;
	node->getComponent<GndRenderer>()->setChunksDirty();

}


bool sharp = true;

Gnd::Lightmap* Gnd::getLightmapLeft(const glm::ivec3 &pos, int& side)
{ // z 0 => tileUp, z 1 tileFront, z 2 tileSide
	if(!inMap(glm::ivec2(pos)))
		return nullptr;
	int tileId = -1;
	side = 1; //right
	if (pos.z == 0 && pos.x > 0)
	{
		tileId = cubes[pos.x - 1][pos.y]->tileUp;
		if (cubes[pos.x - 1][pos.y]->tileSide != -1)
		{
			if (sharp)
				return nullptr;
			tileId = cubes[pos.x - 1][pos.y]->tileSide;
			side = 5;//bottom2
		}
	}
	else if (pos.z == 1 && pos.x > 0)
		tileId = cubes[pos.x - 1][pos.y]->tileFront;
	else if (pos.z == 2 && pos.y < height - 1)
		tileId = cubes[pos.x][pos.y + 1]->tileSide;
	if (tileId == -1)
		return nullptr;
	auto tile = tiles[tileId];
	if (tile->lightmapIndex == -1)
		return nullptr;
	return lightmaps[tile->lightmapIndex];
}

Gnd::Lightmap* Gnd::getLightmapRight(const glm::ivec3& pos, int& side)
{ // z 0 => tileUp, z 1 tileFront, z 2 tileSide
	if (!inMap(glm::ivec2(pos)))
		return nullptr;
	side = 0; //left
	int tileId = -1;
	if (pos.z == 0)
	{
		if(pos.x < width - 1)
			tileId = cubes[pos.x + 1][pos.y]->tileUp;
		if (cubes[pos.x][pos.y]->tileSide != -1)
		{
			if (sharp)
				return nullptr;
			tileId = cubes[pos.x][pos.y]->tileSide;
			side = 2; // or 2
		}
	}
	else if (pos.z == 1 && pos.x < width - 1)
		tileId = cubes[pos.x + 1][pos.y]->tileFront;
	else if (pos.z == 2 && pos.y > 0)
		tileId = cubes[pos.x][pos.y - 1]->tileSide;
	if (tileId == -1)
		return nullptr;
	auto tile = tiles[tileId];
	if (tile->lightmapIndex == -1)
		return nullptr;
	return lightmaps[tile->lightmapIndex];
}

Gnd::Lightmap* Gnd::getLightmapTop(const glm::ivec3& pos, int& side)
{ // z 0 => tileUp, z 1 tileFront, z 2 tileSide
	int tileId = -1;
	if (!inMap(glm::ivec2(pos)))
		return nullptr;
	side = 2;
	if (pos.z == 0 && pos.y < height - 1)
	{
		tileId = cubes[pos.x][pos.y + 1]->tileUp;
		if (cubes[pos.x][pos.y]->tileFront != -1)
		{
			if (sharp)
				return nullptr;
			tileId = cubes[pos.x][pos.y]->tileFront;
			side = 2;
		}
	}
	else if (pos.z == 1 && pos.y < height - 1)
	{
		if (sharp)
			return nullptr;
		tileId = cubes[pos.x][pos.y + 1]->tileUp;
		side = 3;
	}
	else if (pos.z == 2)
	{
		if (sharp)
			return nullptr;
		tileId = cubes[pos.x + 1][pos.y]->tileUp;
		side = 0;
	}
	if (tileId == -1)
		return nullptr;
	auto tile = tiles[tileId];
	if (tile->lightmapIndex == -1)
		return nullptr;
	return lightmaps[tile->lightmapIndex];
}

Gnd::Lightmap* Gnd::getLightmapBottom(const glm::ivec3& pos, int& side)
{ // z 0 => tileUp, z 1 tileFront, z 2 tileSide
	if (!inMap(glm::ivec2(pos)))
		return nullptr;
	int tileId = -1;
	side = 3;
	if (pos.z == 0 && pos.y > 0)
	{
		tileId = cubes[pos.x][pos.y - 1]->tileUp;
		if (pos.y < height - 1 && cubes[pos.x][pos.y-1]->tileFront != -1)
		{
			if (sharp)
				return nullptr;
			tileId = cubes[pos.x][pos.y-1]->tileFront;
			side = 3;
		}
	}
	else if (pos.z == 1)
	{
		if (sharp)
			return nullptr;
		tileId = cubes[pos.x][pos.y]->tileUp;
		side = 2;
	}
	else if (pos.z == 2)
	{
		if (sharp)
			return nullptr;
		tileId = cubes[pos.x][pos.y]->tileUp;
		side = 1;
	}
	if (tileId == -1)
		return nullptr;
	auto tile = tiles[tileId];
	if (tile->lightmapIndex == -1)
		return nullptr;
	return lightmaps[tile->lightmapIndex];
}

void Gnd::buildImGui(BrowEdit* browEdit)
{
	ImGui::Text("Gnd");
	char versionStr[10];
	sprintf_s(versionStr, 10, "%04x", version);
	if (ImGui::BeginCombo("Version##gnd", versionStr))
	{
		int prevVersion = version;
		if (ImGui::Selectable("0103", version == 0x0103))
			version = 0x0103;
		if (ImGui::Selectable("0104", version == 0x0104))
			version = 0x0104;
		if (ImGui::Selectable("0105", version == 0x0105))
			version = 0x0105;
		if (ImGui::Selectable("0106", version == 0x0106))
			version = 0x0106;
		if (ImGui::Selectable("0107", version == 0x0107))
			version = 0x0107;
		if (ImGui::Selectable("0108", version == 0x0108))
			version = 0x0108;
		if (ImGui::Selectable("0109", version == 0x0109))
			version = 0x0109;
		if (ImGui::Selectable("0201", version == 0x0201))
			version = 0x0201;
		if (ImGui::Selectable("0202", version == 0x0202))
			version = 0x0202;
		if (ImGui::Selectable("0203", version == 0x0203))
			version = 0x0203;
		if (ImGui::Selectable("0204", version == 0x0204))
			version = 0x0204;
		if (prevVersion != version) {
			auto ga = new GroupAction();

			auto action1 = new GndVersionChangeAction(prevVersion, version);
			ga->addAction(action1);

			if (version < 0x108) {
				auto rsw = browEdit->activeMapView->map->rootNode->getComponent<Rsw>();

				if (rsw && (rsw->water.splitHeight != 1 || rsw->water.splitWidth != 1)) {
					int oldSplitHeight = rsw->water.splitHeight;
					int oldSplitWidth = rsw->water.splitWidth;
					rsw->water.splitHeight = 1;
					rsw->water.splitWidth = 1;
					auto action2 = new WaterSplitChangeAction(rsw->water, oldSplitWidth, oldSplitHeight);
					ga->addAction(action2);
				}
			}

			browEdit->activeMapView->map->doAction(ga, browEdit);
		}
		ImGui::EndCombo();
	}
	ImGui::InputFloat("Tile Scale", &tileScale);
	ImGui::InputInt("Max Texture Length", &maxTexName);
	ImGui::LabelText("Width", "%d", width);
	ImGui::LabelText("Height", "%d", height);
	ImGui::LabelText("lightmapWidth", "%d", lightmapWidth);
	ImGui::LabelText("lightmapHeight", "%d", gridSizeCell);
	ImGui::LabelText("gridSizeCell", "%d", lightmapHeight);

}


void Gnd::makeLightmapBorders(BrowEdit* browEdit, bool silent)
{
	makeLightmapsUnique(silent);

	if (!silent)
		std::cout<< "Fixing borders" << std::endl;

	for (int x = 0; x < width; x++)
	{
		for (int y = 0; y < height; y++)
		{
//			if (!browEdit->activeMapView->map->tileSelection.empty() && std::find(browEdit->activeMapView->map->tileSelection.begin(), browEdit->activeMapView->map->tileSelection.end(), glm::ivec2(x, y)) == browEdit->activeMapView->map->tileSelection.end())
//				continue;

			Gnd::Cube* cube = cubes[x][y];
			for (int i = 0; i < 3; i++)
			{
				if (cube->tileIds[i] == -1)
					continue;
				auto tile = tiles[cube->tileIds[i]];
				if (tile->lightmapIndex == -1)
					continue;
				auto &lightmap = *lightmaps[tile->lightmapIndex];
				//first just expand the texture in case there's no neighbour
				lightmap.expandBorders();

				auto getX = [&](int side, int offset, int index)
				{
					if (side == 0)	return offset;//left
					if (side == 1)	return lightmapWidth - 1 -offset;//right
					if (side == 2)	return index;//top
					if (side == 3)	return index;//bot
					if (side == 5)	return lightmapWidth - 1 -index;//bot
					throw "oops";
				};		
				auto getY = [&](int side, int offset, int index)
				{
					if (side == 0)	return index;//left
					if (side == 1)	return index;//right 7-index???
					if (side == 2)	return offset;//top
					if (side == 3)	return lightmapHeight-1-offset;//bot
					if (side == 5)	return lightmapHeight - 1 -offset;//bot
					throw "oops";
				};

				int side; // left,right,top,down
				auto lightmapLeft = getLightmapLeft(glm::ivec3(x, y, i), side);
				if (lightmapLeft)
					for (int ii = 1; ii < lightmapHeight; ii++)
						lightmap[0][ii] = (*lightmapLeft)[getX(side, 1, ii)][getY(side, 1, ii)];
				auto lightmapRight = getLightmapRight(glm::ivec3(x, y, i), side);
				if (lightmapRight)
					for (int ii = 1; ii < lightmapHeight; ii++)
						lightmap[lightmapWidth-1][ii] = (*lightmapRight)[getX(side, 1, ii)][getY(side, 1, ii)];
				auto lightmapTop = getLightmapTop(glm::ivec3(x, y, i), side);
				if (lightmapTop)
					for (int ii = 1; ii < lightmapWidth; ii++)
						lightmap[ii][lightmapHeight-1] = (*lightmapTop)[getX(side, 1, ii)][getY(side, 1, ii)];
				auto lightmapBottom = getLightmapBottom(glm::ivec3(x, y, i), side);
				if (lightmapBottom)
					for (int ii = 1; ii < lightmapWidth; ii++)
						lightmap[ii][0] = (*lightmapBottom)[getX(side, 1, ii)][getY(side, 1, ii)];
				//TODO: get corner pixels too....
			}
		}
	}
	node->getComponent<GndRenderer>()->setChunksDirty();
	node->getComponent<GndRenderer>()->gndShadowDirty = true;
}

void Gnd::cleanLightmaps(bool silent)
{
	if (!silent)
		std::cout << "Lightmap cleanup, starting with " << lightmaps.size() << " lightmaps" << std::endl;
	
	std::map<unsigned int, std::vector<int>> light2lightmapIndex;
	std::map<int, unsigned short> oldIndex2newIndex;
	std::vector<Lightmap*> newLightmaps;
	
	for (int i = 0; i < (int)lightmaps.size(); i++)
	{
		unsigned int hash = lightmaps[i]->hash();
		bool found = false;
	
		if (light2lightmapIndex.find(hash) != light2lightmapIndex.end()) {
			for (const auto ii : light2lightmapIndex[hash]) {
				if ((*lightmaps[i]) == (*lightmaps[ii])) {
					oldIndex2newIndex[i] = oldIndex2newIndex[ii];
					found = true;
					break;
				}
			}
		}
	
		if (!found) {
			light2lightmapIndex[hash].push_back(i);
			oldIndex2newIndex[i] = (unsigned short)newLightmaps.size();
			newLightmaps.push_back(new Lightmap(*lightmaps[i]));
		}
	}
	
	for (int i = 0; i < (int)lightmaps.size(); i++)
		delete lightmaps[i];
	
	lightmaps.clear();
	
	for (int i = 0; i < (int)newLightmaps.size(); i++) {
		lightmaps.push_back(newLightmaps[i]);
	}
	
	for (auto tile : tiles) {
		tile->lightmapIndex = oldIndex2newIndex[tile->lightmapIndex];
	}

	if (!silent)
		std::cout<< "Lightmap cleanup, ending with " << lightmaps.size() << " lightmaps" << std::endl;

	node->getComponent<GndRenderer>()->setChunksDirty();
	node->getComponent<GndRenderer>()->gndShadowDirty = true;
}


void Gnd::makeLightmapsSmooth(BrowEdit* browEdit)
{
	makeTilesUnique();
	makeLightmapsUnique();
	makeLightmapBorders(browEdit);
	std::cout << "Smoothing..." << std::endl;
	for (int x = 0; x < width; x++)
	{
		for (int y = 0; y < height; y++)
		{
			Gnd::Cube* cube = cubes[x][y];
			int tileId = cube->tileUp;
			if (tileId == -1)
				continue;
			Gnd::Tile* tile = tiles[tileId];
			assert(tile && tile->lightmapIndex != -1);
			Gnd::Lightmap* lightmap = lightmaps[tile->lightmapIndex];

			char newData[64];

			for (int xx = 1; xx < 7; xx++)
			{
				for (int yy = 1; yy < 7; yy++)
				{
					int total = 0;
					for (int xxx = xx - 1; xxx <= xx + 1; xxx++)
						for (int yyy = yy - 1; yyy <= yy + 1; yyy++)
							total += lightmap->data[xxx + 8 * yyy];
					newData[xx + 8 * yy] = total / 9;
				}
			}
			memcpy(lightmap->data, newData, 64 * sizeof(char));
		}
	}
	makeLightmapBorders(browEdit);
	node->getComponent<GndRenderer>()->setChunksDirty();
	node->getComponent<GndRenderer>()->gndShadowDirty = true;
}

//TODO: this method only removes unused tiles
//test to see if duplicate tiles can also be removed
void Gnd::cleanTiles(bool silent)
{
	if (!silent)
		std::cout << "Tiles cleanup, starting with " << tiles.size() << " tiles" << std::endl;
	std::set<int> used;
	for (int y = 0; y < height; y++)
		for (int x = 0; x < width; x++)
			for(int i = 0; i < 3; i++)
				if(cubes[x][y]->tileIds[i] != -1)
					used.insert(cubes[x][y]->tileIds[i]);
	if (!silent)
		std::cout << "Made list of used tiles..." <<used.size()<< std::endl;

	std::list<std::size_t> toRemove;
	for (std::size_t i = 0; i < tiles.size(); i++)
		if (used.find((int)i) == used.end())
			toRemove.push_back(i);
	toRemove.reverse();
	
	if (!silent)
		std::cout << "Made list of unused tiles..." << toRemove.size()<<std::endl;

	//TODO: make an array of tiles.size() long, initialize at 0. loop through toRemove, and increase values in array to be the amount to lower. Then use as lookup

	for (std::size_t i : toRemove)
	{
		tiles.erase(tiles.begin() + i);
		for (int y = 0; y < height; y++)
			for (int x = 0; x < width; x++)
				for(int ii = 0; ii < 3; ii++)
					if (cubes[x][y]->tileIds[ii] > (int)i)
						cubes[x][y]->tileIds[ii]--;
	}

	if (!silent)
		std::cout<< "Tiles cleanup, ending with " << tiles.size() << " tiles" << std::endl;
}

void Gnd::removeUnusedTextures(BrowEdit* browEdit)
{
	int oldSize = (int)textures.size();

	std::set<int> used;

	for (int y = 0; y < height; y++) {
		for (int x = 0; x < width; x++) {
			auto cube = cubes[x][y];

			for (int i = 0; i < 3; i++) {
				if (cube->tileIds[i] == -1)
					continue;

				auto tile = tiles[cube->tileIds[i]];

				if (tile->textureIndex == -1)
					continue;

				used.insert(tile->textureIndex);
			}
		}
	}

	std::vector<int> toDelete;
	for (int i = (int)textures.size() - 1; i >= 0; i--) {
		if (used.count(i)) continue;

		toDelete.push_back(i);
	}

	if (toDelete.size() > 0) {
		auto ga = new GroupAction();

		for (auto index : toDelete) {
			std::cout << "Removed " << textures[index]->file << " (id: " << index << ")" << std::endl;
			ga->addAction(new GndTextureDelAction(index));
		}

		browEdit->activeMapView->map->doAction(ga, browEdit);
	}

	std::cout << "Removed " << (oldSize - (int)textures.size()) << " texture(s)" << std::endl;
}

void Gnd::recalculateNormals()
{
	for (int x = 0; x < width; x++)
		for (int y = 0; y < height; y++)
			cubes[x][y]->calcNormal();

	for (int x = 0; x < width; x++)
		for (int y = 0; y < height; y++)
			cubes[x][y]->calcNormals(this, x, y);
}

void Gnd::flattenTiles(Map* map, BrowEdit* browEdit, const std::vector<glm::ivec2>& tiles)
{
	auto action = new CubeHeightChangeAction<Gnd, Gnd::Cube>(this, tiles);
	float avg = 0;
	for (auto& t : map->tileSelection)
		for (int i = 0; i < 4; i++)
			avg += cubes[t.x][t.y]->heights[i];
	avg /= map->tileSelection.size() * 4;
	for (auto& t : map->tileSelection)
		for (int i = 0; i < 4; i++)
			cubes[t.x][t.y]->heights[i] = avg;
	action->setNewHeights(this, tiles);
	map->doAction(action, browEdit);
	node->getComponent<GndRenderer>()->setChunksDirty();
}

void Gnd::flattenTiles_Brow1(Map* map, BrowEdit* browEdit, const std::vector<glm::ivec2>& tiles)
{
	// Ensure the selection is rectangular
	glm::ivec2 min(width, height);
	glm::ivec2 max(-1, -1);
	
	for (auto t : tiles)
	{
		min.x = glm::min(t.x, min.x);
		min.y = glm::min(t.y, min.y);
	
		max.x = glm::max(t.x, max.x);
		max.y = glm::max(t.y, max.y);
	}
	
	std::vector<glm::ivec2> tiles2;
	
	for (int x = min.x; x <= max.x; x++)
		for (int y = min.y; y <= max.y; y++)
			tiles2.push_back(glm::ivec2(x, y));
	
	auto action = new CubeHeightChangeAction<Gnd, Gnd::Cube>(this, tiles2);
	glm::ivec2 offsets[] = { glm::ivec2(1, 0), glm::ivec2(0, 0) ,glm::ivec2(1, -1), glm::ivec2(0, -1) };
	
	auto gndRenderer = node->getComponent<GndRenderer>();

	for (int tx = min.x; tx < max.x; tx++) {
		for (int ty = min.y + 1; ty <= max.y; ty++) {
			float height = cubes[tx][ty]->heights[1];

			for (int i = 0; i < 4; i++) {
				cubes[tx + offsets[i].x][ty + offsets[i].y]->heights[i] = height;
			}
		}
	}
	
	node->getComponent<GndRenderer>()->setChunksDirty();
	action->setNewHeights(this, tiles2);
	map->doAction(action, browEdit);
	node->getComponent<GndRenderer>()->setChunksDirty();
}

void Gnd::smoothTiles(Map* map, BrowEdit* browEdit, const std::vector<glm::ivec2>& tiles, int axis)
{
	auto action = new CubeHeightChangeAction<Gnd, Gnd::Cube>(this, tiles);
	glm::ivec2 offsets[] = {glm::ivec2(0, 0), glm::ivec2(1, 0) ,glm::ivec2(0, 1), glm::ivec2(1, 1)};


	auto gndRenderer = node->getComponent<GndRenderer>();
	std::vector<std::vector<std::pair<float,int>>> heights;
	heights.resize(width + 1, std::vector<std::pair<float, int>>());
	for (int x = 0; x <= width; x++)
		heights[x].resize(height + 1);
	for (int x = 0; x < width; x++)
		for (int y = 0; y < height; y++)
			for (auto i = 0; i < 4; i++)
			{
				if (std::find(tiles.begin(), tiles.end(), glm::ivec2(x, y)) == tiles.end())
					continue;

				heights[x + offsets[i].x][y + offsets[i].y].first += cubes[x][y]->heights[i];
				heights[x + offsets[i].x][y + offsets[i].y].second++;
			}


	for (auto t : tiles)
	{
		for(int i = 0; i < 4; i++)
		{
			cubes[t.x][t.y]->heights[i] = 0;
			int count = 0;
			for (int x = -1; x <= 1; x++)
			{
				for (int y = -1; y <= 1; y++)
				{
					if ((axis & 1) == 0 && x != 0)
						continue;
					if ((axis & 2) == 0 && y != 0)
						continue;
					if (t.x + x + offsets[i].x >= 0 && t.x + x +offsets[i].x <= width && t.y + y + offsets[i].y >= 0 && t.y + y + offsets[i].y <= height)
					{
						//if (std::find(tiles.begin(), tiles.end(), glm::ivec2(t.x + x + offsets[i].x, t.y + y + offsets[i].y)) == tiles.end())
						//	continue;

						if (heights[t.x + x + offsets[i].x][t.y + y + offsets[i].y].second > 0)
						{
							cubes[t.x][t.y]->heights[i] += heights[t.x + x + offsets[i].x][t.y + y + offsets[i].y].first / heights[t.x + x + offsets[i].x][t.y + y + offsets[i].y].second;
							count++;
						}
					}
				}
			}
			if(count > 0)
				cubes[t.x][t.y]->heights[i] /= count;
		}
	}
	node->getComponent<GndRenderer>()->setChunksDirty();
	action->setNewHeights(this, tiles);
	map->doAction(action, browEdit);
	node->getComponent<GndRenderer>()->setChunksDirty();
}

void Gnd::smoothTiles_Brow1(Map* map, BrowEdit* browEdit, const std::vector<glm::ivec2>& tiles)
{
	// Ensure the selection is rectangular
	glm::ivec2 min(width, height);
	glm::ivec2 max(-1, -1);

	for (auto t : tiles)
	{
		min.x = glm::min(t.x, min.x);
		min.y = glm::min(t.y, min.y);

		max.x = glm::max(t.x, max.x);
		max.y = glm::max(t.y, max.y);
	}

	std::vector<glm::ivec2> tiles2;

	for (int x = min.x; x <= max.x; x++)
		for (int y = min.y; y <= max.y; y++)
			tiles2.push_back(glm::ivec2(x, y));

	auto action = new CubeHeightChangeAction<Gnd, Gnd::Cube>(this, tiles2);
	glm::ivec2 offsets[] = { glm::ivec2(0, 0), glm::ivec2(1, 0) ,glm::ivec2(0, 1), glm::ivec2(1, 1) };

	auto gndRenderer = node->getComponent<GndRenderer>();
	std::vector<std::vector<std::pair<float, int>>> heights;
	heights.resize(width + 1, std::vector<std::pair<float, int>>());
	for (int x = 0; x <= width; x++)
		heights[x].resize(height + 1);

	for (int x = min.x; x <= max.x; x++)
		for (int y = min.y; y <= max.y; y++)
			for (auto i = 0; i < 4; i++)
			{
				heights[x + offsets[i].x][y + offsets[i].y].first += cubes[x][y]->heights[i];
				heights[x + offsets[i].x][y + offsets[i].y].second++;
			}

	for (int tx = min.x + 1; tx <= max.x; tx++) {
		for (int ty = min.y + 1; ty <= max.y; ty++) {
			float total = 0;
			int count = 0;

			for (int x = -1; x <= 1; x++) {
				for (int y = -1; y <= 1; y++) {
					total += heights[tx + x][ty + y].first / heights[tx + x][ty + y].second;
					count++;
				}
			}

			if (count == 0)
				continue;

			total /= count;

			for (int i = 0; i < 4; i++) {
				cubes[tx - offsets[i].x][ty - offsets[i].y]->heights[i] = total;
			}
		}
	}

	node->getComponent<GndRenderer>()->setChunksDirty();
	action->setNewHeights(this, tiles2);
	map->doAction(action, browEdit);
	node->getComponent<GndRenderer>()->setChunksDirty();
}

void Gnd::increaseTileHeight(Map* map, BrowEdit* browEdit, const std::vector<glm::ivec2>& tiles, float increment)
{
	auto action = new CubeHeightChangeAction<Gnd, Gnd::Cube>(this, tiles);

	for (auto t : tiles)
	{
		for (int i = 0; i < 4; i++)
			cubes[t.x][t.y]->heights[i] += increment;
	}

	auto gndRenderer = node->getComponent<GndRenderer>();

	action->setNewHeights(this, tiles);
	map->doAction(action, browEdit);
	node->getComponent<GndRenderer>()->setChunksDirty();
}

void Gnd::addRandomHeight(Map* map, BrowEdit* browEdit, const std::vector<glm::ivec2>& tiles, float min, float max)
{
	auto action = new CubeHeightChangeAction<Gnd, Gnd::Cube>(this, tiles);
	auto gndRenderer = node->getComponent<GndRenderer>();
	for (auto tile : tiles)
	{
		for (int i = 0; i < 4; i++)
			cubes[tile.x][tile.y]->heights[i] -= min + (rand() / (RAND_MAX / (max-min)));
		gndRenderer->setChunkDirty(tile.x, tile.y);
	}
	action->setNewHeights(this, tiles);
	map->doAction(action, browEdit);
}

void Gnd::connectHigh(Map* map, BrowEdit* browEdit, const std::vector<glm::ivec2>& tiles)
{
	auto action = new CubeHeightChangeAction<Gnd, Gnd::Cube>(this, tiles);
	auto gndRenderer = node->getComponent<GndRenderer>();
	for (auto t : tiles)
		for (int i = 0; i < 4; i++)
		{
			float h = 9999999;
			for (int ii = 0; ii < 4; ii++)
				if(inMap(glm::ivec2(t.x + connectInfo[i][ii].x, t.y + connectInfo[i][ii].y)))
					h = glm::min(h, cubes[t.x + connectInfo[i][ii].x][t.y + connectInfo[i][ii].y]->heights[connectInfo[i][ii].z]);
			cubes[t.x][t.y]->heights[connectInfo[i][0].z] = h;
			gndRenderer->setChunkDirty(t.x, t.y);
		}
	action->setNewHeights(this, tiles);
	map->doAction(action, browEdit);
}

void Gnd::connectLow(Map* map, BrowEdit* browEdit, const std::vector<glm::ivec2>& tiles)
{
	auto action = new CubeHeightChangeAction<Gnd, Gnd::Cube>(this, tiles);
	auto gndRenderer = node->getComponent<GndRenderer>();
	for (auto t : tiles)
		for (int i = 0; i < 4; i++)
		{
			float h = -9999999;
			for (int ii = 0; ii < 4; ii++)
				if (inMap(glm::ivec2(t.x + connectInfo[i][ii].x, t.y + connectInfo[i][ii].y)))
					h = glm::max(h, cubes[t.x + connectInfo[i][ii].x][t.y + connectInfo[i][ii].y]->heights[connectInfo[i][ii].z]);
			cubes[t.x][t.y]->heights[connectInfo[i][0].z] = h;
			gndRenderer->setChunkDirty(t.x, t.y);
		}
	action->setNewHeights(this, tiles);
	map->doAction(action, browEdit);
}


void Gnd::perlinNoise(const std::vector<glm::ivec2>& tiles)
{
	auto action = new CubeHeightChangeAction<Gnd, Gnd::Cube>(this, tiles);
	auto gndRenderer = node->getComponent<GndRenderer>();

	FastNoiseLite noise;
	noise.SetNoiseType(FastNoiseLite::NoiseType::NoiseType_Perlin);
	noise.SetFractalType(FastNoiseLite::FractalType::FractalType_FBm);
	noise.SetFractalOctaves(5);
	noise.SetSeed(0);

	for (auto tile : tiles)
	{
		for (int i = 0; i < 4; i++)
		{
			float x = (float)(tile.x + i % 2);
			float y = (float)(tile.y + i / 2);
			cubes[tile.x][tile.y]->heights[i] -= 1000 * noise.GetNoise(x,y);
		}
		gndRenderer->setChunkDirty(tile.x, tile.y);
	}
	action->setNewHeights(this, tiles);
//	map->doAction(action, browEdit);
}

void Gnd::makeTilesUnique()
{
	std::set<int> taken;
	for (int y = 0; y < height; y++)
	{
		for (int x = 0; x < width; x++)
		{
			for (int c = 0; c < 3; c++)
			{
				if (cubes[x][y]->tileIds[c] == -1)
					continue;
				if (taken.find(cubes[x][y]->tileIds[c]) == taken.end())
					taken.insert(cubes[x][y]->tileIds[c]);
				else
				{
					Tile* t = new Tile(*tiles[cubes[x][y]->tileIds[c]]);
					cubes[x][y]->tileIds[c] = (int)tiles.size();
					tiles.push_back(t);
				}
			}
		}
	}
}


void Gnd::removeZeroHeightWalls()
{
	int count = 0;
	for (auto x = 0; x < cubes.size(); x++)
	{
		for (auto y = 0; y < cubes[x].size(); y++)
		{
			Gnd::Cube* cube = cubes[x][y];
			if (cube->tileSide != -1 && x < width - 1)
			{
				if (cube->h2 == cubes[x + 1][y]->h1 &&
					cube->h4 == cubes[x + 1][y]->h3)
				{
					cube->tileSide = -1;
					count++;
				}
			}
			if (cube->tileFront != -1 && y < height - 1)
			{
				if (cube->h3 == cubes[x][y + 1]->h1 &&
					cube->h4 == cubes[x][y + 1]->h2)
				{
					cube->tileFront = -1;
					count++;
				}
			}
		}
	}
	std::cout << "Removed " << count << " walls" << std::endl;
}







Gnd::Texture::Texture()
{
	//texture = nullptr;
}

Gnd::Texture::~Texture()
{
	//if (texture)
	//	delete[] texture; //TODO: resource manager
	//texture = nullptr;
}

void Gnd::Cube::calcNormal()
{
	/*
		3----4
		|\   |
		| \  |
		|  \ |
		|   \|
		1----2
	*/
	glm::vec3 v1(0, h1, 0);
	glm::vec3 v2(10, h2, 0);
	glm::vec3 v3(0, h3, 10);
	glm::vec3 v4(10, h4, 10);

	glm::vec3 normal1 = glm::normalize(glm::cross(v2 - v1, v3 - v1));
	glm::vec3 normal2 = glm::normalize(glm::cross(v3 - v4, v2 - v4));
	normal = normal1 + normal2;

	// Default values if the vertex is not connected to another tile.
	normalsDefault[0] = normal1;
	normalsDefault[1] = normal;
	normalsDefault[2] = normal;
	normalsDefault[3] = normal1;	// Using normal1 here is intended, it's just how it is in the client

	// Values used when calculating with adjacent normals
	normalsForCalc[0] = normal1;
	normalsForCalc[1] = normal;
	normalsForCalc[2] = normal;
	normalsForCalc[3] = normal2;

	// Do not normalize "normal" before assining it above; otherwise the normals' weight won't match when computing them together in calcNormals()
	normal = glm::normalize(normal);

	for (int i = 0; i < 4; i++)
		normals[i] = normalsDefault[i];
}


void Gnd::Cube::calcNormals(Gnd* gnd, int x, int y)
{
	for (int i = 0; i < 4; i++)
	{
		normals[i] = normalsDefault[i];
		float h = heights[i];

		for (int ii = 1; ii < 4; ii++)
		{
			int xx = (ii % 2) * ((i % 2 == 0) ? -1 : 1);
			int yy = (ii / 2) * (i < 2 ? -1 : 1);
			if (gnd->inMap(glm::ivec2(x + xx, y + yy))) {
				// ci is the matching corner index in the cube we're testing against
				int ci = (i + ii * (1 - 2 * (i & 1))) & 3;

				// If the height of the two vertexes doesn't match perfectly, the normals are not added
				if (gnd->cubes[x + xx][y + yy]->heights[ci] != h)
					continue;

				normals[i] += gnd->cubes[x + xx][y + yy]->normalsForCalc[ci];
			}
		}

		normals[i] = glm::normalize(normals[i]);
	}
}

bool Gnd::Cube::sameHeight(const Cube& other) const
{
	for (int i = 0; i < 4; i++)
		if (glm::abs(heights[i] - heights[0]) > 0.01f || glm::abs(other.heights[i] - heights[0]) > 0.01f)
			return false;
	return true;
}



std::vector<glm::vec3> Gnd::getMapQuads()
{
	std::vector<glm::vec3> quads;

	for (int x = 0; x < width; x++)
	{
		for (int y = 0; y < height; y++)
		{
			auto cube = cubes[x][y];
			if (cube->tileUp != -1)
			{
				quads.push_back(glm::vec3((x + 0) * 10, -cube->heights[2], 10 * height - (y + 1) * 10 + 10));//1
				quads.push_back(glm::vec3((x + 0) * 10, -cube->heights[0], 10 * height - (y + 0) * 10 + 10));//2
				quads.push_back(glm::vec3((x + 1) * 10, -cube->heights[1], 10 * height - (y + 0) * 10 + 10));//3
				quads.push_back(glm::vec3((x + 1) * 10, -cube->heights[3], 10 * height - (y + 1) * 10 + 10));//4
			}
			if (cube->tileSide != -1 && y < height-1)
			{
				quads.push_back(glm::vec3(10 * x, -cube->h3, 10 * height - 10 * y));//1
				quads.push_back(glm::vec3(10 * x + 10, -cube->h4, 10 * height - 10 * y));//2
				quads.push_back(glm::vec3(10 * x + 10, -cubes[x][y + 1]->h2, 10 * height - 10 * y));//3
				quads.push_back(glm::vec3(10 * x, -cubes[x][y + 1]->h1, 10 * height - 10 * y));//4
			}
			if (cube->tileFront != -1 && x < width - 1)
			{
				quads.push_back(glm::vec3(10 * x + 10, -cube->h2, 10 * height - 10 * y + 10));//1
				quads.push_back(glm::vec3(10 * x + 10, -cube->h4, 10 * height - 10 * y));//2
				quads.push_back(glm::vec3(10 * x + 10, -cubes[x + 1][y]->h3, 10 * height - 10 * y));//3
				quads.push_back(glm::vec3(10 * x + 10, -cubes[x + 1][y]->h1, 10 * height - 10 * y + 10));//4
			}
		}
	}
	return quads;
}

const unsigned int Gnd::Lightmap::hash() const
{
#define POLY 0x82f63b78
	const int precision = 8;
	unsigned int crc = ~0;
	int size = gnd->lightmapWidth * gnd->lightmapHeight * 4;
	if (size < 4)
		return 0;
	for (int i = 0; i < size; i++) {
		crc ^= data[i];
		crc = crc & 1 ? (crc >> 1) ^ POLY : crc >> 1;
	}
	return ~crc;
}


const unsigned char Gnd::Tile::hash() const
{
#define POLY 0x82f63b78
	unsigned char crc = ~0;
	for (int i = 0; i < sizeof(Tile); i++) {
		crc ^= ((char*)this)[i];
		for (int k = 0; k < 8; k++)
			crc = crc & 1 ? (crc >> 1) ^ POLY : crc >> 1;
	}
	return ~crc;
}

bool Gnd::Lightmap::operator==(const Lightmap& other) const
{
	if (!data || !other.data)
		return false;
	return memcmp(data, other.data, gnd->lightmapWidth*gnd->lightmapHeight*4) == 0;
}

void Gnd::Lightmap::expandBorders()
{
	const int w = gnd->lightmapWidth;
	const int h = gnd->lightmapHeight;
	const int o = gnd->lightmapOffset();
	for (int i = 0; i < w; i++)
	{
		data[w * 0 + i] = data[w * 1 + i]; //top
		data[w * (h-1) + i] = data[w * (h-2) + i]; //bottom
		for (int c = 0; c < 3; c++)
		{
			data[o + 3 * (w * 0 + i) + c] = data[o + 3 * (w * 1 + i) + c]; //top
			data[o + 3 * (w * (h-1) + i) + c] = data[o + 3 * (w * (h-2) + i) + c]; //bottom
		}
	}
	for (int i = 0; i < gnd->lightmapHeight; i++)
	{
		data[w * i + 0] = data[w * i + 1]; //left
		data[w * i + 7] = data[w * i + 6]; //right
		for (int c = 0; c < 3; c++)
		{
			data[o + 3 * (w * i + 0) + c] = data[o + 3 * (w * i + 1) + c]; //left
			data[o + 3 * (w * i + (w-1)) + c] = data[o + 3 * (w * i + (w-2)) + c]; //right
		}
	}
	//corners
	data[w * 0 + 0] = data[w * 1 + 1]; //topleft
	data[w * 0 + (w-1)] = data[w * 1 + (w-2)]; //topright
	data[w * (h-1) + 0] = data[w * (h-2) + 1]; //bottomleft
	data[w * (h-1) + (w-1)] = data[w * (h - 2) + (w - 2)]; //bottomright
	for (int c = 0; c < 3; c++)
	{
		data[o + 3 * (w * 0 + 0) + c] = data[o + 3 * (w * 1 + 1) + c]; //topleft
		data[o + 3 * (w * 0 + (w-1)) + c] = data[o + 3 * (w * 1 + 6) + c]; //topright
		data[o + 3 * (w * (h-1) + 0) + c] = data[o + 3 * (w * (h-2) + 1) + c]; //bottomleft
		data[o + 3 * (w * (h-1) + (w-1)) + c] = data[o + 3 * (w * (h-2) + (w-2)) + c]; //bottomright
	}
}


bool Gnd::Tile::operator==(const Gnd::Tile& o) const
{
	return	v1 == o.v1 &&
		v2 == o.v2 &&
		v3 == o.v3 &&
		v4 == o.v4 &&
		textureIndex == o.textureIndex &&
		lightmapIndex == o.lightmapIndex &&
		color == o.color;
}






glm::vec3 Gnd::getPos(int x, int y, int index)
{
	auto cube = cubes[x][y];
	if (index == 0)
		return glm::vec3((x + 0) * 10, -cube->heights[0], 10 * height - (y + 0) * 10 + 10);//2
	if (index == 1)
		return glm::vec3((x + 1) * 10, -cube->heights[1], 10 * height - (y + 0) * 10 + 10);//3
	if(index == 2)
		return glm::vec3((x + 0) * 10, -cube->heights[2], 10 * height - (y + 1) * 10 + 10);//1
	if(index == 3)
		return glm::vec3((x + 1) * 10, -cube->heights[3], 10 * height - (y + 1) * 10 + 10);//4

	return glm::vec3(0, 0,0);
}

float Gnd::getHeight(float x, float z)
{
	const float zoom = 5;
	//	1. cell 의 결정
	int MapCenterX = (int)((x + (width)*zoom / 2) / zoom);
	int MapCenterY = (int)((z + (height)*zoom / 2) / zoom);

	if (!inMap(glm::ivec2(MapCenterX, MapCenterY)))
		return 0;

	//	2. cell 의 정보 얻기
	auto cell = cubes[MapCenterX][MapCenterY];

	//	3. 좌우 중점계산
	float ofsX = (x + (width)*zoom / 2) - MapCenterX * zoom;
	float ofsY = (z + (height)*zoom / 2) - MapCenterY * zoom;
	float leftY, rightY;

	leftY = cell->heights[0] + ((cell->heights[2] - cell->heights[0]) * ofsY) / zoom;
	rightY = cell->heights[1] + ((cell->heights[3] - cell->heights[1]) * ofsY) / zoom;

	return leftY + ((rightY - leftY) * ofsX) / zoom;
}