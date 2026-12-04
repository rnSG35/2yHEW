struct PS_IN
{
    float4 position : SV_Position;
    float4 color : COLOR0;
};

float4 main(PS_IN input) : SV_Target
{
    return input.color;
}
