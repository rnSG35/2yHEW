#pragma once
#include<Windows.h>

class Window
{
public:
	/// <summary>
	/// ウィンドウ作成
	/// </summary>
	/// <param name="width">ウィンドウの横幅</param>
	/// <param name="height">ウィンドウの縦幅</param>
	/// <param name="title">タイトル(キャプション)</param>
	/// <param name="isFullScreen">trueなら、枠のないウィンドウを画面全体に表示する</param>
	/// <returns></returns>
	bool Create(int width, int height, const wchar_t* title, bool isFullScreen);

	//ウィンドウハンドル取得
	HWND GetHwnd() const { return m_hWnd; }

private:
	//Windowsから送られてくるメッセージの処理
	static LRESULT CALLBACK WndProc(HWND hWnd, UINT msg, WPARAM wp, LPARAM lp);

private:
	//ウィンドウの実体
	HWND m_hWnd = nullptr;
};