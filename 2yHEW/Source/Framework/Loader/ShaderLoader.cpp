#include "Pch.h"
#include "ShaderLoader.h"

#include "DebugSystem/DebugLog.h"

#include <d3dcompiler.h>
#pragma comment(lib,"d3dcompiler.lib")

bool ShaderLoader::LoadBlob(const wchar_t* csoPath, const wchar_t* hlslPath, const char* shaderModel, Microsoft::WRL::ComPtr<ID3DBlob>& shaderBlob)
{
    //まずCSOを呼ぶ
    HRESULT readCsoResult = D3DReadFileToBlob(csoPath, shaderBlob.GetAddressOf());

    if (SUCCEEDED(readCsoResult)) return true;

    DebugLogWrite("CSOファイルがないためhlslをコンパイル / CSO not found, compiling hlsl");

    //CSOがなければHLSLをコンパイル
    //Debugではデバッグ情報を付けて最適化を切る(グラフィックスデバッガーで中身を見やすくするため)
    Microsoft::WRL::ComPtr<ID3DBlob>errorBlob;

#ifdef _DEBUG
    const UINT COMPILE_FLAGS = D3DCOMPILE_DEBUG | D3DCOMPILE_SKIP_OPTIMIZATION;
#else
    const UINT COMPILE_FLAGS = D3DCOMPILE_OPTIMIZATION_LEVEL3;
#endif

    HRESULT compileShaderResult = D3DCompileFromFile(
        hlslPath,
        nullptr,
        D3D_COMPILE_STANDARD_FILE_INCLUDE,
        "main",
        shaderModel,
        COMPILE_FLAGS,
        0,
        shaderBlob.GetAddressOf(),
        errorBlob.GetAddressOf());

    if (FAILED(compileShaderResult))
    {
        //HLSLの書き間違いがあれば、その内容をログに残す
        if (errorBlob)
        {
            DebugLogWrite(static_cast<const char*>(errorBlob->GetBufferPointer()));
        }
        DebugLogWrite("シェーダーのコンパイル失敗 / Failed to compile shader");
        return false;
    }

    return true;
}
