#include "Pch.h"
#include "DebugLineRenderer.h"

DebugLineRenderer& DebugLineRenderer::GetInstance()
{
    // TODO: return ステートメントをここに挿入します
    static DebugLineRenderer instance;
    return instance;
}


#ifdef _DEBUG
#include "Loader/ShaderLoader.h"
#include "Graphics/Graphics.h"
#include "DebugLog.h"
#include <cstring>

using namespace DirectX;

//頂点の大きさがHLSLとあっているか、コンパイル時に確かめる(位置12バイト+色16バイト)
static_assert(sizeof(DirectX::XMFLOAT3) + sizeof(DirectX::XMFLOAT4) == 28, "頂点の大きさがHLSLと合わない");


//---------------------------------------------------------
//初期化
//---------------------------------------------------------
bool DebugLineRenderer::Initialize()
{
	if (!CreateShaders())
	{
		DebugLogWrite("DebugLineRendererのシェーダー作成失敗 / Failed to create shaders for DebugLineRenderer");
		return false;
	}

	if (!CreateBuffers())
	{
		DebugLogWrite("DebugLineRendererのバッファ作成失敗 / Failed to create buffers for DebugLineRenderer");
		return false;
	}

	if (!CreateStates())
	{
		DebugLogWrite("DebugLineRendererのステート作成失敗 / Failed to create states for DebugLineRenderer");
		return false;
	}

	//線を何本も作るので、先にまとめてメモリを確保しておく(毎フレームの確保を減らすため)
	m_vertices.reserve(MAX_VERTEX_COUNT);
	DebugLogWrite("DebugLineRenderer初期化成功 / DebugLineRenderer initialization successful");

    return true;
}

//---------------------------------------------------------
//終了処理
//---------------------------------------------------------
void DebugLineRenderer::UnInitialize()
{
	m_vertices.clear();
	m_blendState.Reset();
	m_depthStencilState.Reset();
	m_constantBuffer.Reset();
	m_vertexBuffer.Reset();
	m_inputLayout.Reset();
	m_pixelShader.Reset();
	m_vertexShader.Reset();
}

//---------------------------------------------------------
//線を1本作る
//---------------------------------------------------------
void DebugLineRenderer::AddLine(const Float2& start, const Float2& end, const Float4& color)
{
	//zは0にする
	m_vertices.push_back({ XMFLOAT3(start.x,start.y,0.0f),color });
	m_vertices.push_back({ XMFLOAT3(end.x,end.y,0.0f),color });
}

//---------------------------------------------------------
//四角形の枠を作る
//---------------------------------------------------------
void DebugLineRenderer::AddRect(const Float2& center, const Float2& size, const Float4& color)
{
	const float halfWidth = size.x * 0.5f;
	const float halfHeight = size.y * 0.5f;

	const Float2 leftTop(center.x - halfWidth, center.y + halfHeight);
	const Float2 rightTop(center.x + halfWidth, center.y + halfHeight);
	const Float2 rightBottom(center.x + halfWidth, center.y - halfHeight);
	const Float2 leftBottom(center.x - halfWidth, center.y - halfHeight);

	AddLine(leftTop, rightTop, color);
	AddLine(rightTop, rightBottom, color);
	AddLine(rightBottom, leftBottom, color);
	AddLine(leftBottom, leftTop, color);

}

