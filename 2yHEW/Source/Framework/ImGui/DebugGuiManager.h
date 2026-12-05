#pragma once

#include <functional>
#include <string>
#include <vector>

class DebugGuiManager
{
public:
	/// <summary>
	/// シングルトン取得
	/// </summary>
	/// <returns></returns>
	static DebugGuiManager& GetInstance();

	/// <summary>
	/// 画面を1つ登録する
	/// </summary>
	/// <param name="title">ウィンドウのタイトル</param>
	/// <param name="drawFunction">ウィンドウの中身を描く関数</param>
	/// <returns>登録の番号。UnregisterPanel()で外すときに使う(Releaseでは-1になる)</returns>
	int RegisterPanel(const std::string& title, std::function<void()>drawFunction);

	/// <summary>
	/// 画面の登録をはすす
	/// </summary>
	/// <param name="panelId">RegisterPanel()の戻り値</param>
	void UnregisterPanel(int panelId);

	/// <summary>
	/// 登録された画面をすべて表示する
	/// </summary>
	void Render();

	/// <summary>
	/// 登録をすべて外す
	/// </summary>
	void Clear();


private:
	DebugGuiManager() = default;
	~DebugGuiManager() = default;
	DebugGuiManager(const DebugGuiManager&) = delete;
	DebugGuiManager& operator=(const DebugGuiManager&) = delete;

	//登録された画面1つ分
	struct sPanel
	{
		int id;                            //登録の番号
		std::string title;                 //ウィンドウのタイトル
		std::function<void()>drawFunction; //中身を描く関数
	};

	//登録された画面
	std::vector<sPanel> m_panels;

	//次に渡す登録の番号(外した願望を使いまわさないように、増やすだけにしておくこと)
	int m_nextPanelId = 0;
};