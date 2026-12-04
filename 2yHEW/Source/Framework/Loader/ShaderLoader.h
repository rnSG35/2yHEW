#pragma once

#include <d3dcompiler.h>
#include <wrl/client.h>

class ShaderLoader
{
public:
	/// <summary>
	/// シェーダーを読み込む
	/// </summary>
	/// <param name="csoPath">csoファイルのパス</param>
	/// <param name="hlslPath">csoが無いときにコンパイルするhlslファイルのパス</param>
	/// <param name="shaderModel">頂点シェーダーなら"vs_5_0"、ピクセルシェーダーなら"ps_5_0"</param>
	/// <param name="shaderBlob">読み込んだシェーダーのデータを受け取る</param>
	/// <returns></returns>
	[[nodiscard]] static bool LoadBlob(
		const wchar_t* csoPath,
		const wchar_t* hlslPath,
		const char* shaderModel,
		Microsoft::WRL::ComPtr<ID3DBlob>& shaderBlob);

private:
	//情報を持たないので、インスタンスは作らない
	ShaderLoader() = delete;
};