//---------------------------------------------------------
//作った線をまとめて描く
//---------------------------------------------------------
void DebugLineRenderer::Render(const DirectX::XMMATRIX& viewProjectionMatrix)
{
	//線が無ければ何もしない
	if (m_vertices.empty())
	{
		return;
	}

	ID3D11DeviceContext* pContext = Graphics::GetInstance().GetContext();

	if (pContext == nullptr || !m_vertexBuffer)
	{
		Clear();
		return;
	}

	//カメラの行列を定数バッファに送る
	D3D11_MAPPED_SUBRESOURCE mappedConstant = {};

	if (SUCCEEDED(pContext->Map(m_constantBuffer.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &mappedConstant)))
	{
		XMStoreFloat4x4(static_cast<XMFLOAT4X4*>(mappedConstant.pData), XMMatrixTranspose(viewProjectionMatrix));
		pContext->Unmap(m_constantBuffer.Get(), 0);
	}

	//描画の設定
	pContext->IASetInputLayout(m_inputLayout.Get());
	pContext->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_LINELIST);	//LINELIST:頂点を2つ1組にして、1本の線として描く
	pContext->VSSetShader(m_vertexShader.Get(), nullptr, 0);
	pContext->PSSetShader(m_pixelShader.Get(), nullptr, 0);
	pContext->VSSetConstantBuffers(0, 1, m_constantBuffer.GetAddressOf());

	const float BLEND_FACTOR[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
	pContext->OMSetBlendState(m_blendState.Get(), BLEND_FACTOR, 0xffffffff);
	pContext->OMSetDepthStencilState(m_depthStencilState.Get(), 0);

	const UINT STRIDE = sizeof(sDebugLineVertex);
	const UINT OFFSET = 0;
	pContext->IASetVertexBuffers(0, 1, m_vertexBuffer.GetAddressOf(), &STRIDE, &OFFSET);
	
	//バッファに入りきらない分は、何回かに分けて描く
	const UINT totalVertexCount = static_cast<UINT>(m_vertices.size());
	for (UINT drawnCount = 0; drawnCount < totalVertexCount; drawnCount += MAX_VERTEX_COUNT)
	{
		const UINT drawCount = (std::min)(MAX_VERTEX_COUNT, totalVertexCount - drawnCount);

		D3D11_MAPPED_SUBRESOURCE mappedVertex = {};

		if (FAILED(pContext->Map(m_vertexBuffer.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &mappedVertex)))
		{
			DebugLogWrite("DebugLineRendererの頂点バッファのMap失敗 / Failed to map vertex buffer");
			break;
		}

		memcpy(mappedVertex.pData, &m_vertices[drawnCount], sizeof(sDebugLineVertex) * drawCount);
		pContext->Unmap(m_vertexBuffer.Get(), 0);

		pContext->Draw(drawCount, 0);
	}

	//ほかの描画(SpriteRendererなど)へ影響を残さないように戻す
	pContext->OMSetBlendState(nullptr, nullptr, 0xffffffff);
	pContext->OMSetDepthStencilState(nullptr, 0);
	pContext->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

	//描いた線は捨てる(次のフレームはまた新しくためる)
	Clear();

}

//---------------------------------------------------------
//
//---------------------------------------------------------
void DebugLineRenderer::Clear()
{
	//中身を消すだけで、確保したメモリは使いまわせるので次のフレームでも使いまわせる
	m_vertices.clear();
}

