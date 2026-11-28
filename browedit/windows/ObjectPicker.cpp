#include "ObjectPicker.h"
#include "browedit/BrowEdit.h"
#include "browedit/Node.h"

#include <imgui_internal.h>
#include <misc/cpp/imgui_stdlib.h>

ObjectPicker::ObjectPicker(BrowEdit* browEdit) {
	this->browEdit = browEdit;
	this->windowData = &browEdit->windowData;
}

void ObjectPicker::showWindow() {
	if (!beginShowWindow())
		return;

	if (!verticalLayoutSet) {
		verticalLayout = canVerticalLayout && ImGui::GetContentRegionAvail().x < 300;
		verticalLayoutSet = true;
	}

	showSearchOptions();
	showTreePanel();
	showContentPanel();
	endShowWindow();
}

bool ObjectPicker::beginShowWindow() {
	if (!ImGui::Begin(windowTitle.c_str(), &windowData->objectWindowVisible))
	{
		ImGui::End();
		return false;
	}

	return true;
}

void ObjectPicker::endShowWindow() {
	ImGui::End();
}

void ObjectPicker::showSearchOptions() {
	if (canFilter) {
		ImGui::SetNextItemWidth(ImGui::GetWindowSize().x * 0.65f - 50);
		ImGui::InputText("Filter", &filter);
		ImGui::SameLine();
	}

	if (canVerticalLayout) {
		ImGui::Checkbox("##vertical", &verticalLayout);
	}
}

void ObjectPicker::showTreePanel() {
	if (!canTreeExplore)
		return;

	ImGui::BeginChild("left pane", ImVec2(verticalLayout ? 0.0f : 250.0f, verticalLayout ? 200.0f : 0.0f), true);

	onShowTreePanel();

	ImGui::EndChild();

	if (!verticalLayout)
		ImGui::SameLine();
}

void ObjectPicker::showContentPanel() {
	ImGui::BeginChild("right pane", ImVec2(verticalLayout ? 0 : ImGui::GetContentRegionAvail().x, 0), true);
	style = &ImGui::GetStyle();
	window_visible_x2 = ImGui::GetWindowPos().x + ImGui::GetWindowContentRegionMax().x;

	if (canTreeExplore) {
		if (windowData->objectWindowSelectedTreeNode != nullptr && filter == "") {
			onShowContentPanel();
		}
		else if (filter != "") {
			std::string filter8859 = util::utf8_to_iso_8859_1(filter);
			util::tolowerInPlace(filter8859);
			if (currentFilterText != filter8859)
			{
				onDoSearch();
			}
			processClippedContent((int)filteredFiles.size(), [&](int idx) {
				buildBox(filteredFiles[idx], true);
			});
		}
	}
	else {
		onShowContentPanel();
	}

	ImGui::EndChild();
}

void ObjectPicker::postBuildBox() {
	float last_button_x2 = ImGui::GetItemRectMax().x;
	float next_button_x2 = last_button_x2 + style->ItemSpacing.x + browEdit->config.thumbnailSize.x; // Expected position if next button was on same line
	if (next_button_x2 < window_visible_x2)
		ImGui::SameLine();
}

void ObjectPicker::clearClipboard() {
	for (auto n : browEdit->newNodes)
		delete n.first;
	browEdit->newNodes.clear();
}

void ObjectPicker::buildTreeNodes(util::FileIO::Node* node, std::string parent) {
	for (auto f : node->directories)
	{
		int flags = ImGuiTreeNodeFlags_OpenOnDoubleClick;
		if (f.second->directories.size() == 0)
			flags |= ImGuiTreeNodeFlags_Bullet;
		if (f.second == windowData->objectWindowSelectedTreeNode)
			flags |= ImGuiTreeNodeFlags_Selected;

		bool open = ImGui::TreeNodeEx((f.second->name + "##" + parent + f.second->name).c_str(), flags);

		if (ImGui::IsItemClicked())
			windowData->objectWindowSelectedTreeNode = f.second;

		if (open) {
			buildTreeNodes(f.second, parent + f.second->name + "\\");
			ImGui::TreePop();
		}
	}
}

void ObjectPicker::startTreeNode(const char* nodeName, const std::string& path) {
	auto root = util::FileIO::directoryNode(path);
	if (!root)
		return;
	if (ImGui::TreeNodeEx(nodeName, ImGuiTreeNodeFlags_DefaultOpen | ImGuiTreeNodeFlags_OpenOnDoubleClick))
	{
		if (ImGui::IsItemClicked())
			windowData->objectWindowSelectedTreeNode = root;
		buildTreeNodes(root, std::string(nodeName));
		ImGui::TreePop();
	}
	else if (ImGui::IsItemClicked())
		windowData->objectWindowSelectedTreeNode = root;
}

void ObjectPicker::processClippedContent(int itemsSize, const std::function<void(int)>& action) {
	float thumbnailWidth = browEdit->config.thumbnailSize.x;
	float thumbnailHeight = browEdit->config.thumbnailSize.y + 50.0f;
	float spacing = ImGui::GetStyle().ItemSpacing.x;

	float availableWidth = ImGui::GetContentRegionAvail().x;
	int columns = std::max(1, (int)((availableWidth + spacing) / (thumbnailWidth + spacing)));

	int rows = (int)((itemsSize + columns - 1) / columns);

	float rowHeight = thumbnailHeight + ImGui::GetStyle().ItemSpacing.y;

	ImGuiListClipper clipper;
	clipper.Begin(rows, rowHeight);

	while (clipper.Step()) {
		for (int row = clipper.DisplayStart; row < clipper.DisplayEnd; row++)
		{
			for (int col = 0; col < columns; col++)
			{
				const int idx = row * columns + col;
				if (idx >= itemsSize)
					break;

				action(idx);
			}
		}
	}
}