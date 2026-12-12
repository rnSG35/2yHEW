#include "Pch.h"
#include "SpriteRenderer.h"

#include "Graphics/Graphics.h"
#include "Texture/Texture.h"
#include "DebugSystem/DebugLineRenderer.h"

#include "DebugSystem/DebugLog.h"

#include <numbers>
#include <d3dcompiler.h>
#pragma comment(lib, "d3dcompiler.lib")

using Microsoft::WRL::ComPtr;
using namespace DirectX;

//スプライト用頂点
namespace
{
	struct sSpriteVertex
	{
		//画面上の頂点位置
		float position[4];

		float color[4];

		//画像のどこを使用するかを表す座標
		float uv[2];
	};

	//度をラジアンに変換するための値
	//sin,cosはラジアンで解散するが、度のほうがわかりやすいはずなので、描画の直前で変換
	constexpr float DEG_TO_RAD = std::numbers::pi_v<float> / 180.0f;

	//1枚あたりの頂点数
	constexpr UINT VERTICES_PER_SPRITE = 6;
	//1枚あたりのfloatの数
	constexpr size_t FLOATS_PER_VERTEX = sizeof(sSpriteVertex) / sizeof(float);
}

//---------------------------------------------------------
//シングルトン取得
//---------------------------------------------------------
SpriteRenderer& SpriteRenderer::GetInstance()
{
	static SpriteRenderer instance;
	return instance;
}

//---------------------------------------------------------
//初期化
//---------------------------------------------------------
bool SpriteRenderer::Initialize(UINT screenWidth, UINT screenHeight)
{
	//描画位置を画面座標から変換するときに使用するため、画面サイズを保存しておく
	m_screenWidth = screenWidth;
	m_screenHeight = screenHeight;

	//最初は「原点が画面中央・等倍」のカメラのしておく
	SetViewProjection(XMMatrixOrthographicLH(
		static_cast<float>(m_screenWidth),
		static_cast<float>(m_screenHeight),
		0.0f, 1.0f));

	if (m_screenWidth == 0 || m_screenHeight == 0)
	{
		DebugLogWrite("SpriteRendererの画面サイズが0 / The SpriteRenderer's screen size is 0");
		return false;
	}

	//シェーダー作成
	if (!CreateShaders())
	{
		DebugLogWrite("SpriteRendererのシェーダー作成失敗 / Failed to create a shader for SpriteRenderer");
		return false;
	}

	//頂点バッファ作成
	if (!CreateVertexBuffer())
	{
		DebugLogWrite("SpriteRendererの頂点バッファ作成失敗 /Failed to create a vertex buffer for SpriteRenderer");
		return false;
	}
	//毎フレームのメモリ確保を減らすため、先に最大の大きさを確保しておく
	m_vertexData.reserve(static_cast<size_t>(MAX_SPRITE_COUNT) * VERTICES_PER_SPRITE * FLOATS_PER_VERTEX);


	//定数バッファ作成
	if (!CreateConstantBuffer())
	{
		DebugLogWrite("SpriteRendererの定数バッファ作成失敗 / Failed to create ConstantBuffer for SpriteRenderer");
		return false;
	}

	//テクスチャの取得方法を作成
	if (!CreateSamplerState())
	{
		DebugLogWrite("SpriteRendererのSamplerState作成失敗 / Failed to create a SamplerState for SpriteRenderer");
		return false;
	}

	//png画像の透過を有効にする設定を作成
	if (!CreateBlendState())
	{
		DebugLogWrite("SpriteRendererのBlendState作成失敗 / Failed to create a BlendState for SpriteRenderer");
		return false;
	}

	//深度テストを使わない設定を作成
	if (!CreateDepthStencilState())
	{
		DebugLogWrite("SpriteRendererのDepthStencilState作成失敗 / Failed to create a DepthStencilState for SpriteRenderer");
		return false;
	}

	//デバッグ用の線を描く仕組みを初期化(Releaseでは何もしない)
	if (!DebugLineRenderer::GetInstance().Initialize())
	{
		DebugLogWrite("DebugLineRenderer初期化失敗 / Failed to initialize DebugLineRenderer");
		return false;
	}

	DebugLogWrite("SpriteRenderer初期化成功 / SpriteRenderer initialization successful");
	return true;
}

