#pragma once

#include "browedit/BrowEdit.h"
#include "browedit/components/Str.h"
#include "browedit/components/StrRenderer.h"
#include "browedit/actions/GroupAction.h"
#include "browedit/actions/SelectAction.h"
#include "ObjectPicker.h"

#include <string>
#include <vector>

class ObjectPickerStr : public ObjectPicker
{
public:
	ObjectPickerStr(BrowEdit* browEdit) : ObjectPicker(browEdit) {
		windowTitle = "Str Picker";
		canFilter = false;
	}

	void showSearchOptions() {
		ImGui::Checkbox("##verticalStrPicker", &verticalLayout);
		ImGui::SameLine();
		ImGui::Text("Vertical scroll");
	}

	void onShowTreePanel() {
		startTreeNode("Str", "data\\texture\\effect\\");
	}

	void buildBox(const std::string& file, bool fullPath) {
		std::string path = util::utf8_to_iso_8859_1(file);
		if (!fullPath)
		{
			auto n = windowData->objectWindowSelectedTreeNode;
			while (n)
			{
				if (n->name != "")
					path = util::utf8_to_iso_8859_1(n->name) + "\\" + path;
				n = n->parent;
			}
		}

		if (path == windowData->objectWindowScrollToModel)
		{
			windowData->objectWindowScrollToModel = "";
			ImGui::SetScrollHereY();
		}
		if (ImGui::BeginChild(file.c_str(), ImVec2(browEdit->config.thumbnailSize.x, browEdit->config.thumbnailSize.y + 50), true, ImGuiWindowFlags_NoScrollbar))
		{
			auto g = ImGui::GetCurrentContext();
			if (g->CurrentWindow->ParentWindow->ClipRect.Overlaps(g->CurrentWindow->ClipRect))
			{
				ImTextureID texture = 0;
				gl::Texture* textureOrigin = nullptr;
				if (path.substr(path.size() - 4) == ".str")
				{
					auto it = objectWindowObjects.find(path);
					if (it == objectWindowObjects.end())
					{
						objectWindowObjects[path] = new ObjectWindowObject(path, browEdit);
						it = objectWindowObjects.find(path);
						it->second->draw();
					}
					texture = (ImTextureID)(long long)it->second->fbo->texid[0];
				}
				if (ImGui::ImageButtonEx(ImGui::GetID(path.c_str()), texture, browEdit->config.thumbnailSize, ImVec2(0, 0), ImVec2(1, 1), ImVec2(0, 0), ImVec4(0, 0, 0, 0), ImVec4(1, 1, 1, 1)))
				{
					clearClipboard();

					browEdit->newNodesCenter = glm::vec3(0, 0, 0);
					browEdit->newNodePlacement = BrowEdit::Ground;

					if (browEdit->activeMapView && browEdit->newNodes.size() == 0)
					{
						if (file.substr(file.size() - 4) == ".str")
						{
							std::string name = path.substr(0, path.rfind(".")); //remove .str
							name = name.substr(20); // remove data\texture\effect\ 
														Node* newNode = new Node(util::iso_8859_1_to_utf8(name));
							auto strEffect = new StrEffect();
							strEffect->str = util::iso_8859_1_to_utf8(name + ".str");
							auto e = new RswEffect();
							e->id = RswEffect::EffectType::Ez2Str;
							newNode->addComponent(strEffect);
							newNode->addComponent(new StrRenderer());
							newNode->addComponent(new RswObject());
							newNode->addComponent(e);
							newNode->addComponent(new BillboardRenderer("data\\effect.png", "data\\effect_selected.png"));
							newNode->addComponent(new CubeCollider(5));
							browEdit->newNodes.push_back(std::pair<Node*, glm::vec3>(newNode, glm::vec3(0, 0, 0)));
						}
					}
				}
				if (ImGui::BeginPopupContextWindow("Object Tags"))
				{
					if (ImGui::CollapsingHeader("Actions", ImGuiTreeNodeFlags_DefaultOpen))
					{
						if (ImGui::Button("Add to map"))
							std::cout << "Just click the thing" << std::endl;
						ImGui::SameLine();
						if (ImGui::Button("Select this STR") && browEdit->activeMapView)
						{
							bool first = true;
							auto ga = new GroupAction();
							browEdit->activeMapView->map->rootNode->traverse([&](Node* n)
								{
									auto str = n->getComponent<Str>();
									if (str && str->fileName == util::iso_8859_1_to_utf8(path))
									{
										auto sa = new SelectAction(browEdit->activeMapView->map, n, !first, false);
										ga->addAction(sa);
										first = false;
									}
								});
							browEdit->activeMapView->map->doAction(ga, browEdit);
						}
					}

					ImGui::EndPopup();
				}
				else if (ImGui::IsItemHovered())
				{
					if (textureOrigin && !textureOrigin->tryLoaded)
						textureOrigin->reload();
					auto it = objectWindowObjects.find(path);
					if (it != objectWindowObjects.end())
					{
						it->second->draw();
					}
				}
				ImGui::Text(file.c_str());
			}
		}
		ImGui::EndChild();

		postBuildBox();
	}

	void onShowContentPanel() {
		if (windowData->objectWindowSelectedTreeNode != nullptr)
		{
			std::vector<std::string> files;

			for (auto file : windowData->objectWindowSelectedTreeNode->files)
			{
				if (file.find(".str") == std::string::npos)
					continue;
				files.push_back(file);
			}

			processClippedContent((int)files.size(), [&](int idx) {
				buildBox(files[idx], false);
			});
		}
	}
};