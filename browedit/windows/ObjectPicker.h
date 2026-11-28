#pragma once

#include "browedit/BrowEdit.h"
#include <browedit/windows/ObjectWindowObject.h>

#include <string>
#include <vector>

class ObjectPicker
{
public:
	BrowEdit* browEdit;
	std::string windowTitle;
	BrowEdit::WindowData* windowData;

	bool canVerticalLayout = true;
	bool verticalLayoutSet = false;
	bool verticalLayout;

	bool canFilter = false;
	std::string filter;
	std::string currentFilterText = "";
	std::vector<std::string> filteredFiles;

	bool canTreeExplore = true;

	ImGuiStyle* style;
	float window_visible_x2;

	ObjectPicker(BrowEdit* browEdit);

	virtual void showWindow();
	virtual bool beginShowWindow();
	virtual void endShowWindow();

	virtual void showSearchOptions();
	virtual void showTreePanel();
	virtual void onShowTreePanel() {};
	virtual void showContentPanel();

	virtual void buildBox(const std::string& file, bool fullPath) {};
	void postBuildBox();
	virtual void onDoSearch() {};
	virtual void onShowContentPanel() = 0;

	std::map<std::string, ObjectWindowObject*> objectWindowObjects;

	void clearClipboard();
	void buildTreeNodes(util::FileIO::Node* node, std::string parent);
	void startTreeNode(const char* nodeName, const std::string& path);

	void processClippedContent(int itemsSize, const std::function<void(int)>& action);
};