//---------------------------------------------------------
//描画の開始
//---------------------------------------------------------
void SpriteRenderer::Begin(const DirectX::XMMATRIX& viewProjectionMatrix)
{
	ID3D11DeviceContext* pContext = Graphics::GetInstance().GetContext();
	if (pContext == nullptr) return;
	SetViewProjection(viewProjectionMatrix);

	//定数バッファに1回だけ送る
	ConstantBufferData constantBufferData = {};
	constantBufferData.vertexColor = COLOR_WHITE;

	XMMATRIX identityMatrix = XMMatrixIdentity();
	XMStoreFloat4x4(&constantBufferData.matrixTex, identityMatrix);
	XMStoreFloat4x4(&constantBufferData.matrixWorld, identityMatrix);

	//C++のHLSLで並べ方を合わせる
	XMStoreFloat4x4(&constantBufferData.matrixProj, XMMatrixTranspose(viewProjectionMatrix));
	D3D11_MAPPED_SUBRESOURCE mappedConstantBuffer = {};
	HRESULT mapConstantBufferResult = pContext->Map(
		m_constantBuffer.Get(),
		0,
		D3D11_MAP_WRITE_DISCARD,
		0,
		&mappedConstantBuffer);
	if (FAILED(mapConstantBufferResult))
	{
		DebugLogWrite("Sprite定数バッファのMap失敗 / Sprite Constant Buffer Map Failure");
		return;
	}
	memcpy(mappedConstantBuffer.pData, &constantBufferData, sizeof(constantBufferData));
	pContext->Unmap(m_constantBuffer.Get(), 0);

	//前のフレームの残りを消して、ためる準備をする
	m_vertexData.clear();
	m_pCurrentSrv = nullptr;
	m_isBegun = true;

}

void SpriteRenderer::End()
{
	//残っている分を描く
	Flush();
	m_isBegun = false;
}

bool SpriteRenderer::LoadVertexShaderBlob(const wchar_t* csoPath, const wchar_t* hlslPath, ComPtr<ID3DBlob>& shaderBlob)
{
	//CSOがあるか確認
	HRESULT readShaderResult = D3DReadFileToBlob(
		csoPath, shaderBlob.GetAddressOf());
	if (SUCCEEDED(readShaderResult))
	{
		DebugLogWrite("VertexShader.cso読み込み成功 / VertexShader.cso loaded successfully");
		return true;
	}
	DebugLogWrite("VertexShader.csoが無いためHLSLをコンパイル / Compile HLSL because VertexShader.cso is missing");
	//HLSLをコンパイル
	ComPtr<ID3DBlob> errorBlob;
	HRESULT compileShaderResult = D3DCompileFromFile(
		hlslPath,
		nullptr,
		D3D_COMPILE_STANDARD_FILE_INCLUDE,
		"main",
		"vs_5_0",
#ifdef _DEBUG
		D3DCOMPILE_DEBUG | D3DCOMPILE_SKIP_OPTIMIZATION,
#else
		D3DCOMPILE_OPTIMIZATION_LEVEL3,
#endif
		0,
		shaderBlob.GetAddressOf(),
		errorBlob.GetAddressOf());

	if (FAILED(compileShaderResult))
	{
		if (errorBlob)
		{
			//DebugLogWrite(static_cast<const char*>(errorBlob->GetBufferPointer()));
		}
		DebugLogWrite("VertexShaderコンパイル失敗 / Vertex Shader Compilation Failed");
		return false;
	}
	DebugLogWrite("VertexShaderコンパイル成功 / Vertex Shader Compilation Successful");
	return true;
}

bool SpriteRenderer::LoadPixelShaderBlob(const wchar_t* csoPath, const wchar_t* hlslPath, ComPtr<ID3DBlob>& shaderBlob)
{
	//csoファイルが存在するか確認
	HRESULT readShaderResult = D3DReadFileToBlob(csoPath,
		shaderBlob.GetAddressOf());
	if (SUCCEEDED(readShaderResult))
	{
		DebugLogWrite("PixelShader.cso読み込み成功 / PixelShader.cso loaded successfully");
		return true;
	}
	DebugLogWrite("PixelShader.csoが無いためHLSLをコンパイル / Compile HLSL because PixelShader.cso is missing");
	ComPtr<ID3DBlob> errorBlob;
	HRESULT compileShaderResult = D3DCompileFromFile(
		hlslPath,
		nullptr,
		D3D_COMPILE_STANDARD_FILE_INCLUDE,
		"main",
		"ps_5_0",
#ifdef _DEBUG
		D3DCOMPILE_DEBUG | D3DCOMPILE_SKIP_OPTIMIZATION,
#else
		D3DCOMPILE_OPTIMIZATION_LEVEL3,
#endif
		0,
		shaderBlob.GetAddressOf(),
		errorBlob.GetAddressOf());
	if (FAILED(compileShaderResult))
	{
		if (errorBlob)
		{
			DebugLogWrite(static_cast<const char*>(errorBlob->GetBufferPointer()));
		}
		return false;
	}
	return true;
}

