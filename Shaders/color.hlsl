cbuffer cbPerObject : register(b0)
{
    float4x4 gWorldViewProj;
    float3 gEyePosW;
};

struct VertexIn
{
    float3 PosL : POSITION;
    float4 Color : COLOR;
};

struct VertexOut
{
    float4 PosH : SV_POSITION;
    float4 Color : COLOR;
    float3 PosW : POSITION;
};

VertexOut VS(VertexIn vin)
{
    VertexOut vout;
    vout.PosH = mul(float4(vin.PosL, 1.0f), gWorldViewProj);
    vout.Color = vin.Color;
    vout.PosW = vin.PosL;
    return vout;
}

float4 PS(VertexOut pin) : SV_Target
{
    float3 ddxP = ddx(pin.PosW);
    float3 ddyP = ddy(pin.PosW);
    float3 n = normalize(cross(ddxP, ddyP));
    float3 l = normalize(float3(0.35f, 0.1f, -2.6f) - pin.PosW);
    float3 v = normalize(gEyePosW - pin.PosW);
    float3 r = reflect(-l, n);

    float3 ambient = 0.65f * pin.Color.rgb;
    float3 diffuse = 0.35f * pin.Color.rgb * saturate(dot(l, n));
    float specular = 0.5f * pow(saturate(dot(v, r)), 32.0f);
    if (dot(l, n) <= 0.0f)
        specular = 0.0f;

    return float4(ambient + diffuse + specular, pin.Color.a);
}
