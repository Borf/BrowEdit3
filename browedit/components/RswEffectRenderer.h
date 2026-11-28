#pragma once

#include "Renderer.h"
#include <browedit/gl/Shader.h>
#include <browedit/util/Singleton.h>
#include <browedit/gl/FBO.h>
#include <browedit/gl/VBO.h>
#include <browedit/gl/VAO.h>
#include <browedit/gl/Vertex.h>
#include <browedit/components/RagEffects.h>

namespace gl {
	class Texture;
	class TexturePoT;
}
class RswObject;
class RswEffect;
class Gnd;
class Gat;
class NodeRenderContext;

class RswEffectRenderer : public Renderer
{
public:
	class RswEffectShader : public gl::Shader
	{
	public:
		RswEffectShader() : gl::Shader("data/shaders/rsweffect", Uniforms::End) { bindUniforms(); }
		struct Uniforms
		{
			enum
			{
				m_halfWidth,
				m_halfHeight,
				discardValue,
				comparisonFunc,
				discardBlack,
				fullScreenTexture,
				flip,
				End
			};
		};
		void bindUniforms() override
		{
			bindUniform(Uniforms::m_halfWidth, "m_halfWidth");
			bindUniform(Uniforms::m_halfHeight, "m_halfHeight");
			bindUniform(Uniforms::discardValue, "discardValue");
			bindUniform(Uniforms::comparisonFunc, "comparisonFunc");
			bindUniform(Uniforms::discardBlack, "discardBlack");
			bindUniform(Uniforms::fullScreenTexture, "fullScreenTexture");
			bindUniform(Uniforms::flip, "flip");
		}
	};

	class RenderInfo
	{
	public:
		gl::VBO<VertexP4C1S1T2>* vbo = nullptr;
		//gl::VBO<Particle>* instance_vbo = nullptr;
		//gl::EBO* ebo = nullptr;
		gl::VAO* vao = nullptr;
	};

	class RswEffectContext : public Renderer::RenderContext, public util::Singleton<RswEffectContext>
	{
	public:
		RswEffectShader* shader = nullptr;
		glm::mat4 viewMatrix = glm::mat4(1.0f);
		bool viewLighting = true;

		RswEffectContext();
		virtual void preFrame(Node* rootNode, NodeRenderContext& context, std::vector<Renderer*>& renderers) override;
		virtual void postFrame(NodeRenderContext& context) override;
	};
private:
	RswObject* rswObject;
	RagEffects* ragEffects;
	RswEffectShader* shader;
	std::vector<gl::TexturePoT*> textures;
	std::vector<gl::TexturePoT*> textures_noMgr;
	std::vector<RswEffect*> rswEffects;

	RagEffects::GameModeCallbacks callbacks;
	static inline RswEffectRenderer* s_activeInstance = nullptr;
	static inline std::intptr_t* s_lastActiveGameModeUid = 0;

	std::intptr_t gameModeUid;
	bool oldWrapMode = false;
	bool oldAlphaBlend = false;
	bool oldDepthTest = false;
	bool oldDepthMask = false;
	unsigned int oldBlendMode = 0;

	// Shader properties, needs to be static as the shader is a singleton
	static inline int oldComparisonFunc = -1;
	static inline float oldDiscardValue = -1.0f;

	static inline bool globalClampSamplersSet = false;
	static inline GLuint globalClampSampler = 0;

	int OnCreateTexture(const char* path, std::uint32_t* width, std::uint32_t* height, std::uint32_t* textureWidth, std::uint32_t* textureHeight);
	int OnCreateSpriteTexture(unsigned char* palette, int w, int h, int pixelSize, unsigned char* pixels);
	bool OnRequestInfo(int msgType, char* input, char* output);
	void OnRenderCompleted(RagEffects::RenderQueue*, RagEffects::RenderCommandData*, RagEffects::RenderVertex*);
	void setBlend(int src, int dest);
public:
	Gnd* gnd = nullptr;
	Gat* gat = nullptr;
	RenderInfo* renderInfo = nullptr;
	bool pickerMode = false;

	RswEffectRenderer();
	~RswEffectRenderer();

	void registerEffect(RswEffect* rswEffect);
	std::vector<RswEffect*>::iterator unregisterEffect(RswEffect* rswEffect);

	virtual void render(NodeRenderContext& context);
	bool selected = false;
};