//---------------------------------------------------------
//シェーダー作成
//---------------------------------------------------------
bool SpriteRenderer::CreateShaders()
{
	ID3D11Device* pDevice = Graphics::GetInstance().GetDevice();

	if (pDevice == nullptr)
	{
		DebugLogWrite("CreateShader時にDeviceがnullptr / Device is nullptr when calling CreateShader");
		return false;
	}

	//コンパイルの頂点シェーダーを受け取る
	ComPtr<ID3DBlob> vertexShaderBlob;

	if (!LoadVertexShaderBlob(
		L"Source/Shader/SpriteVertexShader.cso",
		L"Source/Shader/SpriteVertexShader.hlsl",
		vertexShaderBlob))
	{
		return false;
	}
	//コンパイル結果から頂点シェーダーを作成
	HRESULT createVertexShaderResult = pDevice->CreateVertexShader(
		vertexShaderBlob->GetBufferPointer(),
		vertexShaderBlob->GetBufferSize(),
		nullptr,
		m_vertexShader.GetAddressOf());

	if (FAILED(createVertexShaderResult))
	{
		DebugLogWrite("SpriteVertexShader作成失敗 / Failed to Create SpriteVertexShader");
		return false;
	}

	//InputLayout作成
	//頂点データの構造を設定
	D3D11_INPUT_ELEMENT_DESC inputElementDesc[] =
	{
		{ "POSITION", 0, DXGI_FORMAT_R32G32B32A32_FLOAT , 0,  0, D3D11_INPUT_PER_VERTEX_DATA, 0 },
		{ "COLOR", 0, DXGI_FORMAT_R32G32B32A32_FLOAT , 0,  16, D3D11_INPUT_PER_VERTEX_DATA, 0 },
		{ "TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT	 , 0, 32, D3D11_INPUT_PER_VERTEX_DATA, 0 }
	};

	//C++側の頂点とHLSL側の頂点を関連付ける
	HRESULT createInputLayoutResult = pDevice->CreateInputLayout(
		inputElementDesc,
		ARRAYSIZE(inputElementDesc),
		vertexShaderBlob->GetBufferPointer(),
		vertexShaderBlob->GetBufferSize(),
		m_inputLayout.GetAddressOf());

	if (FAILED(createInputLayoutResult))
	{
		DebugLogWrite("Sprite用InputLayout作成失敗 / Failed to Create InputLayout for Sprite");
		return false;
	}

	//ピクセルシェーダーをコンパイル
	ComPtr<ID3DBlob> pixelShaderBlob;

	if (!LoadPixelShaderBlob(
		L"Source/Shader/SpritePixelShader.cso",
		L"Source/Shader/SpritePixelShader.hlsl",
		pixelShaderBlob))
	{
		return false;
	}

	//コンパイル結果からピクセルシェーダーを作成
	HRESULT createPixelShaderResult = pDevice->CreatePixelShader(
		pixelShaderBlob->GetBufferPointer(),
		pixelShaderBlob->GetBufferSize(),
		nullptr,
		m_pixelShader.GetAddressOf());

	if (FAILED(createPixelShaderResult))
	{
		DebugLogWrite("SpritePixelShader作成失敗 / Failed to Create SpritePixelShader");
		return false;
	}


	DebugLogWrite("Spriteシェーダー作成成功 / Sprite Shader Created Successfully");
	return true;
}


//---------------------------------------------------------
//頂点バッファ作成
//---------------------------------------------------------
bool SpriteRenderer::CreateVertexBuffer()
{
	ID3D11Device* pDevice = Graphics::GetInstance().GetDevice();
	if (pDevice == nullptr)
	{
		DebugLogWrite("CreateVertexBuffer時にDeviceがnullptr / Device is nullptr when calling CreateVertexBuffer");
		return false;
	}

	//四角形は三角形2枚で
	D3D11_BUFFER_DESC vertexBufferDesc = {};
	vertexBufferDesc.ByteWidth = sizeof(sSpriteVertex) * VERTICES_PER_SPRITE * MAX_SPRITE_COUNT;
	//毎回画像の位置は大きさを書き換えるため、D3D11_USAGE_DYNAMICを使用
	vertexBufferDesc.Usage = D3D11_USAGE_DYNAMIC;
	vertexBufferDesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
	vertexBufferDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;

	HRESULT createVertexBufferResult = pDevice->CreateBuffer(
		&vertexBufferDesc,
		nullptr,
		m_vertexBuffer.GetAddressOf());

	if (FAILED(createVertexBufferResult))
	{
		DebugLogWrite("Sprite用のVertexBuffer作成失敗 / Failed to create a vertex buffer for a sprite");
		return false;
	}

	return true;
}

bool SpriteRenderer::CreateConstantBuffer()
{
	ID3D11Device* pDevice = Graphics::GetInstance().GetDevice();

	if (pDevice == nullptr)
	{
		DebugLogWrite("CreateConstantBuffer時にDeviceがnullptr / Device is nullptr when calling CreateConstantBuffer");
		return false;
	}

	D3D11_BUFFER_DESC constantBufferDesc = {};
	//HLSLに毎期あ転送するため、DYNAMICにする
	constantBufferDesc.Usage = D3D11_USAGE_DYNAMIC;
	//ConstantBufferDataのサイズ
	constantBufferDesc.ByteWidth = sizeof(ConstantBufferData);
	//定数バッファとして使用
	constantBufferDesc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
	//CPUから書き換えられるようにする
	constantBufferDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;

	HRESULT createConstantBufferResult = pDevice->CreateBuffer(
		&constantBufferDesc,
		nullptr,
		m_constantBuffer.GetAddressOf());

	if (FAILED(createConstantBufferResult))
	{
		DebugLogWrite("Sprite様ConstantBuffer作成失敗 / Failed to create ConstantBuffer for Sprite");
		return false;
	}

	return true;
}

bool SpriteRenderer::CreateSamplerState()
{
	ID3D11Device* pDevice = Graphics::GetInstance().GetDevice();

	if (pDevice == nullptr)
	{
		DebugLogWrite("CreateSamplerState時にDeviceがnullptr / Device is nullptr when calling CreateSamplerState");
		return false;
	}

	D3D11_SAMPLER_DESC samplerDesc = {};

	//画像を拡大縮小した時に周囲の画素を補間して滑らかに表示する設定
	samplerDesc.Filter = D3D11_FILTER_MIN_MAG_MIP_LINEAR;
	//UVが0~1の範囲を超えた場合、画像の端の色を使用する
	samplerDesc.AddressU = D3D11_TEXTURE_ADDRESS_CLAMP;
	samplerDesc.AddressV = D3D11_TEXTURE_ADDRESS_CLAMP;
	samplerDesc.AddressW = D3D11_TEXTURE_ADDRESS_CLAMP;
	samplerDesc.MaxLOD = D3D11_FLOAT32_MAX;

	HRESULT createSamplerResult = pDevice->CreateSamplerState(
		&samplerDesc,
		m_samplerState.GetAddressOf());

	if (FAILED(createSamplerResult))
	{
		DebugLogWrite("Sprite用SamplerState作成失敗 / Failed to create a SamplerState for Sprite");
		return false;
	}

	return true;
}

//---------------------------------------------------------
//ブレンドステート作成
//---------------------------------------------------------
bool SpriteRenderer::CreateBlendState()
{
	ID3D11Device* pDevice = Graphics::GetInstance().GetDevice();

	if (pDevice == nullptr)
	{
		DebugLogWrite("CreateBlendState時にDeviceがnullptr / Device is nullptr when calling CreateBlendState");
		return false;
	}

	D3D11_BLEND_DESC alphaBlendDesc = {};

	//透明度を使った描画を有効にする
	alphaBlendDesc.RenderTarget[0].BlendEnable = TRUE;
	//最終色の計算
	//画像の色 x 画像の透明度 + 背景の色 x ( 1 - 画像の透明度 )
	alphaBlendDesc.RenderTarget[0].SrcBlend = D3D11_BLEND_SRC_ALPHA;
	alphaBlendDesc.RenderTarget[0].DestBlend = D3D11_BLEND_INV_SRC_ALPHA;
	alphaBlendDesc.RenderTarget[0].BlendOp = D3D11_BLEND_OP_ADD;
	alphaBlendDesc.RenderTarget[0].SrcBlendAlpha = D3D11_BLEND_ONE;
	alphaBlendDesc.RenderTarget[0].DestBlendAlpha = D3D11_BLEND_ZERO;
	alphaBlendDesc.RenderTarget[0].BlendOpAlpha = D3D11_BLEND_OP_ADD;
	alphaBlendDesc.RenderTarget[0].RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_ALL;

	HRESULT createAlphaBlendStateResult = pDevice->CreateBlendState(
		&alphaBlendDesc,
		m_alphaBlendState.GetAddressOf());

	if (FAILED(createAlphaBlendStateResult))
	{
		DebugLogWrite("Sprite用AlphaBlendState作成失敗 / Failed to Create an AlphaBlendState for a Sprite");
		return false;
	}

	//加算合成
	D3D11_BLEND_DESC additiveBlendDesc = {};
	additiveBlendDesc.RenderTarget[0].BlendEnable = TRUE;
	additiveBlendDesc.RenderTarget[0].SrcBlend = D3D11_BLEND_SRC_ALPHA;
	additiveBlendDesc.RenderTarget[0].DestBlend = D3D11_BLEND_ONE;
	additiveBlendDesc.RenderTarget[0].BlendOp = D3D11_BLEND_OP_ADD;
	additiveBlendDesc.RenderTarget[0].SrcBlendAlpha = D3D11_BLEND_ONE;
	additiveBlendDesc.RenderTarget[0].DestBlendAlpha = D3D11_BLEND_ONE;
	additiveBlendDesc.RenderTarget[0].BlendOpAlpha = D3D11_BLEND_OP_ADD;
	additiveBlendDesc.RenderTarget[0].RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_ALL;

	HRESULT createAdditiveBlendStateResult = pDevice->CreateBlendState(
		&additiveBlendDesc,
		m_additiveBlendState.GetAddressOf());

	if (FAILED(createAdditiveBlendStateResult))
	{
		DebugLogWrite(
			"Sprite用AdditiveBlendState作成失敗 / Failed to create an AdditiveBlendState for a sprite");
		return false;
	}
	return true;
}

bool SpriteRenderer::CreateDepthStencilState()
{
	ID3D11Device* pDevice = Graphics::GetInstance().GetDevice();
	if (pDevice == nullptr)
	{
		DebugLogWrite("CreateDepthStencilState時にDeviceがnullptr / Device is nullptr when calling CreateDepthStencilState");
		return false;
	}

	D3D11_DEPTH_STENCIL_DESC depthStencilDesc = {};

	//深度テストをしない
	//前後お関係は描画した順番で決める(後に書いたものが手前)
	depthStencilDesc.DepthEnable = FALSE;
	//深度を書き込まない
	//透明部分が「見えない壁」になるのを防ぐ
	depthStencilDesc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ZERO;
	depthStencilDesc.DepthFunc = D3D11_COMPARISON_ALWAYS;
	//ステンシル(型抜き)も使わない
	depthStencilDesc.StencilEnable = FALSE;

	HRESULT createDepthStencilStateResult = pDevice->CreateDepthStencilState(
		&depthStencilDesc,
		m_depthStencilState.GetAddressOf());

	if (FAILED(createDepthStencilStateResult))
	{
		DebugLogWrite("Sprite用DepthStencilState作成失敗 / Failed to create a DepthStencilState for Sprite");
		return false;
	}
	return true;
}

void SpriteRenderer::Flush()
{
	//ためていなければ何もしない
	if (m_vertexData.empty() || m_pCurrentSrv == nullptr) return;

	ID3D11DeviceContext* pContext = Graphics::GetInstance().GetContext();

	if (pContext == nullptr)
	{
		m_vertexData.clear();
		return;
	}

	//ためた頂点をまとめて頂点バッファにコピー
	D3D11_MAPPED_SUBRESOURCE mappedResource = {};
	HRESULT mapVertexBufferResult = pContext->Map(m_vertexBuffer.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &mappedResource);

	if (FAILED(mapVertexBufferResult))
	{
		DebugLogWrite("Sprite頂点バッファのMap失敗 / SpriteVertexBuffer Mapping Failure");
		m_vertexData.clear();
		return;
	}
	memcpy(mappedResource.pData, m_vertexData.data(), m_vertexData.size() * sizeof(float));
	pContext->Unmap(m_vertexBuffer.Get(), 0);

	//頂点バッファ・入力レイアウト・形
	UINT stride = sizeof(sSpriteVertex);
	UINT offset = 0;
	ID3D11Buffer* pVertexBuffer = m_vertexBuffer.Get();
	pContext->IASetVertexBuffers(0, 1, &pVertexBuffer, &stride, &offset);
	pContext->IASetInputLayout(m_inputLayout.Get());
	pContext->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

	//シェーダーと定数バッファ(カメラの行列はBegin()で送ってある)
	pContext->VSSetShader(m_vertexShader.Get(), nullptr, 0);
	pContext->PSSetShader(m_pixelShader.Get(), nullptr, 0);
	ID3D11Buffer* pConstantBuffer = m_constantBuffer.Get();
	pContext->VSSetConstantBuffers(0, 1, &pConstantBuffer);

	//画像とサンプラー
	pContext->PSSetShaderResources(0, 1, &m_pCurrentSrv);
	ID3D11SamplerState* pSamplerState = m_samplerState.Get();
	pContext->PSSetSamplers(0, 1, &pSamplerState);

	//合成方法
	ID3D11BlendState* pBlendState =
		(m_currentBlendMode == eSpriteBlendMode::ADDITIVE) ? m_additiveBlendState.Get() : m_alphaBlendState.Get();

	const float BLEND_FACTOR[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
	pContext->OMSetBlendState(pBlendState, BLEND_FACTOR, 0xffffffff);
	pContext->OMSetDepthStencilState(m_depthStencilState.Get(), 0);

	//ためた頂点をまとめて描く
	const UINT vertexCount = static_cast<UINT>(m_vertexData.size() / FLOATS_PER_VERTEX);
	pContext->Draw(vertexCount, 0);

	//ほかの描画(DebugLineRendererなど)へ影響を残さないように戻す
	pContext->OMSetBlendState(nullptr, nullptr, 0xffffffff);
	pContext->OMSetDepthStencilState(nullptr, 0);

	//描いた分を空にする(確保したメモリは残るので使い回せる)
	m_vertexData.clear();
}

//---------------------------------------------------------
//画像描画
//---------------------------------------------------------
void SpriteRenderer::Draw(Texture* pTexture, float x, float y, float width, float height, const Float4& color,
	eSpriteBlendMode blendMode, float rotationDegrees, const Float4& uvRect)
{
	if (pTexture == nullptr)
	{
		DebugLogWrite("SpriteRenderer::DrawのTextureがnullptr");
		return;
	}

	ID3D11DeviceContext* pContext = Graphics::GetInstance().GetContext();

	if (pContext == nullptr)
	{
		DebugLogWrite("SpriteRenderer::Draw時にContextがnullptr");
		return;
	}

	//中心から見た、画像の半分の大きさ
	const float halfWidth = width * 0.5f;
	const float halfHeight = height * 0.5f;

	//回転に使うsin,cos
	const float radian = rotationDegrees * DEG_TO_RAD;
	const float sinValue = std::sin(radian);
	const float cosValue = std::cos(radian);

	//中心から見た角の位置を回転させて、ゲームの座標にする
	//offsetX,offsetY-->中心から見た角の位置(ピクセル)
	//戻り値-->画面上の位置(DirectXの座標)
	//ラムダ式にしているのは、4つの角で同じ計算をするため
	auto toWorld = [&](float offsetX, float offsetY)
		{
			//回転
			const float rotatedX = offsetX * cosValue - offsetY * sinValue;
			const float rotatedY = offsetX * sinValue + offsetY * cosValue;

			////中心の位置に戻して、ピクセルの座標にする
			//const float pixelX = centerX + rotatedX;
			//const float pixelY = centerY + rotatedY;

			////ピクセルの座標をDirectXの座標に変換する
			//const float screenX = (pixelX / static_cast<float>(m_screenWidth)) * 2.0f - 1.0f;
			//const float screenY = 1.0f - (pixelY / static_cast<float>(m_screenHeight)) * 2.0f;
			//return Float2(screenX, screenY);

			return Float2(x + rotatedX, y + rotatedY);
		};

	//4つの角の位置(回転後)
	const Float2 leftTop = toWorld(-halfWidth, halfHeight);
	const Float2 rightTop = toWorld(halfWidth, halfHeight);
	const Float2 leftBottom = toWorld(-halfWidth, -halfHeight);
	const Float2 rightBottom = toWorld(halfWidth, -halfHeight);

	//UVの範囲
	//今までは0と1で固定(画像全体)だったが、
	//スプライトシートの1コマだけを使えるように、受け取った範囲を使う
	const float uvLeft = uvRect.x;
	const float uvTop = uvRect.y;
	const float uvRight = uvRect.z;
	const float uvBottom = uvRect.w;


	//Begin()を呼び忘れていたら描かない
	//定数バッファ(カメラの行列)が送られておらず、正しい位置に描けないため
	if (!m_isBegun)
	{
		DebugLogWrite("SpriteRenderer::Begin()が呼ばれていない / SpriteRenderer::Begin() was not called");
		return;
	}

	ID3D11ShaderResourceView* pSrv = pTexture->GetSRV();

	//画像か合成方法が前と違ったら、それまでの分を先に描く
	//1回のDrawで使える画像と合成方法は1つだけなので、
	//違うものが来たら、まとめる単位を区切る
	//描く順番は変えないので、前後関係(zの順番)は今まで通り守られる
	if (pSrv != m_pCurrentSrv || blendMode != m_currentBlendMode)
	{
		Flush();
		m_pCurrentSrv = pSrv;
		m_currentBlendMode = blendMode;
	}

	//頂点バッファに入りきらなくなったら、いったん描く
	const size_t maxFloatCount = static_cast<size_t>(MAX_SPRITE_COUNT) * VERTICES_PER_SPRITE * FLOATS_PER_VERTEX;

	if (m_vertexData.size() + VERTICES_PER_SPRITE * FLOATS_PER_VERTEX > maxFloatCount)
	{
		Flush();
	}

	//---------------------------------------------------------
	//四角形を構成する6頂点
	//
	//色は定数バッファではなく頂点に入れる(1枚ごとに定数バッファを書き換えずに済むため)
	//---------------------------------------------------------
	const sSpriteVertex vertices[VERTICES_PER_SPRITE] =
	{
		{ { leftTop.x,     leftTop.y,     0.0f, 1.0f },{ color.x, color.y, color.z, color.w },{ uvLeft,  uvTop } },
		{ { rightTop.x,    rightTop.y,    0.0f, 1.0f },{ color.x, color.y, color.z, color.w },{ uvRight, uvTop } },
		{ { leftBottom.x,  leftBottom.y,  0.0f, 1.0f },{ color.x, color.y, color.z, color.w },{ uvLeft,  uvBottom } },
		{ { leftBottom.x,  leftBottom.y,  0.0f, 1.0f },{ color.x, color.y, color.z, color.w },{ uvLeft,  uvBottom } },
		{ { rightTop.x,    rightTop.y,    0.0f, 1.0f },{ color.x, color.y, color.z, color.w },{ uvRight, uvTop } },
		{ { rightBottom.x, rightBottom.y, 0.0f, 1.0f },{ color.x, color.y, color.z, color.w },{ uvRight, uvBottom } },
	};

	//配列の最後に足す(まだ描かない)
	const float* pVertexFloats = reinterpret_cast<const float*>(vertices);
	m_vertexData.insert(m_vertexData.end(), pVertexFloats, pVertexFloats + VERTICES_PER_SPRITE * FLOATS_PER_VERTEX);
}

//---------------------------------------------------------
//終了処理
//---------------------------------------------------------
void SpriteRenderer::UnInitialize()
{
	m_samplerState.Reset();
	m_vertexBuffer.Reset();
	m_constantBuffer.Reset();
	m_inputLayout.Reset();
	m_pixelShader.Reset();
	m_vertexShader.Reset();
	m_depthStencilState.Reset();
	m_additiveBlendState.Reset();
	m_alphaBlendState.Reset();
	m_vertexData.clear();
	m_pCurrentSrv = nullptr;

	DebugLogWrite("SpriteRenderer終了処理完了 / SpriteRenderer Cleanup Complete");
}

void SpriteRenderer::SetViewProjection(const DirectX::XMMATRIX& viewProjectionMatrix)
{
	XMStoreFloat4x4(&m_viewProjection, viewProjectionMatrix);
}