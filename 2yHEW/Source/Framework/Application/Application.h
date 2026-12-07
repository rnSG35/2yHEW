#pragma once
#include "Window.h"
class Application
{
public:

	//シングルトン取得
	static Application& GetInstance()
	{
		static Application instance;
		return instance;
	}

	bool AppInit(int nShowCmd, bool isFullScreen, int screenWidth, int screenHeight);
	void AppLoop();
	void UnInit();

	//ウィンドウ取得
	Window& GetWindow() { return m_window; }

	//HWND取得
	HWND GetHwnd() { return m_window.GetHwnd(); }

	int GetScreenWidth() const { return m_screenWidth; }
	int GetScreenHeight() const { return m_screenHeight; }

private:
	//コンストラクタ・デストラクタ
	Application() = default;
	~Application() = default;

	//シングルトンをコピーできると、Applicationが複数存在してしまう
	//それをコンパイル時に防ぐため、コピー処理を削除する
	Application(const Application&) = delete;
	Application& operator=(const Application&) = delete;
	Application(const Application&&) = delete;
	Application& operator=(const Application&&) = delete;

	Window m_window;

	int m_screenWidth = 0;
	int m_screenHeight = 0;
};