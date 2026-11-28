#include "RswEffectRenderer.h"
#include <browedit/util/ResourceManager.h>
#include <browedit/Node.h>
#include <browedit/components/Rsw.h>
#include <browedit/components/Gnd.h>
#include <browedit/components/Gat.h>
#include <browedit/components/RagEffects.h>
#include <browedit/NodeRenderer.h>
#include <browedit/MapView.h>
#include <browedit/Map.h>
#include <glad/gl.h>
#include <browedit/gl/Texture.h>
#include <browedit/gl/Vertex.h>

#include <glm/gtc/matrix_transform.hpp>

RswEffectRenderer::RswEffectRenderer()
{
	renderContext = RswEffectContext::getInstance();
	ragEffects = RagEffects::getInstance();

	if (!ragEffects->IsLoaded())
		return;

	s_activeInstance = this;

	callbacks.CreateTexture = [](const char* path, std::uint32_t* width, std::uint32_t* height, std::uint32_t* textureWidth, std::uint32_t* textureHeight) {
		return s_activeInstance->OnCreateTexture(path, width, height, textureWidth, textureHeight);
	};

	callbacks.CreateSpriteTexture = [](unsigned char* palette, int w, int h, int pixelSize, unsigned char* pixels) {
		return s_activeInstance->OnCreateSpriteTexture(palette, w, h, pixelSize, pixels);
	};

	callbacks.RequestInfo = [](int msgType, char* input, char* output) {
		return s_activeInstance->OnRequestInfo(msgType, input, output);
	};

	callbacks.RenderCompleted = [](RagEffects::RenderQueue* renderQueue, RagEffects::RenderCommandData* queueCommands, RagEffects::RenderVertex* vertexData) {
		s_activeInstance->OnRenderCompleted(renderQueue, queueCommands, vertexData);
	};

	gameModeUid = reinterpret_cast<std::intptr_t>(this);

	ragEffects->SendCommand(RagEffects::RagEffectsCommands::C_CREATE_GAMEMODE, &gameModeUid);
	ragEffects->SendCommand(RagEffects::RagEffectsCommands::C_SET_ACTIVE_GAMEMODE, &gameModeUid);
	ragEffects->RegisterGameModeCallbacks(&callbacks);

	if (!globalClampSamplersSet) {
		glGenSamplers(1, &globalClampSampler);

		glSamplerParameteri(globalClampSampler, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
		glSamplerParameteri(globalClampSampler, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

		glSamplerParameteri(globalClampSampler, GL_TEXTURE_MIN_FILTER, gl::Texture::defaultEnableMipmap ? GL_LINEAR_MIPMAP_LINEAR : GL_LINEAR);
		glSamplerParameteri(globalClampSampler, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
		globalClampSamplersSet = true;
	}
}

RswEffectRenderer::~RswEffectRenderer()
{
	if (!ragEffects->IsLoaded())
		return;

	for (auto texture : textures) {
		util::ResourceManager<gl::TexturePoT>::unload(texture);
	}

	for (auto texture : textures_noMgr) {
		delete texture;
	}

	ragEffects->SendCommand(RagEffects::RagEffectsCommands::C_SET_ACTIVE_GAMEMODE, &gameModeUid);
	ragEffects->SendCommand(RagEffects::RagEffectsCommands::C_DESTROY_GAMEMODE, &gameModeUid);
}

void RswEffectRenderer::registerEffect(RswEffect* rswEffect) {
	rswEffects.push_back(rswEffect);
	rswEffect->renderer = this;
}

std::vector<RswEffect*>::iterator RswEffectRenderer::unregisterEffect(RswEffect* rswEffect) {
	// This function is called when an RswEffect object is destroyed
	auto r = rswEffects.erase(std::remove_if(rswEffects.begin(), rswEffects.end(), [rswEffect](RswEffect* n) { return n == rswEffect; }));

	if (!ragEffects->IsLoaded())
		return r;

	ragEffects->SendCommand(RagEffects::RagEffectsCommands::C_SET_ACTIVE_GAMEMODE, &gameModeUid);
	ragEffects->SendCommand(RagEffects::RagEffectsCommands::C_DESTROY_OBJECT, &rswEffect->uid);
	return r;
}

void RswEffectRenderer::setBlend(int src, int dest) {
	unsigned int blend = (unsigned int)(((int)src) << 16 | (int)dest);

	if (blend != oldBlendMode) {
		//glBlendFunc(util::d3dToOpenGlSrcBlend(src), util::d3dToOpenGlDstBlend(dest));
		glBlendFuncSeparate(util::d3dToOpenGlSrcBlend(src), util::d3dToOpenGlDstBlend(dest), GL_ONE, GL_ONE_MINUS_SRC_ALPHA);
		oldBlendMode = blend;
	}
}

void RswEffectRenderer::render(NodeRenderContext& context)
{
	if (!gnd)
		gnd = node->root->getComponent<Gnd>();
	if (!gat)
		gat = node->root->getComponent<Gat>();

	if (!ragEffects->IsLoaded())
		return;

	if (renderInfo == nullptr) {
		renderInfo = new RenderInfo();
		renderInfo->vao = new gl::VAO();
		renderInfo->vao->bind();

		renderInfo->vbo = new gl::VBO< VertexP4C1S1T2>();
		renderInfo->vbo->bind();

		glEnableVertexAttribArray(0);
		glEnableVertexAttribArray(1);
		glEnableVertexAttribArray(2);
		glEnableVertexAttribArray(3);
		glDisableVertexAttribArray(4);
		glDisableVertexAttribArray(5);

		glVertexAttribPointer(0, 4, GL_FLOAT, false, 8 * sizeof(float), (void*)0);
		glVertexAttribPointer(1, 4, GL_UNSIGNED_BYTE, true, 8 * sizeof(float), (void*)(4 * sizeof(float)));
		glVertexAttribIPointer(2, 1, GL_UNSIGNED_INT, 8 * sizeof(float), (void*)(5 * sizeof(float)));
		glVertexAttribPointer(3, 2, GL_FLOAT, false, 8 * sizeof(float), (void*)(6 * sizeof(float)));
	}
	else {
		renderInfo->vao->bind();
		renderInfo->vbo->bind();
	}

	if (shader == nullptr)
		shader = dynamic_cast<RswEffectContext*>(renderContext)->shader;
	
	shader->setUniform(RswEffectShader::Uniforms::m_halfWidth, context.fbo->getWidth() / 2.0f);
	shader->setUniform(RswEffectShader::Uniforms::m_halfHeight, context.fbo->getHeight() / 2.0f);
	shader->setUniform(RswEffectShader::Uniforms::fullScreenTexture, false);
	
	s_activeInstance = this;
	
	ragEffects->SendCommand(RagEffects::RagEffectsCommands::C_SET_ACTIVE_GAMEMODE, &gameModeUid);
	
	glm::vec3 browEditCenter = gnd == nullptr ? glm::vec3(0) : glm::vec3(gnd->width * 5.0f, 0, gnd->height * 5.0f + 10.0f);
	ragEffects->SendCommand(RagEffects::RagEffectsCommands::C_SET_BROWEDIT_CENTER, &browEditCenter);
	
	float cameraData[6];
	
	if (context.mapView == nullptr) {
		glm::vec2 cameraRot = *reinterpret_cast<glm::vec2*>(context.data);
		cameraData[0] = cameraRot.y;
		cameraData[1] = -cameraRot.x;
		cameraData[2] = glm::radians(15.0f);;
		cameraData[3] = 0.1f;
		cameraData[4] = 5000.0f;
		cameraData[5] = 0.0f;
	}
	else {
		cameraData[0] = context.mapView->cameraRot.y;
		cameraData[1] = -context.mapView->cameraRot.x;
		cameraData[2] = 2.0f * std::atan(1.0f / context.projectionMatrix[1][1]);
		cameraData[3] = context.mapView->nearPlane < 0 ? 0.49f : context.mapView->nearPlane;
		cameraData[4] = context.mapView->farPlane;
		cameraData[5] = context.mapView->cameraDistance / 2.0f;
	}
	
	ragEffects->SendCommand(RagEffects::RagEffectsCommands::C_SET_CAMERA_DATA, &cameraData);
	
	glm::mat4 scale(1.0f);
	scale[1][1] = -1.0f;
	
	auto mat = context.projectionMatrix * context.viewMatrix * scale;
	ragEffects->SendCommand(RagEffects::RagEffectsCommands::C_SET_VIEW_PROJECTION_MAT, &mat);
	
	int viewportSize[2] = { context.fbo->getWidth(), context.fbo->getHeight() };
	ragEffects->SendCommand(RagEffects::RagEffectsCommands::C_SET_VIEWPORT_SIZE, &viewportSize);
	
	int mode = pickerMode ? 1 : 0;
	bool result = ragEffects->SendCommand(RagEffects::RagEffectsCommands::C_ON_PROGRESS, &mode);
	
	if (result) {
		auto it = rswEffects.begin();
		while (it != rswEffects.end()) {
			RswEffect* effect = *it;
	
			switch (effect->id) {
			case RswEffect::EffectType::Emitter:
			case RswEffect::EffectType::AnimatedEmitter:
			case RswEffect::EffectType::EvilsPaw:
			case RswEffect::EffectType::WindEffect:
			case RswEffect::EffectType::MagicFloor:
			case RswEffect::EffectType::Ez2Str:
				if (effect->loaded) {
					ragEffects->SendCommand(RagEffects::RagEffectsCommands::C_DESTROY_OBJECT, &effect->uid);
					effect->loaded = false;
				}
	
				it++;
				continue;
			}
	
			if (pickerMode) {
				int count = ragEffects->GetObjectCount();
	
				if (count == 0) {
					effect->m_processCnt = 0;
					ragEffects->LaunchEffect(effect->id, effect->uid, glm::vec3(0.0f), effect->params);
				}
	
				it++;
				continue;
			}
	
			// An effect without a parent comes from a component being deleted (it is kept in the list because the command can be undone).
			// Meanwhile, isTemporaryNode comes from being in the process of placing an effect on the map, but not yet placed.
			bool isVisible = effect->isTemporaryNode || effect->node->parent != nullptr;
	
			if (!isVisible) {
				// Delete effect from the map if it's not visible
				if (effect->loaded) {
					ragEffects->SendCommand(RagEffects::RagEffectsCommands::C_DESTROY_OBJECT, &effect->uid);
					effect->loaded = false;
				}
	
				it++;
				continue;
			}
	
			// If a parent is attached to the effect, it's no longer being placed, so get rid of the flag.
			if (effect->isTemporaryNode && effect->node->parent != nullptr) {
				effect->isTemporaryNode = false;
				ragEffects->SendCommand(RagEffects::RagEffectsCommands::C_DESTROY_OBJECT, &effect->uid);
				effect->loaded = false;
			}
	
			// And effect not loaded means it doesn't exist on the map and requires its emit speed to be setup as well as being assigned a unique uid (uid = object rid).
			if (!effect->loaded) {
				float emitSpeed = effect->loop;
	
				if (effect->id == 45) {
					effect->m_emitSpeed = (std::uint32_t)(emitSpeed + rand() % glm::max(1, (int)(emitSpeed / 10)) - (std::uint32_t)(emitSpeed / 20));
					effect->m_processCnt = rand() % (int)(emitSpeed + 1);
				}
				else {
					effect->m_emitSpeed = (std::uint32_t)emitSpeed;
					effect->m_processCnt = effect->m_emitSpeed - rand() % 24;
				}
	
				// First time being loaded
				if (effect->dirty) {
					effect->uid = ++RswEffect::uid_increment;
				}
				// Being reloaded after being destroyed
				else {
					effect->m_processCnt = effect->m_emitSpeed;
				}
	
				effect->loaded = true;
				effect->dirty = false;
			}
	
			auto& position = effect->node->getComponent<RswObject>()->position;
	
			// A dirty trick to update the effect's position without having to restart it from scratch. Useful when moving an effect around.
			if (position != effect->last_position) {
				RagEffects::UpdatePositionCmd cmd;
				cmd.id = effect->uid;
				cmd.position = position;
				ragEffects->SendCommand(RagEffects::RagEffectsCommands::C_UPDATE_OBJECT_POS, &cmd);
				effect->last_position = position;
			}
	
			// An effect is dirty when its properties are changed and a command is added to the undo/redo command stack.
			if (effect->dirty) {
				ragEffects->SendCommand(RagEffects::RagEffectsCommands::C_DESTROY_OBJECT, &effect->uid);
				effect->loaded = false;
				effect->dirty = false;
			}
			// The effect emitter (which is simulated because normally that would be an object of its own) timer is over and a new effect needs to be created.
			else if (effect->m_processCnt >= effect->m_emitSpeed) {
				effect->m_processCnt = 0;
				ragEffects->LaunchEffect(effect->id, effect->uid, position, effect->params);
				effect->last_position = position;
			}
	
			effect->m_processCnt++;
			it++;
		}
	}
	
	oldBlendMode = 0;
	oldDepthTest = true;
	oldDepthMask = false;

	ragEffects->SendCommand(RagEffects::RagEffectsCommands::C_RENDER, nullptr);
	
	if (oldWrapMode == false) {
		for (GLuint unit = 0; unit < 8; ++unit) {
			glBindSampler(unit, 0);
		}
	
		oldWrapMode = true;
	}

	renderInfo->vao->unBind();
}

int RswEffectRenderer::OnCreateTexture(const char* path, std::uint32_t* width, std::uint32_t* height, std::uint32_t* textureWidth, std::uint32_t* textureHeight)
{
	// TODO: Keep track of these textures to clear them?
	auto texture = util::ResourceManager<gl::TexturePoT>::load(std::string("data\\texture\\") + std::string(path));
	textures.push_back(texture);

	if (!texture->loaded) {
		return -1;
	}

	*width = texture->width;
	*height = texture->height;
	*textureWidth = texture->textureWidth;
	*textureHeight = texture->textureHeight;
	return texture->getId();
}

int RswEffectRenderer::OnCreateSpriteTexture(unsigned char* palette, int w, int h, int pixelSize, unsigned char* pixels)
{
	bool hasPalette = palette != nullptr;
	gl::TexturePoT* texture = new gl::TexturePoT();
	texture->width = w;
	texture->height = h;
	texture->fileName = hasPalette ? ".bmp" : ".png";

	if (hasPalette) {
		unsigned int* nPixels = new unsigned int[w * h];
		unsigned int* pPalette = reinterpret_cast<unsigned int*>(palette);
		pPalette[0] = 0;

		for (int i = 1; i < 256; i++) {
			pPalette[i] |= 0xff000000;
		}

		for (int i = 0; i < pixelSize; i++) {
			nPixels[i] = pPalette[pixels[i]];
		}

		texture->reload(reinterpret_cast<unsigned char*>(nPixels), GL_RGBA);
		delete[] nPixels;
	}
	else {
		texture->reload(pixels, GL_BGRA);
	}

	textures_noMgr.push_back(texture);
	return texture->getId();
}

bool RswEffectRenderer::OnRequestInfo(int msgType, char* input, char* output)
{
	if (!gat)
		gat = node->root->getComponent<Gat>();
	if (!gnd)
		gnd = node->root->getComponent<Gnd>();

	switch ((RagEffects::RequestType)msgType) {
	case RagEffects::RequestType::REQUEST_GAT_HEIGHT: {
		float x = *reinterpret_cast<float*>(input + 0);
		float y = *reinterpret_cast<float*>(input + 4);
		*reinterpret_cast<float*>(output + 0) = gat == nullptr ? 0.0f : gat->getHeight(x, y);
		break;
	}
	case RagEffects::RequestType::REQUEST_GND_HEIGHT: {
		float x = *reinterpret_cast<float*>(input + 0);
		float y = *reinterpret_cast<float*>(input + 4);
		*reinterpret_cast<float*>(output + 0) = gnd == nullptr ? 0.0f : gnd->getHeight(x, y);
		break;
	}
	case RagEffects::RequestType::REQUEST_SERVER_COORD: {
		float x = *reinterpret_cast<float*>(input + 0);
		float y = *reinterpret_cast<float*>(input + 4);
		int sx = 0;
		int sy = 0;
		if (gat != nullptr)
			gat->getServerCoord(x, y, sx, sy);
		*reinterpret_cast<int*>(output + 0) = sx;
		*reinterpret_cast<int*>(output + 4) = sy;
		break;
	}
	case RagEffects::RequestType::REQUEST_GND_VERTICES: {
		glm::vec3 vertices[4];
		int x = *reinterpret_cast<int*>(input + 0);
		int y = *reinterpret_cast<int*>(input + 4);

		if (gat == nullptr || gnd == nullptr) {
			memset(output, 0, sizeof(float) * 4 * 3);
			return true;
		}

		bool result = ragEffects->GetGroundVertics(*gat, *gnd, vertices, x, y);

		if (result) {
			memcpy(output, vertices, sizeof(float) * 4 * 3);
		}

		return result;
	}
	default:
		return false;
	}

	return true;
}

void RswEffectRenderer::OnRenderCompleted(RagEffects::RenderQueue* renderQueue, RagEffects::RenderCommandData* queueCommands, RagEffects::RenderVertex* vertexData)
{
	glBufferData(GL_ARRAY_BUFFER, (int)(8 * sizeof(float) * renderQueue->numVertices), reinterpret_cast<float*>(vertexData), GL_DYNAMIC_DRAW);

	bool uWrap = (renderQueue->flags & RagEffects::GL_RenderFlags::Wrap) != 0;
	if (uWrap != oldWrapMode) {
		if (uWrap) {
			GLuint samplers[8] = { 0, 0, 0, 0, 0, 0, 0, 0 };
			glBindSamplers(0, 8, samplers);
		}
		else {
			GLuint samplers[8] = { globalClampSampler, globalClampSampler, globalClampSampler, globalClampSampler, globalClampSampler, globalClampSampler, globalClampSampler, globalClampSampler };
			glBindSamplers(0, 8, samplers);
		}

		oldWrapMode = uWrap;
	}

	if ((renderQueue->flags & RagEffects::GL_RenderFlags::DiscardBlack) != 0)
		shader->setUniform(RswEffectShader::Uniforms::discardBlack, 1);

	if ((renderQueue->flags & RagEffects::GL_RenderFlags::One_One) != 0)
		setBlend(2, 2);

	if ((renderQueue->flags & RagEffects::GL_RenderFlags::SrcAlpha_OneMinusSrcAlpha) != 0)
		setBlend(5, 6);

	if ((renderQueue->flags & RagEffects::GL_RenderFlags::DepthWrite) != 0)
		glDepthMask(1);

	bool depthTest = !((renderQueue->flags & RagEffects::GL_RenderFlags::DisableDepthTest) != 0);
	if (depthTest != oldDepthTest) {
		if (depthTest)
			glEnable(GL_DEPTH_TEST);
		else
			glDisable(GL_DEPTH_TEST);
		oldDepthTest = depthTest;
	}

	bool alphaBlend = (renderQueue->flags & RagEffects::GL_RenderFlags::AlphaBlend) != 0;
	if (alphaBlend != oldAlphaBlend) {
		if (alphaBlend)
			glEnable(GL_BLEND);
		else
			glDisable(GL_BLEND);
		oldAlphaBlend = alphaBlend;
	}

	if (renderQueue->comparisonFunc != oldComparisonFunc) {
		shader->setUniform(RswEffectShader::Uniforms::comparisonFunc, renderQueue->comparisonFunc);
		oldComparisonFunc = renderQueue->comparisonFunc;
	}

	if (renderQueue->discardValue != oldDiscardValue) {
		shader->setUniform(RswEffectShader::Uniforms::discardValue, renderQueue->discardValue);
		oldDiscardValue = renderQueue->discardValue;
	}

	int begin = 0;
	int texId = -1;
	bool doBlend = (renderQueue->flags & RagEffects::GL_RenderFlags::Blend) != 0;

	for (unsigned int i = 0; i < renderQueue->commandCount; i++) {
		// Combine if same texture!
		auto& queueCommand = queueCommands[i];
		int vertexCount = queueCommand.vertexCount;

		for (unsigned int j = i + 1; j < renderQueue->commandCount; j++) {
			auto& queueCommandNext = queueCommands[j];

			if (queueCommandNext.textureId == queueCommand.textureId &&
				((renderQueue->flags & RagEffects::GL_RenderFlags::Blend) == 0 || (
					queueCommandNext.sourceBlend == queueCommand.sourceBlend &&
					queueCommandNext.destinationBlend == queueCommand.destinationBlend))) {
				i++;
				vertexCount += queueCommandNext.vertexCount;
				continue;
			}

			break;
		}

		if (doBlend) {
			setBlend(queueCommand.sourceBlend, queueCommand.destinationBlend);
		}

		if (queueCommand.textureId == -2) {
			shader->setUniform(RswEffectShader::Uniforms::fullScreenTexture, true);
		}
		else if (queueCommand.textureId == -1) {
			begin += vertexCount;
			continue;
		}
		else if (texId != queueCommand.textureId) {
			glBindTexture(GL_TEXTURE_2D, queueCommand.textureId);
			texId = (int)queueCommand.textureId;
		}

		glDrawArrays(queueCommand.primitiveType == 4 ? GL_TRIANGLES : GL_QUADS, begin, vertexCount);
		begin += vertexCount;

		if (queueCommand.textureId == -2) {
			shader->setUniform(RswEffectShader::Uniforms::fullScreenTexture, false);
		}
	}

	if ((renderQueue->flags & RagEffects::GL_RenderFlags::DiscardBlack) != 0)
		shader->setUniform(RswEffectShader::Uniforms::discardBlack, 0);

	if ((renderQueue->flags & RagEffects::GL_RenderFlags::DepthWrite) != 0)
		glDepthMask(0);
}

RswEffectRenderer::RswEffectContext::RswEffectContext() : shader(util::ResourceManager<gl::Shader>::load<RswEffectShader>())
{
	order = RendererDrawPriority::RswEffects;
}

void RswEffectRenderer::RswEffectContext::preFrame(Node* rootNode, NodeRenderContext& context, std::vector<Renderer*>& renderers)
{
	glEnable(GL_BLEND);
	glBlendFuncSeparate(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA, GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	glDepthMask(0);
	glEnable(GL_DEPTH_TEST);
	
	shader->use();
	shader->setUniform(RswEffectShader::Uniforms::flip, rootNode->name == "rswpreview");
	glBindBuffer(GL_ARRAY_BUFFER, 0);
}

void RswEffectRenderer::RswEffectContext::postFrame(NodeRenderContext& context)
{
	glDepthMask(true);
	glBindVertexArray(0);
	glBindBuffer(GL_ARRAY_BUFFER, 0);
}