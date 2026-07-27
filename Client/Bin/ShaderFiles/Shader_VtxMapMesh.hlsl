#include "Engine_Shader_Defines.hlsli"

float4x4 g_WorldMatrix, g_ViewMatrix, g_ProjMatrix;
Texture2D g_DiffuseTexture;
Texture2D g_NormalTexture;
Texture2D g_SpecularTexture;
Texture2D g_LightMapTexture;

bool g_bMulti;
Texture2D g_Diffuse2Texture;
Texture2D g_Normal2Texture;
Texture2D g_Specular2Texture;

struct VS_IN
{
    float3 vPosition : POSITION;
    float3 vNormal : NORMAL;
    float3 vTangent : TANGENT;
    float3 vBinormal : BINORMAL;
    float2 vTexcoord : TEXCOORD0;
    float2 vTexcoord2 : TEXCOORD1;
    float2 vTexcoord3 : TEXCOORD2;
    float4 vColor : COLOR0;
};

struct VS_OUT
{
    float4 vPosition : SV_POSITION;
    float4 vNormal : NORMAL;
    float4 vTangent : TANGENT;
    float4 vBinormal : BINORMAL;
    float2 vTexcoord : TEXCOORD0;
    float2 vTexcoord2 : TEXCOORD1;
    float4 vWorldPos : TEXCOORD2;
    float4 vProjPos : TEXCOORD3;
    float4 vColor : TEXCOORD4;
    float2 vTexcoord3 : TEXCOORD5;
};

VS_OUT VS_MAIN(VS_IN In)
{
    VS_OUT Out;


    matrix matWV, matWVP;

    matWV = mul(g_WorldMatrix, g_ViewMatrix);
    matWVP = mul(matWV, g_ProjMatrix);

    Out.vPosition = mul(vector(In.vPosition, 1.f), matWVP);
    Out.vNormal = normalize(mul(vector(In.vNormal, 0.f), g_WorldMatrix));
    Out.vTangent = normalize(mul(vector(In.vTangent, 0.f), g_WorldMatrix));
    Out.vBinormal = normalize(mul(vector(In.vBinormal, 0.f), g_WorldMatrix));
    Out.vTexcoord = In.vTexcoord;
    Out.vTexcoord2 = In.vTexcoord2;
    Out.vWorldPos = mul(vector(In.vPosition, 1.f), g_WorldMatrix);
    Out.vProjPos = Out.vPosition;
    Out.vColor = In.vColor;
    Out.vTexcoord3 = In.vTexcoord3;

    return Out;
}

struct PS_IN
{
    float4 vPosition : SV_POSITION;
    float4 vNormal : NORMAL;
    float4 vTangent : TANGENT;
    float4 vBinormal : BINORMAL;
    float2 vTexcoord : TEXCOORD0;
    float2 vTexcoord2 : TEXCOORD1;
    float4 vWorldPos : TEXCOORD2;
    float4 vProjPos : TEXCOORD3;
    float4 vColor : TEXCOORD4;
    float2 vTexcoord3 : TEXCOORD5;
};

float Compute_BlendFactor(float fVertexAlpha)
{
    return smoothstep(0.35f, 0.65f, fVertexAlpha);
}

vector Sample_BlendedDiffuse(float2 vTexcoord, float2 vTexcoord3, float fBlend)
{
    vector vDiffuse = g_DiffuseTexture.Sample(LinearSampler, vTexcoord);

    if (g_bMulti)
    {
        vector vDiffuse2 = g_Diffuse2Texture.Sample(LinearSampler, vTexcoord3);

        vDiffuse.rgb = sqrt(lerp(vDiffuse.rgb * vDiffuse.rgb, vDiffuse2.rgb * vDiffuse2.rgb, fBlend));
        vDiffuse.a = lerp(vDiffuse.a, vDiffuse2.a, fBlend);
    }

    return vDiffuse;
}

struct PS_OUT
{
    float4 vDiffuse : SV_TARGET0;
    float4 vNormal : SV_TARGET1;
    float4 vDepth : SV_TARGET2;
    float4 vLightMap : SV_TARGET3;
};

