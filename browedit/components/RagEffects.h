#pragma once

#include <browedit/util/Singleton.h>
#include <glm/gtc/matrix_transform.hpp>
#include <Windows.h>
#include <unordered_map>
#include <unordered_set>

#include "Component.h"
class Gat;
class Gnd;

class RagEffects : public Component, public util::Singleton<RagEffects>
{
public:
	enum RagEffectsCommands {
		C_DESTROY_OBJECT = 0,
		C_SET_CAMERA_DATA = 1,
		C_SET_VIEW_PROJECTION_MAT = 2,
		C_SET_BROWEDIT_CENTER = 4,
		C_SET_VIEWPORT_SIZE = 5,
		C_LAUNCH_EFFECT = 6,
		C_UPDATE_OBJECT_POS = 7,
		C_INIT = 8,
		C_SET_VIEW_MAT_INVERSE = 9,
		C_SET_STR_OFFSET_MULT = 10,
		C_SET_VIEW_MAT = 11,
		C_CLEAR_WORLD = 12,
		C_RENDER = 13,
		C_ON_PROGRESS = 14,
		C_CREATE_GAMEMODE = 16,
		C_SET_ACTIVE_GAMEMODE = 17,
		C_DESTROY_GAMEMODE = 18,
		C_DISABLE_RENDER = 20,
	};

	enum RequestType {
		REQUEST_GAT_HEIGHT = 0,
		REQUEST_GND_HEIGHT = 1,
		REQUEST_SERVER_COORD = 2,
		REQUEST_GND_VERTICES = 3,
		REQUEST_RESOURCE = 4,
	};

	enum GL_RenderFlags {
		DepthWrite = 1 << 0,
		Wrap = 1 << 1,
		Blend = 1 << 2,
		One_One = 1 << 3,
		SrcAlpha_OneMinusSrcAlpha = 1 << 4,
		DiscardBlack = 1 << 5,
		AlphaBlend = 1 << 6,
		DisableDepthTest = 1 << 7,
	};

	#pragma pack(push, 1)
	struct RenderQueue {
		uint32_t type;
		uint32_t flags;
		float discardValue;
		int comparisonFunc;
		uint32_t commandCount;
		uint32_t numVertices;
	};

	struct RenderCommandData {
		std::int32_t vertexCount;
		std::uint32_t indexCount;
		std::uint16_t depthFlags;
		std::uint16_t unknown_0016;
		std::uint32_t sourceBlend;
		std::uint32_t destinationBlend;
		std::uint32_t textureId;
		std::uint32_t primitiveType;
		void* vertices;
		void* texture;
		void* indices;
	};

	struct RenderVertex {
		float x;
		float y;
		float z;
		float rhw;
		std::uint32_t diffuse;
		std::uint32_t specular;
		float u;
		float v;
	};

	struct UpdatePositionCmd {
		unsigned int id;
		glm::vec3 position;
	};
	#pragma pack(pop)

	struct EngineCallbacks {
		void(* FreeData)(uint8_t* data);
		uint8_t* (* GetData)(int mode, const char* path, uint32_t* outSize);
	};

	struct GameModeCallbacks {
		int(* CreateSpriteTexture)(unsigned char* palette, int w, int h, int pixelSize, unsigned char* pixels);
		int(* CreateTexture)(const char* path, std::uint32_t* width, std::uint32_t* height, std::uint32_t* textureWidth, std::uint32_t* textureHeight);
		void(* RenderCompleted)(RenderQueue*, RenderCommandData*, RenderVertex*);
		bool(* RequestInfo)(int msgType, char* input, char* output);
	};

	using GetObjectCount_t = int (*)();
	using GetDefaultLifetime_t = int (*)(int effectId);
	using LaunchEffect_t = void (*)(int effectId, int rid, glm::vec3 positionRoWorld, float* parameters);
	using SendCommand_t = bool (*)(int msgType, void* message);
	using RegisterEngineCallbacks_t = void (*)(EngineCallbacks* callbacks);
	using RegisterGameModeCallbacks_t = void (*)(GameModeCallbacks* callbacks);
	using GetResourceNames_t = int (*)(unsigned char* output);

	RagEffects();
	~RagEffects();

	RagEffects(const RagEffects&) = delete;
	RagEffects& operator=(const RagEffects&) = delete;

	bool IsLoaded() const {
		return _libModule != nullptr;
	}

	GetObjectCount_t GetObjectCount = nullptr;
	GetDefaultLifetime_t GetDefaultLifetime = nullptr;
	LaunchEffect_t LaunchEffect = nullptr;
	SendCommand_t SendCommand = nullptr;
	RegisterEngineCallbacks_t RegisterEngineCallbacks = nullptr;
	RegisterGameModeCallbacks_t RegisterGameModeCallbacks = nullptr;
	GetResourceNames_t GetResourceNames = nullptr;

	void OnFreeData(uint8_t* data);
	uint8_t* OnGetData(int mode, const char* path, uint32_t* outSize);

	bool GetGroundVertics(Gat& gat, Gnd& gnd, glm::vec3 nwvert[], int cx, int cy);
	static void loadJsonData();
	static std::string effectIdToIdentifier(int id);
	static std::string effectIdToDesc(int id);

	std::vector<std::string> getResourceNames();
private:
	struct EffectInfo {
		std::string identifier;
		std::string desc;
	};
	static inline RagEffects* s_activeInstance = nullptr;
	static inline bool json_loaded = false;
	static inline std::unordered_map<int, EffectInfo> effectInfos;
	static inline std::unordered_set<std::string> missingResources;

	HMODULE _libModule = nullptr;
	EngineCallbacks _engineCallbacks;
};