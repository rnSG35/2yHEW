#include "DebugGuiManager.h"

//---------------------------------------------------------
//シングルトン取得(DebugでもReleaseでも使う)
//---------------------------------------------------------
DebugGuiManager& DebugGuiManager::GetInstance()
{
	// TODO: return ステートメントをここに挿入します
	static DebugGuiManager instance;
	return instance;
}

#ifdef _DEBUG

#include "../../../thirdParty/imgui/include/imgui.h"
#include <algorithm> //std::erase_if

//---------------------------------------------------------
//画面を登録する
//---------------------------------------------------------
int DebugGuiManager::RegisterPanel(const std::string& title, std::function<void()> drawFunction)
{
	const int panelId = m_nextPanelId++;

	m_panels.push_back({ panelId,title,std::move(drawFunction) });

	return panelId;
}

//---------------------------------------------------------
//画面の登録を外す
//---------------------------------------------------------
void DebugGuiManager::UnregisterPanel(int panelId)
{
	std::erase_if(m_panels, [panelId](const sPanel& panel) { return panel.id == panelId; });
}

//---------------------------------------------------------
//登録された画面をすべて表示
//---------------------------------------------------------
void DebugGuiManager::Render()
{
	for (const sPanel& panel : m_panels)
	{
		//項目ごとに別ウィンドウにする
		//Begin()がfalse(ウィンドウをたたんでいる)とき、中身を描かない
		if (ImGui::Begin(panel.title.c_str()))	panel.drawFunction();
		ImGui::End();
	}
}

//---------------------------------------------------------
//登録をすべて外す
//---------------------------------------------------------
void DebugGuiManager::Clear()
{
	m_panels.clear();
}

#else

//---------------------------------------------------------
//Release用
//---------------------------------------------------------

int DebugGuiManager::RegisterPanel(const std::string&, std::function<void()>) { return -1; }
void DebugGuiManager::UnregisterPanel(int) {}
void DebugGuiManager::Render() {}
void DebugGuiManager::Clear() {}

#endif