#include "Pch.h"
#include "Window.h"
#include "ImGui/ImGuiManager.h"

//---------------------------------------------------------
//ウィンドウ生成
//---------------------------------------------------------
bool Window::Create(int width, int height, const wchar_t* title, bool isFullScreen)
{
	//ウィンドウクラス情報
	WNDCLASSEX windowClass{};

	windowClass.cbSize = sizeof(WNDCLASSEX);				//構造体サイズを設定
	windowClass.lpfnWndProc = WndProc;					//メッセージ処理関数
	windowClass.hInstance = GetModuleHandle(nullptr);	//実行中のアプリケーション情報
	windowClass.lpszClassName = L"WindowClass";			//ウィンドウクラス名

	//Windowsにウィンドウクラスを登録
	if (RegisterClassEx(&windowClass) == 0)
	{
		return false;
	}

	//ウィンドウにタイトルバーとか枠が含まれているので、サイズを正しくするための対策
	RECT windowRect =
	{
		0,
		0,
		width,
		height
	};
	//AdjustWindowRect(
	//	&windowRect,
	//	WS_OVERLAPPEDWINDOW,
	//	FALSE
	//);

	////ウィンドウを生成
	//m_hWnd = CreateWindowEx(
	//	0,
	//	L"WindowClass",
	//	title,
	//	WS_OVERLAPPEDWINDOW,
	//	CW_USEDEFAULT,
	//	CW_USEDEFAULT,
	//	/*width*/windowRect.right - windowRect.left,
	//	/*height*/windowRect.bottom - windowRect.top,
	//	nullptr,
	//	nullptr,
	//	GetModuleHandle(nullptr),
	//	nullptr
	//);

	DWORD windowStyle = WS_OVERLAPPEDWINDOW;
	int windowX = CW_USEDEFAULT;
	int windowY = CW_USEDEFAULT;
	int windowWidth = width;
	int windowHeight = height;

	if (isFullScreen)
	{
		//フルスクリーン状態
		windowStyle = WS_POPUP;
		//ウィンドウを出すモニター(メインモニター)の範囲を取得
		HMONITOR monitor = MonitorFromPoint(POINT{ 0,0 }, MONITOR_DEFAULTTOPRIMARY);
		MONITORINFO monitorInfo{};
		monitorInfo.cbSize = sizeof(MONITORINFO);
		GetMonitorInfo(monitor, &monitorInfo);
		windowX = monitorInfo.rcMonitor.left;
		windowY = monitorInfo.rcMonitor.top;
		windowWidth = monitorInfo.rcMonitor.right - monitorInfo.rcMonitor.left;
		windowHeight = monitorInfo.rcMonitor.bottom - monitorInfo.rcMonitor.top;
	}
	else
	{
		RECT windowRect = { 0,0,width,height };
		AdjustWindowRect(&windowRect, windowStyle, FALSE);
		windowWidth = windowRect.right - windowRect.left;
		windowHeight = windowRect.bottom - windowRect.top;
	}
	//ウィンドウを生成
	m_hWnd = CreateWindowEx(
		0,
		L"WindowClass",
		title,
		windowStyle,
		windowX,
		windowY,
		windowWidth,
		windowHeight,
		nullptr,
		nullptr,
		GetModuleHandle(nullptr),
		nullptr
	);

	//作成失敗したときはfalseを返す
	if (!m_hWnd)
	{
		return false;
	}

	//ウィンドウ表示
	ShowWindow(m_hWnd, SW_SHOW);

	return true;
}

//---------------------------------------------------------
//Windowsメッセージ処理
//---------------------------------------------------------
LRESULT CALLBACK Window::WndProc(HWND hWnd, UINT msg, WPARAM wp, LPARAM lp)
{
	//ImGuiに入力を渡す
	if (ImGuiManager::WndProcHandler(hWnd, msg, wp, lp))
	{
		return true;
	}

	switch (msg)
	{
	case WM_DESTROY:
	{
		//ウィンドウが閉じられたらWM_QUITを送ってゲームループ終了
		PostQuitMessage(0);
		break;
	}
	case WM_CLOSE: //「x」ボタンが押されたら
	{
		DestroyWindow(hWnd); // メッセージループにWM_QUITを送る
		break;
	}
	case WM_KEYDOWN:
	{
		////ESCキーが押されたらウィンドウを閉じる
		//if (wp == VK_ESCAPE)
		//{
		//	DestroyWindow(hWnd);
		//}
		//return 0;
		break;
	}
	case WM_SETCURSOR:
	{
		SetCursor(LoadCursor(nullptr, IDC_ARROW)); // 矢印カーソルを設定
		break;
	}
	default:
		//未処理メッセージはWindows標準処理に任せる
		return DefWindowProc(hWnd, msg, wp, lp);
	}

	return 0;
}