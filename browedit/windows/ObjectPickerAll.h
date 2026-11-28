#pragma once

#include "browedit/BrowEdit.h"
#include "browedit/actions/GroupAction.h"
#include "browedit/components/LubRenderer.h"
#include "browedit/components/RswEffectRenderer.h"
#include "browedit/actions/ModelChangeAction.h"
#include "browedit/actions/SelectAction.h"
#include "ObjectPicker.h"

#include <string>
#include <vector>

class ObjectPickerAll : public ObjectPicker
{
public:
	ObjectPickerAll(BrowEdit* browEdit) : ObjectPicker(browEdit) {
		windowTitle = "Object Picker";
	}

	void showSearchOptions() {
		ImGui::SetNextItemWidth(ImGui::GetWindowSize().x * 0.65f - 50);
		ImGui::InputText("Filter", &filter);
		ImGui::SameLine();

		static std::thread progressThread;
		static std::map<std::string, std::vector<std::string>> newTagList; // tag -> [ file ], utf8

		if (ImGui::Button("Rescan map filters"))
		{
			auto& tagList = browEdit->tagList;
			auto& tagListReverse = browEdit->tagListReverse;
			windowData->progressWindowVisible = true;
			windowData->progressWindowText = "Loading maps...";
			windowData->progressWindowProgres = 0;
			windowData->progressWindowOnDone = [&]() {
				std::cout << "Done!" << std::endl;
				for (auto it = tagList.begin(); it != tagList.end(); )
					if (it->first.size() > 4 && it->first.substr(0, 4) == "map:")
						it = tagList.erase(it);
					else
						it++;
				for (auto t : newTagList)
					tagList[t.first] = t.second;
				for (auto& tag : tagList)
					for (const auto& t : tag.second)
						tagListReverse[util::tolower(util::utf8_to_iso_8859_1(t))].push_back(util::utf8_to_iso_8859_1(tag.first));
				browEdit->saveTagList();
				std::cout << "TagList merged and saved to file" << std::endl;
			};

			progressThread = std::thread([&]() {
				std::vector<std::string> maps = util::FileIO::listFiles("data");
				maps.erase(std::remove_if(maps.begin(), maps.end(), [](const std::string& map) { return map.substr(map.size() - 4, 4) != ".rsw"; }), maps.end());
				windowData->progressWindowProgres = 0;

				std::map<int, std::vector<std::string>> effectFiles;
				for (auto& f : util::FileIO::listFiles("data\\effects"))
					if (f.rfind(".json") != std::string::npos)
						effectFiles[util::FileIO::getJson(f)["id"]].push_back(f);

				for (const auto& fileName : maps)
				{
					windowData->progressWindowProgres += (1.0f / maps.size());
					Node* node = new Node();
					Rsw* rsw = new Rsw();
					node->addComponent(rsw);
					rsw->load(fileName, nullptr, browEdit, false, true);

					std::string mapTag = fileName;
					if (mapTag.substr(0, 5) == "data\\")
						mapTag = mapTag.substr(5);
					if (mapTag.substr(mapTag.size() - 4, 4) == ".rsw")
						mapTag = mapTag.substr(0, mapTag.size() - 4);

					mapTag = "map:" + util::iso_8859_1_to_utf8(mapTag);

					auto gnd = node->getComponent<Gnd>();
					for (auto t : gnd->textures)
					{
						if (std::find(newTagList[mapTag].begin(), newTagList[mapTag].end(), "data\\texture\\" + t->file) == newTagList[mapTag].end())
							newTagList[mapTag].push_back("data\\texture\\" + util::iso_8859_1_to_utf8(t->file));
					}

					node->traverse([&](Node* node)
						{
							auto rswModel = node->getComponent<RswModel>();
							if (rswModel)
							{
								if (std::find(newTagList[mapTag].begin(), newTagList[mapTag].end(), "data\\model\\" + rswModel->fileName) == newTagList[mapTag].end())
									newTagList[mapTag].push_back("data\\model\\" + rswModel->fileName);
							}
							auto rswEffect = node->getComponent<RswEffect>();
							if (rswEffect)
							{
								for (auto effectFile : effectFiles[rswEffect->id])
									if (std::find(newTagList[mapTag].begin(), newTagList[mapTag].end(), effectFile) == newTagList[mapTag].end())
										newTagList[mapTag].push_back(effectFile);
							}
							auto rswSound = node->getComponent<RswSound>();
							if (rswSound)
							{
								if (std::find(newTagList[mapTag].begin(), newTagList[mapTag].end(), "data\\wav\\" + rswSound->fileName) == newTagList[mapTag].end())
									newTagList[mapTag].push_back("data\\wav\\" + rswSound->fileName);
							}
						});
					delete node;
				}

				windowData->progressWindowProgres = 1;
				windowData->progressWindowVisible = false;
			});
			progressThread.detach();
		}

		ImGui::SameLine();
		ImGui::Checkbox("##vertical", &verticalLayout);
	}

