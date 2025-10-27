// Bind to set=0, binding=0 in Vulkan
[[vk::binding(0, 0)]]
cbuffer TransformBuffer : register(b0, space0)
{
    float4x4 model;
    float4x4 view;
    float4x4 proj;
};

struct VSInput {
    float2 pos   : POSITION; // your 2D position, z=0
    float3 color : COLOR0;
};

struct VSOutput {
    float4 pos   : SV_Position;
    float3 color : COLOR0;
};

VSOutput main(VSInput input)
{
    VSOutput o;

    // Expand to homogeneous local position
    float4 localPos = float4(input.pos, 0.0f, 1.0f);

    // Column-major path: matrix * vector (recommended)
    float4 worldPos = mul(model, localPos);
    float4 viewPos  = mul(view,  worldPos);
    float4 clipPos  = mul(proj,  viewPos);

    o.pos   = clipPos;
    o.color = input.color;
    return o;
}
