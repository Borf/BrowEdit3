#pragma once

#include "browedit/BrowEdit.h"
#include "browedit/actions/GroupAction.h"
#include "ObjectPicker.h"

#include <string>
#include <vector>

class ObjectPickerRswEffect : public ObjectPicker
{
public:
	ObjectPickerRswEffect(BrowEdit* browEdit) : ObjectPicker(browEdit) {
		windowTitle = "RswEffect Picker";
		canFilter = false;
		canVerticalLayout = false;
		canTreeExplore = false;
	}

	void buildBox(int idx, bool fullPath) {
		if (ImGui::BeginChild(("rsweffect_" + std::to_string(idx)).c_str(), ImVec2(browEdit->config.thumbnailSize.x, browEdit->config.thumbnailSize.y + 50), true, ImGuiWindowFlags_NoScrollbar))
		{
			std::string path = "rsweffect_" + std::to_string(idx);
			auto g = ImGui::GetCurrentContext();
			if (g->CurrentWindow->ParentWindow->ClipRect.Overlaps(g->CurrentWindow->ClipRect))
			{
				ImTextureID texture = 0;
				gl::Texture* textureOrigin = nullptr;
				auto it = objectWindowObjects.find(path);
				if (it == objectWindowObjects.end())
				{
					objectWindowObjects[path] = new ObjectWindowObject(idx, browEdit);
					it = objectWindowObjects.find(path);
					it->second->draw();
				}
				texture = (ImTextureID)(long long)it->second->fbo->texid[0];

				if (ImGui::ImageButtonEx(ImGui::GetID(path.c_str()), texture, browEdit->config.thumbnailSize, ImVec2(0, 0), ImVec2(1, 1), ImVec2(0, 0), ImVec4(0, 0, 0, 0), ImVec4(1, 1, 1, 1)))
				{
					clearClipboard();

					browEdit->newNodesCenter = glm::vec3(0, 0, 0);
					browEdit->newNodePlacement = BrowEdit::Ground;

					if (browEdit->activeMapView && browEdit->newNodes.size() == 0)
					{
						Node* newNode = new Node(util::iso_8859_1_to_utf8(path));
						auto rswEffect = new RswEffect();
						rswEffect->isTemporaryNode = true;
						rswEffect->id = idx;
						auto ragEffects = RagEffects::getInstance();
						if (ragEffects->IsLoaded())
							rswEffect->loop = (float)ragEffects->GetDefaultLifetime(idx);
						else
							rswEffect->loop = 100.0f;
						rswEffect->param1 = 0;
						rswEffect->param2 = 0;
						rswEffect->param3 = 0;
						rswEffect->param4 = 0;
						auto rswEffectRenderer = browEdit->activeMapView->map->rootNode->getComponent<RswEffectRenderer>();
						if (rswEffectRenderer) {
							rswEffectRenderer->registerEffect(rswEffect);
						}
						newNode->addComponent(rswEffect);
						newNode->addComponent(new RswObject());
						newNode->addComponent(new BillboardRenderer("data\\effect.png", "data\\effect_selected.png"));
						newNode->addComponent(new CubeCollider(5));
						browEdit->newNodes.push_back(std::pair<Node*, glm::vec3>(newNode, glm::vec3(0, 0, 0)));
						browEdit->newNodesCenter = glm::vec3(0, 0, 0);
						browEdit->newNodePlacement = BrowEdit::Ground;
					}
				}

				{
					if (textureOrigin && !textureOrigin->tryLoaded)
						textureOrigin->reload();
					auto it = objectWindowObjects.find(path);
					if (it != objectWindowObjects.end())
					{
						it->second->draw();
					}
				}

				if (ImGui::IsItemHovered())
				{
					if (textureOrigin && !textureOrigin->tryLoaded)
						textureOrigin->reload();
					static std::string lastPopup;
					static std::vector<std::string> desc;
					if (lastPopup != path)
					{
						lastPopup = path;
						desc.clear();
						desc.push_back(std::format("{} ({})", RagEffects::effectIdToIdentifier(idx), idx));
						auto descId = RagEffects::effectIdToDesc(idx);

						if (descId != "")
							desc.push_back(descId);

						auto ragEffects = RagEffects::getInstance();

						if (ragEffects->IsLoaded()) {
							auto names = ragEffects->getResourceNames();

							if (names.size() > 0) {
								desc.push_back("\r\nResources:");

								for (auto& name : names)
									desc.push_back(name);
							}
						}
					}
					if (desc.size() > 0) {
						std::string result;

						for (size_t i = 0; i < desc.size(); ++i) {
							if (i > 0) {
								result += "\r\n";
							}
							result += desc[i];
						}

						ImGui::SetTooltip(result.c_str());
					}
				}
				ImGui::Text(std::format("{} ({})", RagEffects::effectIdToIdentifier(idx), idx).c_str());
			}
		}
		ImGui::EndChild();

		postBuildBox();
	}

	void onShowContentPanel() {
		processClippedContent(2484, [&](int idx) {
			buildBox(idx, false);
		});
	}
};