PS_OUT PS_MAIN(PS_IN In)
{
    PS_OUT Out;

    float fBlend = Compute_BlendFactor(In.vColor.a);

    vector vMtrlDiffuse = Sample_BlendedDiffuse(In.vTexcoord, In.vTexcoord3, fBlend);
    if (vMtrlDiffuse.a < 0.3f)
        discard;

    vector vNormalDesc = g_NormalTexture.Sample(LinearSampler, In.vTexcoord);
    if (g_bMulti)
        vNormalDesc = lerp(vNormalDesc, g_Normal2Texture.Sample(LinearSampler, In.vTexcoord3), fBlend);

    float3 vNormal;
    if (vNormalDesc.a < 0.3f)
        vNormal = In.vNormal.xyz;
    else
    {
        /* DS normal maps store XY in RG only (B=0); reconstruct Z */
        vNormal.xy = vNormalDesc.xy * 2.f - 1.f;
        vNormal.z = sqrt(saturate(1.f - dot(vNormal.xy, vNormal.xy)));

        float3x3 WorldMatrix = float3x3(In.vTangent.xyz, In.vBinormal.xyz, In.vNormal.xyz);

        vNormal = normalize(mul(vNormal, WorldMatrix));
    }

    vector vMtrlSpecular = g_SpecularTexture.Sample(LinearSampler, In.vTexcoord);
    if (g_bMulti)
        vMtrlSpecular = lerp(vMtrlSpecular, g_Specular2Texture.Sample(LinearSampler, In.vTexcoord3), fBlend);

    Out.vDiffuse = vMtrlDiffuse;
    Out.vNormal = vector((vNormal * 0.5f) + 0.5f, vMtrlSpecular.r);
    Out.vDepth = vector(In.vProjPos.z / In.vProjPos.w, In.vProjPos.w, 0.f, 0.f);
    Out.vLightMap = g_LightMapTexture.Sample(LinearSampler, In.vTexcoord2);

    return Out;
}

struct PS_OUT_BLEND
{
    float4 vColor : SV_TARGET0;
};

PS_OUT_BLEND PS_MAIN_BLEND(PS_IN In)
{
    PS_OUT_BLEND Out;

    vector vMtrlDiffuse = Sample_BlendedDiffuse(In.vTexcoord, In.vTexcoord3, Compute_BlendFactor(In.vColor.a));

    Out.vColor = vMtrlDiffuse;

    return Out;
}

struct PS_OUT_PRIORITY
{
    float4 vColor : SV_TARGET0;
};

PS_OUT_PRIORITY PS_MAIN_PRIORITY(PS_IN In)
{
    PS_OUT_PRIORITY Out;

    vector vMtrlDiffuse = Sample_BlendedDiffuse(In.vTexcoord, In.vTexcoord3, Compute_BlendFactor(In.vColor.a));
    if (vMtrlDiffuse.a < 0.3f)
        discard;

    Out.vColor = vMtrlDiffuse;

    return Out;
}

technique11 DefaultTechnique
{
    pass DefaultPass
    {
        SetRasterizerState(RS_Default);
        SetDepthStencilState(DSS_Default, 0);
        SetBlendState(BS_Default, float4(0.f, 0.f, 0.f, 0.f), 0xffffffff);
        VertexShader = compile vs_5_0 VS_MAIN();
        GeometryShader = NULL;
        PixelShader = compile ps_5_0 PS_MAIN();
    }

    pass BlendPass
    {
        SetRasterizerState(RS_Default);
        SetDepthStencilState(DSS_Depth_NoWrite, 0);
        SetBlendState(BS_AlphaBlend, float4(0.f, 0.f, 0.f, 0.f), 0xffffffff);
        VertexShader = compile vs_5_0 VS_MAIN();
        GeometryShader = NULL;
        PixelShader = compile ps_5_0 PS_MAIN_BLEND();
    }

    pass PriorityPass
    {
        SetRasterizerState(RS_Default);
        SetDepthStencilState(DSS_Default, 0);
        SetBlendState(BS_Default, float4(0.f, 0.f, 0.f, 0.f), 0xffffffff);
        VertexShader = compile vs_5_0 VS_MAIN();
        GeometryShader = NULL;
        PixelShader = compile ps_5_0 PS_MAIN_PRIORITY();
    }
}
