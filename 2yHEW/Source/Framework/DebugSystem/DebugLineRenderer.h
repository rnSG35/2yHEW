#pragma once

#include <d3d11.h>
#include <wrl/client.h>
#include <DirectXMath.h>
#include <vector>
#include "../Math/MathTypes.h"

class DebugLineRenderer
{
public:
	/// <summary>
	/// シングルトン取得
	/// </summary>
	/// <returns></returns>
	static DebugLineRenderer& GetInstance();

	/// <summary>
	/// シェーダーやバッファを作る
	/// </summary>
	/// <returns>成功したらtrue(Releaseでは常にtrue)</returns>
	[[nodiscard]] bool Initialize();

	/// <summary>
	/// 作ったものを解放する
	/// </summary>
	void UnInitialize();

	/// <summary>
	/// 線を1本作る、Update()からでも呼べる、描画はRender()で
	/// </summary>
	/// <param name="start">始点(ゲームの座標)</param>
	/// <param name="end">終点(ゲームの座標)</param>
	/// <param name="color">色(x:赤 y:緑 z:青 w:不透明度)</param>
	void AddLine(const Float2& start, const Float2& end, const Float4& color);

	/// <summary>
	/// 四角形の枠を作る、今のところ当たり判定は傾かないため、回転は考えない
	/// </summary>
	/// <param name="center">中心(ゲーム座標)</param>
	/// <param name="size">x:横幅 y:縦幅</param>
	/// <param name="color">色(x:赤 y:緑 z:青 w:不透明度)</param>
	void AddRect(const Float2& center, const Float2& size, const Float4& color);

	/// <summary>
	/// 作った線をまとめて描き、空にする
	/// </summary>
	/// <param name="viewProjectionMatrix">Camera::GetViewProjectionMatrix()で作った行列</param>
	void Render(const DirectX::XMMATRIX& viewProjectionMatrix);

	/// <summary>
	/// 作った線を描かずに空にする
	/// </summary>
	void Clear();

private:
	DebugLineRenderer() = default;
	~DebugLineRenderer() = default;
	DebugLineRenderer(const DebugLineRenderer&) = delete;
	DebugLineRenderer& operator=(const DebugLineRenderer&) = delete;

	//線の頂点、HLSLのVS_INと同じ並びにすること
	struct sDebugLineVertex
	{
		DirectX::XMFLOAT3 position;
		DirectX::XMFLOAT4 color;
	};

	//シェーダーと入力レイアウトを作る
	bool CreateShaders();
	//頂点バッファと定数バッファを作る
	bool CreateBuffers();
	//深度テストを切る設定と、透過を使う設定を作る
	bool CreateStates();

	//1回の描画で送れる頂点の数
	//線分は頂点が2つなので、偶数にすること
	static constexpr UINT MAX_VERTEX_COUNT = 4096;

	//このフレームで作った頂点
	std::vector<sDebugLineVertex> m_vertices;
	Microsoft::WRL::ComPtr<ID3D11VertexShader> m_vertexShader;
	Microsoft::WRL::ComPtr<ID3D11PixelShader> m_pixelShader;
	Microsoft::WRL::ComPtr<ID3D11InputLayout> m_inputLayout;
	//頂点を送るバッファ
	Microsoft::WRL::ComPtr<ID3D11Buffer> m_vertexBuffer;
	//カメラの行列を送るバッファ
	Microsoft::WRL::ComPtr<ID3D11Buffer> m_constantBuffer;
	//深度テストを切る設定(書いた順番で前後を決める)
	Microsoft::WRL::ComPtr<ID3D11DepthStencilState> m_depthStencilState;
	//半透明の線を描くための設定
	Microsoft::WRL::ComPtr<ID3D11BlendState> m_blendState;

};