//---------------------------------------------------------
//シェーダーと入力レイアウトを作成
//---------------------------------------------------------
bool DebugLineRenderer::CreateShaders()
{
	ID3D11Device* pDevice = Graphics::GetInstance().GetDevice();

	if (pDevice == nullptr)
	{
		return false;
	}

	//頂点シェーダー
	Microsoft::WRL::ComPtr<ID3DBlob> vertexShaderBlob;

	if (!ShaderLoader::LoadBlob(
		L"Source/Shader/DebugLineVertexShader.cso",
		L"Source/Shader/DebugLineVertexShader.hlsl",
		"vs_5_0",
		vertexShaderBlob))
	{
		return false;
	}

	HRESULT createVertexShaderResult = pDevice->CreateVertexShader(
		vertexShaderBlob->GetBufferPointer(),
		vertexShaderBlob->GetBufferSize(),
		nullptr,
		m_vertexShader.GetAddressOf());

	if (FAILED(createVertexShaderResult))
	{
		return false;
	}

	//頂点の並びをDirectXへ伝える
	//POSITION：float3つ(先頭なのでオフセット0)
	//COLOR   ：float4つ(位置の後なのでオフセット12)
	D3D11_INPUT_ELEMENT_DESC inputElementDesc[] =
	{
		{ "POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT,    0, 0,  D3D11_INPUT_PER_VERTEX_DATA, 0 },
		{ "COLOR",    0, DXGI_FORMAT_R32G32B32A32_FLOAT, 0, 12, D3D11_INPUT_PER_VERTEX_DATA, 0 },
	};

	HRESULT createInputLayoutResult = pDevice->CreateInputLayout(
		inputElementDesc,
		ARRAYSIZE(inputElementDesc),
		vertexShaderBlob->GetBufferPointer(),
		vertexShaderBlob->GetBufferSize(),
		m_inputLayout.GetAddressOf());

	if (FAILED(createInputLayoutResult))
	{
		return false;
	}

	//ピクセルシェーダー
	Microsoft::WRL::ComPtr<ID3DBlob> pixelShaderBlob;

	if (!ShaderLoader::LoadBlob(
		L"Source/Shader/DebugLinePixelShader.cso",
		L"Source/Shader/DebugLinePixelShader.hlsl",
		"ps_5_0",
		pixelShaderBlob))
	{
		return false;
	}

	HRESULT createPixelShaderResult = pDevice->CreatePixelShader(
		pixelShaderBlob->GetBufferPointer(),
		pixelShaderBlob->GetBufferSize(),
		nullptr,
		m_pixelShader.GetAddressOf());

	return SUCCEEDED(createPixelShaderResult);
}

//---------------------------------------------------------
//貯油店バッファと定数バッファを作成
//---------------------------------------------------------
bool DebugLineRenderer::CreateBuffers()
{
	ID3D11Device* pDevice = Graphics::GetInstance().GetDevice();

	if (pDevice == nullptr)
	{
		return false;
	}

	//頂点バッファ
	//毎フレーム中身を書き換えるので、DYNAMIC(CPUから書き込める)にする
	D3D11_BUFFER_DESC vertexBufferDesc = {};
	vertexBufferDesc.ByteWidth = sizeof(sDebugLineVertex) * MAX_VERTEX_COUNT;
	vertexBufferDesc.Usage = D3D11_USAGE_DYNAMIC;
	vertexBufferDesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
	vertexBufferDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;

	HRESULT createVertexBufferResult = pDevice->CreateBuffer(&vertexBufferDesc, nullptr, m_vertexBuffer.GetAddressOf());

	if (FAILED(createVertexBufferResult))
	{
		return false;
	}

	//定数バッファ(カメラの行列1つ分)
	//定数バッファの大きさは16バイトの倍数でないといけない
	//行列は64バイトなので、そのままで大丈夫
	D3D11_BUFFER_DESC constantBufferDesc = {};
	constantBufferDesc.ByteWidth = sizeof(XMFLOAT4X4);
	constantBufferDesc.Usage = D3D11_USAGE_DYNAMIC;
	constantBufferDesc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
	constantBufferDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;

	HRESULT createConstantBufferResult = pDevice->CreateBuffer(&constantBufferDesc, nullptr, m_constantBuffer.GetAddressOf());

	return SUCCEEDED(createConstantBufferResult);
}

//---------------------------------------------------------
//深度テストを切る設定と、透明を使う設定を作る
//---------------------------------------------------------
bool DebugLineRenderer::CreateStates()
{
	ID3D11Device* pDevice = Graphics::GetInstance().GetDevice();

	if (pDevice == nullptr)
	{
		return false;
	}

	//深度テストをしない(画像の後ろに隠れず、いつも手前に見えるようにするため)
	D3D11_DEPTH_STENCIL_DESC depthStencilDesc = {};
	depthStencilDesc.DepthEnable = FALSE;
	depthStencilDesc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ZERO;
	depthStencilDesc.DepthFunc = D3D11_COMPARISON_ALWAYS;
	depthStencilDesc.StencilEnable = FALSE;

	HRESULT createDepthStencilStateResult = pDevice->CreateDepthStencilState(&depthStencilDesc, m_depthStencilState.GetAddressOf());

	if (FAILED(createDepthStencilStateResult))
	{
		return false;
	}

	//半透明の線を描けるようにする(SpriteRendererの通常の合成と同じ)
	D3D11_BLEND_DESC blendDesc = {};
	blendDesc.RenderTarget[0].BlendEnable = TRUE;
	blendDesc.RenderTarget[0].SrcBlend = D3D11_BLEND_SRC_ALPHA;
	blendDesc.RenderTarget[0].DestBlend = D3D11_BLEND_INV_SRC_ALPHA;
	blendDesc.RenderTarget[0].BlendOp = D3D11_BLEND_OP_ADD;
	blendDesc.RenderTarget[0].SrcBlendAlpha = D3D11_BLEND_ONE;
	blendDesc.RenderTarget[0].DestBlendAlpha = D3D11_BLEND_ZERO;
	blendDesc.RenderTarget[0].BlendOpAlpha = D3D11_BLEND_OP_ADD;
	blendDesc.RenderTarget[0].RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_ALL;

	HRESULT createBlendStateResult = pDevice->CreateBlendState(&blendDesc, m_blendState.GetAddressOf());

	return SUCCEEDED(createBlendStateResult);
}
#else
//---------------------------------------------------------
//Release用：何もしない
//
//宣言は.hに1回だけ書き、中身だけをここで分けているので、
//DebugとReleaseで関数名がずれることはない
//---------------------------------------------------------
bool DebugLineRenderer::Initialize() { return true; }
void DebugLineRenderer::UnInitialize() {}
void DebugLineRenderer::AddLine(const Float2&, const Float2&, const Float4&) {}
void DebugLineRenderer::AddRect(const Float2&, const Float2&, const Float4&) {}
void DebugLineRenderer::Render(const DirectX::XMMATRIX&) {}
void DebugLineRenderer::Clear() {}

#endif