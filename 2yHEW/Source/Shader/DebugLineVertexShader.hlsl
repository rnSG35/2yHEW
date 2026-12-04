//C++のDebugLineRendererが送るカメラの行列
cbuffer DebugLineConstant : register(b0)
{
    matrix viewProjection;
}

//C++のsDebugLineVertexと同じ並び
struct VS_IN
{
    float3 position : POSITION;
    float4 color : COLOR0;
};

struct VS_OUT
{
    float4 position : SV_Position;
    float4 color : COLOR0;
};

VS_OUT main(VS_IN input)
{
    VS_OUT output;
    
    //ゲームの座標からガメラの行列で画面の座標に
    //wを1にするのは、行列の移動(カメラの位置)を反映させるため
    output.position = mul(float4(input.position, 1.0f), viewProjection);
    output.color = input.color;
    return output;
}
