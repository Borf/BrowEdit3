#pragma once

#include "browedit/BrowEdit.h"
#include "browedit/actions/GroupAction.h"
#include "ObjectPicker.h"

#include <string>
#include <vector>

class ObjectPickerLub : public ObjectPicker
{
public:
	std::map<int, sol::table> emitters;

	ObjectPickerLub(BrowEdit* browEdit) : ObjectPicker(browEdit) {
		windowTitle = "Lub Picker";
		canFilter = false;
		canVerticalLayout = false;
		canTreeExplore = false;

		static sol::state lua;
		lua.open_libraries(sol::lib::base);

		auto lub = util::FileIO::open("data\\lubEffects.lua");
		std::string data = util::loadLubFileToString(lub);
		delete lub;

		try {
			auto load_result = lua.load(data);
			auto run_result = load_result();
			sol::object obj = lua["emitterInfo"];
			if (obj.is<sol::table>()) {
				for (auto const& [key, value] : obj.as<sol::table>()) {
					emitters[key.as<int>()] = value.as<sol::table>();
				}
			}
		}
		catch (const std::exception& e)
		{
			std::cerr << "Error loading lub effect data: " << e.what() << std::endl;
			std::cout << data << std::endl;
		}
	}

	void buildBox(int idx, bool fullPath) {
		if (ImGui::BeginChild(("lubeffect_" + std::to_string(idx)).c_str(), ImVec2(browEdit->config.thumbnailSize.x, browEdit->config.thumbnailSize.y + 50), true, ImGuiWindowFlags_NoScrollbar))
		{
			std::string path = "lubeffect_" + std::to_string(idx) + ".lub";
			auto g = ImGui::GetCurrentContext();
			if (g->CurrentWindow->ParentWindow->ClipRect.Overlaps(g->CurrentWindow->ClipRect))
			{
				ImTextureID texture = 0;
				gl::Texture* textureOrigin = nullptr;
				auto it = objectWindowObjects.find(path);
				if (it == objectWindowObjects.end())
				{
					objectWindowObjects[path] = new ObjectWindowObject(emitters[idx], browEdit);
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
						auto lubEffect = new LubEffect();
						lubEffect->load(emitters[idx]);
						auto e = new RswEffect();
						e->id = RswEffect::EffectType::Emitter;
						newNode->addComponent(lubEffect);
						newNode->addComponent(new LubRenderer());
						newNode->addComponent(new RswObject());
						newNode->addComponent(e);
						newNode->addComponent(new BillboardRenderer("data\\effect.png", "data\\effect_selected.png"));
						newNode->addComponent(new CubeCollider(5));
						browEdit->newNodes.push_back(std::pair<Node*, glm::vec3>(newNode, glm::vec3(0, 0, 0)));
					}
				}
				//else if (ImGui::IsItemHovered())
				{
					if (textureOrigin && !textureOrigin->tryLoaded)
						textureOrigin->reload();
					auto it = objectWindowObjects.find(path);
					if (it != objectWindowObjects.end())
					{
						it->second->draw();
					}
				}
				ImGui::Text(path.c_str());
			}
		}
		ImGui::EndChild();

		postBuildBox();
	}

	void onShowContentPanel() {
		processClippedContent((int)emitters.size(), [&](int idx) {
			buildBox(idx, false);
		});
	}
};