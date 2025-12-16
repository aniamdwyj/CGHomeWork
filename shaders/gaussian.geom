#version 410 core

layout(points) in;
layout(triangle_strip, max_vertices = 4) out;

in vec3 gPosition[];
in vec4 gRotation[];
in vec3 gScale[];
in vec3 gColor[];
in float gOpacity[];

out vec3 fColor;
out float fOpacity;
out vec2 fTexCoord;

uniform mat4 view;
uniform mat4 projection;
uniform vec2 viewportSize;

void main()
{
    vec3 pos = gPosition[0];
    vec3 color = gColor[0];
    float opacity = gOpacity[0];

    vec4 viewPos = view * vec4(pos, 1.0);
    vec4 clipPos = projection * viewPos;
    
    // 如果在相机背后，剔除
    if (viewPos.z > 0.0) return;

    // 简单的固定大小（像素）
    float size = 20.0;
    
    // 转换为 NDC
    vec3 ndc = clipPos.xyz / clipPos.w;
    
    // 计算屏幕空间的偏移
    vec2 offset = vec2(size) / viewportSize;
    
    // 生成四个顶点
    vec2 offsets[4];
    offsets[0] = vec2(-1.0, -1.0);
    offsets[1] = vec2( 1.0, -1.0);
    offsets[2] = vec2(-1.0,  1.0);
    offsets[3] = vec2( 1.0,  1.0);
    
    for(int i = 0; i < 4; i++) {
        vec2 corner = ndc.xy + offsets[i] * offset;
        gl_Position = vec4(corner * clipPos.w, clipPos.z, clipPos.w);
        
        fColor = color;
        fOpacity = 1.0; // 强制不透明，方便调试
        fTexCoord = offsets[i] * 0.5 + 0.5;
        
        EmitVertex();
    }
    
    EndPrimitive();
}
