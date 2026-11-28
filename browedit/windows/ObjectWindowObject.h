#pragma once

#ifdef _WIN32
	#include <windows.h>
	#include <mmsystem.h>
#endif
#include <browedit/shaders/SimpleShader.h>
#include <browedit/NodeRenderer.h>
#include <sol.hpp>

class BrowEdit;
class Node;
namespace gl {
	class FBO;
	class Texture;
}

class ObjectWindowObject
{
public:
	enum ObjectType {
		Object_Rsm,
		Object_Str,
		Object_Lub,
		Object_RswEffect,
	} objectType = ObjectType::Object_Rsm;

	Node* node;
	gl::FBO* fbo;
	NodeRenderContext nodeRenderContext;
	static inline gl::Texture* texture;
	static inline SimpleShader* simpleShader;

	float lastTime = 0.0f;
	float offsetTime = 0.0f;
	float rotation = 0;
	BrowEdit* browEdit;

	ObjectWindowObject(const std::string& fileName, BrowEdit* browEdit);
	ObjectWindowObject(const sol::table& table, BrowEdit* browEdit);
	ObjectWindowObject(int effectId, BrowEdit* browEdit);

	void draw();
};