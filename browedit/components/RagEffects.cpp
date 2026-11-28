#include "RagEffects.h"
#include <browedit/components/Gat.h>
#include <browedit/components/Gnd.h>
#include <browedit/util/FileIO.h>

#include <Windows.h>
#include <iostream>
#include <format>
#include <json.hpp>

RagEffects::RagEffects() {
	_libModule = LoadLibraryA("RagEffects.dll");

	if (_libModule == nullptr) {
		_libModule = LoadLibraryA("data\\RagEffects.dll");
	}

	if (_libModule == nullptr) {
		std::cerr << "Failed to load RagEffects.dll. Error: " << GetLastError() << std::endl;
		return;
	}

	GetObjectCount = reinterpret_cast<GetObjectCount_t>(GetProcAddress(_libModule, "GetObjectCount"));
	GetDefaultLifetime = reinterpret_cast<GetDefaultLifetime_t>(GetProcAddress(_libModule, "GetDefaultLifetime"));
	LaunchEffect = reinterpret_cast<LaunchEffect_t>(GetProcAddress(_libModule, "LaunchEffect"));
	SendCommand = reinterpret_cast<SendCommand_t>(GetProcAddress(_libModule, "SendCommand"));
	RegisterEngineCallbacks = reinterpret_cast<RegisterEngineCallbacks_t>(GetProcAddress(_libModule, "RegisterEngineCallbacks"));
	RegisterGameModeCallbacks = reinterpret_cast<RegisterGameModeCallbacks_t>(GetProcAddress(_libModule, "RegisterGameModeCallbacks"));
	GetResourceNames = reinterpret_cast<GetResourceNames_t>(GetProcAddress(_libModule, "GetResourceNames"));

	SendCommand(RagEffectsCommands::C_INIT, 0);

	s_activeInstance = this;

	_engineCallbacks.FreeData = [](uint8_t* data) {
		s_activeInstance->OnFreeData(data);
	};

	_engineCallbacks.GetData = [](int mode, const char* path, uint32_t* outSize) {
		return s_activeInstance->OnGetData(mode, path, outSize);
	};

	RegisterEngineCallbacks(&_engineCallbacks);
}

RagEffects::~RagEffects() {
	if (_libModule) {
		FreeLibrary(_libModule);
	}
}

void RagEffects::OnFreeData(uint8_t* data) {
	delete[] data;
}

uint8_t* RagEffects::OnGetData(int mode, const char* path, uint32_t* outSize) {
	std::string path_s = "data\\" + std::string(path);

	std::istream* is = util::FileIO::open(path_s);
	*outSize = 0;

	if (!is) {
		if (missingResources.find(path_s) == missingResources.end()) {
			std::cerr << "OnGetData: Could not open " << path_s << std::endl;
			missingResources.insert(path_s);
		}
		return nullptr;
	}

	is->seekg(0, std::ios_base::end);
	std::size_t len = is->tellg();

	char* buffer = new char[len];
	is->seekg(0, std::ios_base::beg);
	is->read(buffer, len);
	delete is;

	*outSize = (std::uint32_t)len;
	return reinterpret_cast<uint8_t*>(buffer);
}

bool RagEffects::GetGroundVertics(Gat& gat, Gnd& gnd, glm::vec3 nwvert[], int cx, int cy) {
	int gndX = cx >> 1;
	int gndY = cy >> 1;

	if (!gnd.inMap(glm::vec2(gndX, gndY)) || !gat.inMap(glm::vec2(cx, cy)))
		return false;

	const float zoom = 10;

	int gndHalfWidth = gnd.width / 2;
	int gndHalfHeight = gnd.height / 2;

	nwvert[0].x = (gndX - gndHalfWidth) * zoom;
	nwvert[0].z = (gndY - gndHalfHeight) * zoom;

	nwvert[1].x = (gndX - gndHalfWidth + 1) * zoom;
	nwvert[1].z = (gndY - gndHalfHeight) * zoom;

	nwvert[2].x = (gndX - gndHalfWidth) * zoom;
	nwvert[2].z = (gndY - gndHalfHeight + 1) * zoom;

	nwvert[3].x = (gndX - gndHalfWidth + 1) * zoom;
	nwvert[3].z = (gndY - gndHalfHeight + 1) * zoom;

	auto cell = gat.cubes[cx][cy];

	for (int i = 0; i < 4; i++) {
		nwvert[i].y = cell->heights[i];
	}

	return true;
}

void RagEffects::loadJsonData() {
	if (json_loaded)
		return;

	auto effects = util::FileIO::getJson("data\\effects\\effects.json");
	effectInfos.reserve(effects.size());

	for (auto it = effects.begin(); it != effects.end(); ++it) {
		int id = std::stoi(it.key());

		auto effectInfo = &effectInfos[id];
		effectInfo->identifier = it.value().value("id", "");
		effectInfo->desc = it.value().value("desc", "");
	}

	json_loaded = true;
}

std::string RagEffects::effectIdToIdentifier(int id) {
	if (!json_loaded) {
		loadJsonData();
	}

	if (auto it = effectInfos.find(id); it != effectInfos.end()) {
		EffectInfo& info = it->second;
		return info.identifier;
	}

	return std::format("EF_UNK_{}", id);
}

std::string RagEffects::effectIdToDesc(int id) {
	if (!json_loaded) {
		loadJsonData();
	}

	if (auto it = effectInfos.find(id); it != effectInfos.end()) {
		EffectInfo& info = it->second;
		return info.desc;
	}

	return "";
}

std::vector<std::string> RagEffects::getResourceNames() {
	unsigned char data[1024];

	int total = GetResourceNames(data);
	int offset = 0;

	std::vector<std::string> resources;

	for (int i = 0; i < total; i++) {
		int len = *reinterpret_cast<int*>(data + offset);
		offset += 4;

		std::string r = util::iso_8859_1_to_utf8(std::string(reinterpret_cast<char*>(data + offset), len));
		offset += len + 1;
		resources.push_back(r);
	}

	return resources;
}