	void onShowTreePanel() {
		startTreeNode("Models", "data\\model\\");
		startTreeNode("Sounds", "data\\wav\\");
		startTreeNode("Lights", "data\\lights\\");
		startTreeNode("Prefabs", "data\\prefabs\\");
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
				if (path.substr(path.size() - 4) == ".rsm" ||
					path.substr(path.size() - 5) == ".rsm2")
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
				else if (path.substr(path.size() - 4) == ".wav")
					texture = (ImTextureID)(long long)browEdit->soundTexture->id();
				else if (path.substr(path.size() - 5) == ".json")
				{
					if (path.find("data\\lights") != std::string::npos)
						texture = (ImTextureID)(long long)browEdit->lightTexture->id();
					if (path.find("data\\prefabs") != std::string::npos)
						texture = (ImTextureID)(long long)browEdit->prefabTexture->id();
				}
				if (ImGui::ImageButtonEx(ImGui::GetID(path.c_str()), texture, browEdit->config.thumbnailSize, ImVec2(0, 0), ImVec2(1, 1), ImVec2(0, 0), ImVec4(0, 0, 0, 0), ImVec4(1, 1, 1, 1)))
				{
					clearClipboard();

					browEdit->newNodesCenter = glm::vec3(0, 0, 0);
					browEdit->newNodePlacement = BrowEdit::Ground;

					if (browEdit->activeMapView && browEdit->newNodes.size() == 0)
					{
						if (file.substr(file.size() - 4) == ".rsm" ||
							file.substr(file.size() - 5) == ".rsm2")
						{
							std::string name = path.substr(0, path.rfind(".")); //remove .rsm
							name = name.substr(11); // remove data\model\ 
														Node* newNode = new Node(util::iso_8859_1_to_utf8(name));
							newNode->addComponent(util::ResourceManager<Rsm>::load(path));
							newNode->addComponent(new RsmRenderer());
							newNode->addComponent(new RswObject());
							newNode->addComponent(new RswModel(util::iso_8859_1_to_utf8(path.substr(11)))); //remove data\model\ 
														newNode->addComponent(new RswModelCollider());
							browEdit->newNodes.push_back(std::pair<Node*, glm::vec3>(newNode, glm::vec3(0, 0, 0)));
						}
						else if (file.substr(file.size() - 5) == ".json" &&
							path.find("data\\lights") != std::string::npos)
						{
							auto l = new RswLight();
							try {
								from_json(util::FileIO::getJson(path), *l);
							}
							catch (...) { std::cerr << "Error loading json" << std::endl; }
							Node* newNode = new Node(file);
							newNode->addComponent(new RswObject());
							newNode->addComponent(l);
							newNode->addComponent(new BillboardRenderer("data\\light.png", "data\\light_selected.png"));
							newNode->addComponent(new CubeCollider(5));
							browEdit->newNodes.push_back(std::pair<Node*, glm::vec3>(newNode, glm::vec3(0, 0, 0)));
						}
						else if (file.substr(file.size() - 5) == ".json" &&
							path.find("data\\effects") != std::string::npos)
						{
							auto e = new RswEffect();
							try {
								from_json(util::FileIO::getJson(path), *e);
							}
							catch (...) { std::cerr << "Error loading json" << std::endl; }
							Node* newNode = new Node(file);
							newNode->addComponent(new RswObject());
							newNode->addComponent(e);
							newNode->addComponent(new BillboardRenderer("data\\effect.png", "data\\effect_selected.png"));
							newNode->addComponent(new CubeCollider(5));

							// Tokei: Effect 974 needs to have an LubEffect component attached
							// This could be made in the json directly, but it will break if the lub effect
							// properties are changed (which is somewhat often), so it's done in the source instead.
							if (e->id == 974) {
								auto lubEffect = new LubEffect();
								newNode->addComponent(lubEffect);
								// Add dummy data to show something
								lubEffect->texture = "smoke2.bmp";
								lubEffect->gravity = glm::vec3(0, -5, 0);
								lubEffect->color = glm::vec4(1);
								lubEffect->rate = glm::vec2(5, 15);
								lubEffect->size = glm::vec2(3, 8);
								lubEffect->life = glm::vec2(1, 5);
								lubEffect->scale = glm::vec2(1, 1);
								lubEffect->speed = 0.5f;
								lubEffect->srcmode = 10;
								lubEffect->destmode = 2;
								lubEffect->maxcount = 30;
								lubEffect->zenable = 1;
								lubEffect->eternity = 0;

								newNode->addComponent(new LubRenderer());
							}

							browEdit->newNodes.push_back(std::pair<Node*, glm::vec3>(newNode, glm::vec3(0, 0, 0)));
						}
						else if (file.substr(file.size() - 5) == ".json" &&
							path.find("data\\prefabs") != std::string::npos)
						{
							json clipboard = util::FileIO::getJson(path);
							if (clipboard.size() > 0)
							{
								for (auto n : browEdit->newNodes) //TODO: should I do this?
									delete n.first;
								browEdit->newNodes.clear();

								for (auto n : clipboard)
								{
									auto newNode = new Node(n["name"].get<std::string>());
									for (auto c : n["components"])
									{
										if (c["type"] == "rswobject")
										{
											auto rswObject = new RswObject();
											from_json(c, *rswObject);
											newNode->addComponent(rswObject);
										}
										if (c["type"] == "rswmodel")
										{
											auto rswModel = new RswModel();
											from_json(c, *rswModel);
											newNode->addComponent(rswModel);
											newNode->addComponent(util::ResourceManager<Rsm>::load("data\\model\\" + util::utf8_to_iso_8859_1(rswModel->fileName)));
											newNode->addComponent(new RsmRenderer());
											newNode->addComponent(new RswModelCollider());
										}
										if (c["type"] == "rswlight")
										{
											auto rswLight = new RswLight();
											from_json(c, *rswLight);
											newNode->addComponent(rswLight);
											newNode->addComponent(new BillboardRenderer("data\\light.png", "data\\light_selected.png"));
											newNode->addComponent(new CubeCollider(5));
										}
										if (c["type"] == "rsweffect")
										{
											auto rswEffect = new RswEffect();
											from_json(c, *rswEffect);
											rswEffect->isTemporaryNode = true;
											newNode->addComponent(rswEffect);
											newNode->addComponent(new BillboardRenderer("data\\effect.png", "data\\effect_selected.png"));
											newNode->addComponent(new CubeCollider(5));

											auto rswEffectRenderer = browEdit->activeMapView->map->rootNode->getComponent<RswEffectRenderer>();
											if (rswEffectRenderer) {
												rswEffectRenderer->registerEffect(rswEffect);
											}
										}
										if (c["type"] == "lubeffect")
										{
											auto lubEffect = new LubEffect();
											from_json(c, *lubEffect);
											newNode->addComponent(lubEffect);
										}
										if (c["type"] == "streffect")
										{
											auto strEffect = new StrEffect();
											from_json(c, *strEffect);
											newNode->addComponent(strEffect);
										}
										if (c["type"] == "lubwindeffect")
										{
											auto lubEffect = new LubWindEffect();
											from_json(c, *lubEffect);
											newNode->addComponent(lubEffect);
										}
										if (c["type"] == "rswsound")
										{
											auto rswSound = new RswSound();
											from_json(c, *rswSound);
											newNode->addComponent(rswSound);
											newNode->addComponent(new BillboardRenderer("data\\sound.png", "data\\sound_selected.png"));
											newNode->addComponent(new CubeCollider(5));
										}
									}
									browEdit->newNodes.push_back(std::pair<Node*, glm::vec3>(newNode, newNode->getComponent<RswObject>()->position));
								}
								glm::vec3 center(0, 0, 0);
								for (auto& n : browEdit->newNodes)
									center += n.second;
								center /= browEdit->newNodes.size();

								browEdit->newNodesCenter = center;
								for (auto& n : browEdit->newNodes)
									n.second = n.second - center;
								browEdit->newNodePlacement = BrowEdit::Ground;
							}
						}
						else if (file.substr(file.size() - 4) == ".wav")
						{
							auto s = new RswSound(util::iso_8859_1_to_utf8(path.substr(9))); //remove data\wav\ 
														Node* newNode = new Node(file);
							newNode->addComponent(new RswObject());
							newNode->addComponent(s);
							newNode->addComponent(new BillboardRenderer("data\\sound.png", "data\\sound_selected.png"));
							newNode->addComponent(new CubeCollider(5));
							browEdit->newNodes.push_back(std::pair<Node*, glm::vec3>(newNode, glm::vec3(0, 0, 0)));
						}
					}
					std::cout << "Click on " << file << std::endl;
				}
				if (ImGui::BeginPopupContextWindow("Object Tags"))
				{
					if (file.substr(file.size() - 4) == ".wav")
					{
						if (ImGui::Button("Play"))
						{
							auto is = util::FileIO::open(path);
							is->seekg(0, std::ios_base::end);
							std::size_t len = is->tellg();
							char* buffer = new char[len];
							is->seekg(0, std::ios_base::beg);
							is->read(buffer, len);
							delete is;

							PlaySound(buffer, NULL, SND_MEMORY | SND_ASYNC);
							delete[] buffer;
						}
					}
					if (ImGui::CollapsingHeader("Actions", ImGuiTreeNodeFlags_DefaultOpen))
					{
						if (ImGui::Button("Add to map"))
							std::cout << "Just click the thing" << std::endl;
						ImGui::SameLine();
						if (file.size() > 5 && (file.substr(file.size() - 4) == ".rsm" || file.substr(file.size() - 5) == ".rsm2") && ImGui::Button("Replace selected models") && browEdit->activeMapView)
						{
							auto ga = new GroupAction();
							for (auto n : browEdit->activeMapView->map->selectedNodes)
								ga->addAction(new ModelChangeAction(n, path)); //path is in ISO
							browEdit->activeMapView->map->doAction(ga, browEdit);
						}
						ImGui::SameLine();
						if (ImGui::Button("Select this model") && browEdit->activeMapView)
						{
							bool first = true;
							auto ga = new GroupAction();
							browEdit->activeMapView->map->rootNode->traverse([&](Node* n)
								{
									auto rswModel = n->getComponent<RswModel>();
									if (rswModel && rswModel->fileName == util::iso_8859_1_to_utf8(path))
									{
										auto sa = new SelectAction(browEdit->activeMapView->map, n, !first, false);
										ga->addAction(sa);
										first = false;
									}
								});
							browEdit->activeMapView->map->doAction(ga, browEdit);
						}
					}
					if (ImGui::CollapsingHeader("Tags", ImGuiTreeNodeFlags_DefaultOpen))
					{
						static std::string newTag;
						ImGui::SetNextItemWidth(100);
						ImGui::InputText("Add Tag", &newTag);
						ImGui::SameLine();
						if (ImGui::Button("Add"))
						{
							browEdit->tagList[newTag].push_back(util::iso_8859_1_to_utf8(path)); //remove data\model\ prefix
							browEdit->tagListReverse[path].push_back(newTag);
							browEdit->saveTagList();
						}
						ImGui::Separator();
						ImGui::Text("Current tags on this model");
						for (auto tag : browEdit->tagListReverse[path])
						{
							ImGui::BulletText(tag.c_str());
							ImGui::SameLine();
							if (ImGui::Button("Remove"))
							{
								browEdit->tagList[tag].erase(std::remove_if(browEdit->tagList[tag].begin(), browEdit->tagList[tag].end(), [&](const std::string& m) { return m == util::iso_8859_1_to_utf8(path); }), browEdit->tagList[tag].end());
								browEdit->tagListReverse[path].erase(std::remove_if(browEdit->tagListReverse[path].begin(), browEdit->tagListReverse[path].end(), [&](const std::string& t) { return t == tag; }), browEdit->tagListReverse[path].end());
								browEdit->saveTagList();
							}

						}
					}

					ImGui::EndPopup();
				}
				else if (ImGui::IsItemHovered())
				{
					if (textureOrigin && !textureOrigin->tryLoaded)
						textureOrigin->reload();
					static std::string lastPopup;
					static std::string desc;
					if (lastPopup != path)
					{
						desc = "";
						lastPopup = path;
						if (path.substr(path.size() - 5) == ".json" &&
							path.find("data\\effects") != std::string::npos)
						{
							auto data = util::FileIO::getJson(path);
							if (data.find("desc") != data.end() && data["desc"].is_string())
								desc = data["desc"].get<std::string>() + "\n\n";
						}
					}
					ImGui::SetTooltip((desc + util::combine(browEdit->tagListReverse[path], "\n")).c_str());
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

	void onDoSearch() {
		std::string filter8859 = util::utf8_to_iso_8859_1(filter);
		currentFilterText = filter8859;
		std::vector<std::string> filterTags = util::split(filter8859, " ");
		filteredFiles.clear();

		for (auto t : browEdit->tagListReverse)
		{
			bool match = true;
			for (auto tag : filterTags)
			{
				bool tagOk = false;
				if (t.first.find(tag) != std::string::npos)
					tagOk = true;
				for (auto fileTag : t.second)
					if (fileTag.find(tag) != std::string::npos)
					{
						tagOk = true;
						break;
					}
				if (!tagOk)
				{
					match = false;
					break;
				}
			}
			if (match)
			{
				if (t.first.find(".bmp") == std::string::npos &&
					t.first.find(".tga") == std::string::npos &&
					t.first.find(".png") == std::string::npos &&
					t.first.find(".gif") == std::string::npos)
					filteredFiles.push_back(util::iso_8859_1_to_utf8(t.first));
			}
		}
	}

	void onShowContentPanel() {
		std::vector<std::string> files;

		for (auto file : windowData->objectWindowSelectedTreeNode->files)
		{
			if (file.find(".rsm") == std::string::npos &&
				file.find(".rsm2") == std::string::npos &&
				file.find(".wav") == std::string::npos &&
				file.find(".json") == std::string::npos)
				continue;
			files.push_back(file);
		}

		processClippedContent((int)files.size(), [&](int idx) {
			buildBox(files[idx], false);
		});
	}
};