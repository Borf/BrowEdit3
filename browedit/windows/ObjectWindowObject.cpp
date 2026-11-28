#include "ObjectWindowObject.h"

#include <browedit/BrowEdit.h>
#include <browedit/Node.h>
#include <browedit/MapView.h>
#include <browedit/Map.h>
#include <browedit/gl/FBO.h>
#include <browedit/gl/Texture.h>
#include <browedit/components/RsmRenderer.h>
#include <browedit/components/StrRenderer.h>
#include <browedit/components/BillboardRenderer.h>
#include <browedit/components/Rsm.h>
#include <browedit/components/Str.h>
#include <browedit/components/Rsw.h>
#include <browedit/components/LubRenderer.h>
#include <browedit/components/RagEffects.h>
#include <browedit/components/RswEffectRenderer.h>
#include <browedit/util/Util.h>
#include <browedit/util/FileIO.h>
#include <browedit/util/ResourceManager.h>
#include <browedit/actions/GroupAction.h>
#include <browedit/actions/SelectAction.h>
#include <browedit/actions/ModelChangeAction.h>

#include <imgui_internal.h>
#include <misc/cpp/imgui_stdlib.h>
#include <thread>
#include <iostream>

ObjectWindowObject::ObjectWindowObject(const std::string& fileName, BrowEdit* browEdit) : browEdit(browEdit) {
	fbo = new gl::FBO((int)browEdit->config.thumbnailSize.x, (int)browEdit->config.thumbnailSize.y, true);
	node = new Node();

	if (fileName.rfind(".rsm") != std::string::npos ||
		fileName.rfind(".rsm2") != std::string::npos) {
		objectType = ObjectType::Object_Rsm;
	}
	else if (fileName.rfind(".str") != std::string::npos) {
		objectType = ObjectType::Object_Str;
	}

	switch (objectType) {
	case ObjectType::Object_Rsm:
		node->addComponent(util::ResourceManager<Rsm>::load(fileName));
		node->addComponent(new RsmRenderer());
		break;
	case ObjectType::Object_Str:
		auto strEffect = new StrEffect();
		strEffect->str = fileName.substr(20); // remove data\texture\effect\ 
					node->addComponent(strEffect);
		node->addComponent(new StrRenderer());
		break;
	}
}

ObjectWindowObject::ObjectWindowObject(const sol::table& table, BrowEdit* browEdit) : browEdit(browEdit) {
	fbo = new gl::FBO((int)browEdit->config.thumbnailSize.x, (int)browEdit->config.thumbnailSize.y, true); //TODO: resolution?
	node = new Node();

	objectType = ObjectType::Object_Lub;
	auto lubEffect = new LubEffect();
	lubEffect->load(table);

	// For proper preview, always display with billboard and boost the alpha value a bit.
	lubEffect->billboard_off = 0;
	float r = lubEffect->color.r;
	float g = lubEffect->color.g;
	float b = lubEffect->color.b;
	float a = lubEffect->color.a;

	if (a < 0.5f)
		a *= 2;
	if (a < 0.5f)
		a += 0.5f;

	a = glm::min(1.0f, a);

	lubEffect->color = glm::vec4(r, g, b, a);
	node->addComponent(lubEffect);
	node->addComponent(new LubRenderer());
}

ObjectWindowObject::ObjectWindowObject(int effectId, BrowEdit* browEdit) : browEdit(browEdit) {
	fbo = new gl::FBO((int)browEdit->config.thumbnailSize.x, (int)browEdit->config.thumbnailSize.y, true); //TODO: resolution?
	node = new Node();

	objectType = ObjectType::Object_RswEffect;
	auto rswEffect = new RswEffect();

	rswEffect->id = effectId;
	rswEffect->loop = -9999.0f;
	node->addComponent(rswEffect);
	auto rswEffectRenderer = new RswEffectRenderer();
	rswEffectRenderer->pickerMode = true;
	node->addComponent(rswEffectRenderer);
	node->name = "rswpreview";
	rswEffectRenderer->registerEffect(rswEffect);
}

void ObjectWindowObject::draw() {
	fbo->bind();
	glViewport(0, 0, fbo->getWidth(), fbo->getHeight());
	glClearColor(browEdit->config.backgroundColor.r, browEdit->config.backgroundColor.g, browEdit->config.backgroundColor.b, 1.0f);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	glDisable(GL_CULL_FACE);
	glEnable(GL_DEPTH_TEST);
	glEnable(GL_BLEND);
	glBlendFuncSeparate(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA, GL_ONE, GL_ONE_MINUS_SRC_ALPHA);

	// Set render context local time.
	float currentTime = (float)glfwGetTime();

	// If the preview object hasn't been visited for more than 0.1 seconds, presume the object was inactive and remove elapsed time for smooth progression.
	if (currentTime - lastTime > 0.1f) {
		offsetTime += currentTime - lastTime;
		lastTime = currentTime;
	}

	nodeRenderContext.time = currentTime - offsetTime;

	// Previous rotation speed was 100 degrees/second
	switch (objectType) {
	case ObjectType::Object_RswEffect:
		rotation += (currentTime - lastTime) * 20.0f;
		break;
	default:
		rotation += (currentTime - lastTime) * 100.0f;
		break;
	}

	if (rotation >= 360)
		rotation -= 360;

	lastTime = currentTime;

	switch (objectType) {
	case ObjectType::Object_Rsm: {
		auto rsm = node->getComponent<Rsm>();
		if (!rsm->loaded)
			return;

		float distance = 2.5f * glm::max(rsm->drawnbbrange.x, glm::max(rsm->drawnbbrange.y, rsm->drawnbbrange.z));
		float ratio = fbo->getWidth() / (float)fbo->getHeight();

		nodeRenderContext.projectionMatrix = glm::perspective(glm::radians(45.0f), ratio, 0.1f, 5000.0f);
		nodeRenderContext.viewMatrix = glm::lookAt(glm::vec3(-distance * glm::sin(glm::radians(rotation)), -distance, -distance * glm::cos(glm::radians(rotation))), glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 1.0f, 0.0f));
		RsmRenderer::RsmRenderContext::getInstance()->viewLighting = false;
		glm::mat4 mat = glm::mat4(1.0f);
		if (rsm->version >= 0x202) {
			mat = glm::scale(mat, glm::vec3(1, -1, 1));
			node->getComponent<RsmRenderer>()->reverseCullFace = true;
		}
		mat = glm::translate(mat, glm::vec3(-rsm->realbbrange.x, rsm->realbbrange.y, -rsm->realbbrange.z));
		node->getComponent<RsmRenderer>()->matrixCache = mat;
		node->getComponent<RsmRenderer>()->matrixCached = true;

	}
							   break;
	case ObjectType::Object_Str: {
		// Str coordinates are scaled to the world coordinates system (so divided by 5).
		// There's also... the weirdo 0.7f constant that seems to be what Gravity does for some reason.
		const float strScaling = 0.2f * 0.7f;

		// Ideally, centering around around the dimensions of the animation would be best, but that would require rendering each frame one by one and that's just too much.
		// Instead, approximate to 500x500, it's "close enough".
		float distance = 500.0f * strScaling;
		float ratio = fbo->getWidth() / (float)fbo->getHeight();

		nodeRenderContext.projectionMatrix = glm::ortho(-distance / 2 * ratio, distance / 2 * ratio, distance / 2, -distance / 2, -100.0f, 100.0f);
		nodeRenderContext.viewMatrix = glm::translate(glm::mat4(1.0f), glm::vec3(0, -60 * strScaling, 0));
	}
							   break;
	case ObjectType::Object_Lub: {
		auto lubEffect = node->getComponent<LubEffect>();
		float distance = glm::max(lubEffect->size.x, lubEffect->size.y) * glm::max(lubEffect->scale.x, lubEffect->scale.y) * 2 + glm::max(lubEffect->radius.x, lubEffect->radius.y);
		float ratio = fbo->getWidth() / (float)fbo->getHeight();

		// Draw a dummy texture on the background
		if (texture == nullptr)
			texture = util::ResourceManager<gl::Texture>::load("data\\texture\\lubeffect_background.bmp");

		if (simpleShader == nullptr)
			simpleShader = util::ResourceManager<gl::Shader>::load<SimpleShader>();

		nodeRenderContext.projectionMatrix = glm::ortho(-distance / 2 * ratio, distance / 2 * ratio, distance / 2, -distance / 2, -100.0f, 100.0f);
		nodeRenderContext.viewMatrix = glm::translate(glm::mat4(1.0f), glm::vec3(0, 0, 0));

		if (texture) {
			texture->bind();
			simpleShader->use();
			simpleShader->setUniform(SimpleShader::Uniforms::modelMatrix, glm::mat4(1.0f));
			simpleShader->setUniform(SimpleShader::Uniforms::textureFac, 1.0f);
			simpleShader->setUniform(SimpleShader::Uniforms::shadeType, 1);
			simpleShader->setUniform(SimpleShader::Uniforms::color, glm::vec4(0));
			simpleShader->setUniform(SimpleShader::Uniforms::colorMult, glm::vec4(0.8f, 0.8f, 0.8f, 1));
			simpleShader->setUniform(SimpleShader::Uniforms::projectionMatrix, nodeRenderContext.projectionMatrix);
			simpleShader->setUniform(SimpleShader::Uniforms::viewMatrix, nodeRenderContext.viewMatrix);

			float size = distance;
			std::vector<VertexP3T2> verts;
			verts.push_back(VertexP3T2(glm::vec3(-size, -size, 0), glm::vec2(0, 0)));
			verts.push_back(VertexP3T2(glm::vec3(-size, size, 0), glm::vec2(0, 1)));
			verts.push_back(VertexP3T2(glm::vec3(size, size, 0), glm::vec2(1, 1)));
			verts.push_back(VertexP3T2(glm::vec3(size, -size, 0), glm::vec2(1, 0)));

			glDisable(GL_DEPTH_TEST);
			glBindBuffer(GL_ARRAY_BUFFER, 0);
			glDepthMask(0);
			glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
			glEnableVertexAttribArray(0);
			glEnableVertexAttribArray(1);
			glDisableVertexAttribArray(2);
			glDisableVertexAttribArray(3);
			glDisableVertexAttribArray(4);

			glVertexAttribPointer(0, 3, GL_FLOAT, false, sizeof(VertexP3T2), verts[0].data);
			glVertexAttribPointer(1, 2, GL_FLOAT, false, sizeof(VertexP3T2), verts[0].data + 3);

			glDrawArrays(GL_QUADS, 0, 4);
			glEnable(GL_DEPTH_TEST);

			simpleShader->setUniform(SimpleShader::Uniforms::shadeType, 0);
			simpleShader->setUniform(SimpleShader::Uniforms::textureFac, 0.0f);
			simpleShader->setUniform(SimpleShader::Uniforms::colorMult, glm::vec4(1));
		}

		break;
	}
	case ObjectType::Object_RswEffect: {
		// Str coordinates are scaled to the world coordinates system (so divided by 5).
		// There's also... the weirdo 0.7f constant that seems to be what Gravity does for some reason.
		const float strScaling = 0.2f * 0.7f;

		// Ideally, centering around around the dimensions of the animation would be best, but that would require rendering each frame one by one and that's just too much.
		// Instead, approximate to 500x500, it's "close enough".
		float cameraDistance = 200.0f;
		float ratio = fbo->getWidth() / (float)fbo->getHeight();
		glm::vec2 cameraRot(45.0f, 360.0f - rotation);

		nodeRenderContext.projectionMatrix = glm::perspective(glm::radians(15.0f), ratio, 0.1f, 5000.0f);
		nodeRenderContext.viewMatrix = glm::mat4(1.0f);
		nodeRenderContext.viewMatrix = glm::translate(nodeRenderContext.viewMatrix, glm::vec3(0, 0, -cameraDistance));
		nodeRenderContext.viewMatrix = glm::rotate(nodeRenderContext.viewMatrix, glm::radians(cameraRot.x), glm::vec3(1, 0, 0));
		nodeRenderContext.viewMatrix = glm::rotate(nodeRenderContext.viewMatrix, glm::radians(cameraRot.y), glm::vec3(0, 1, 0));
		nodeRenderContext.viewMatrix = glm::translate(nodeRenderContext.viewMatrix, glm::vec3(0, -20, 0));
		nodeRenderContext.mapView = nullptr;
		nodeRenderContext.data = &cameraRot;
	}
	}

	nodeRenderContext.fbo = fbo;
	NodeRenderer::render(node, nodeRenderContext);

	fbo->unbind();
}