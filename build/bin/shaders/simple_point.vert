#version 410 core

layout (location = 0) in vec3 aPosition;
layout (location = 1) in vec4 aRotation;
layout (location = 2) in vec3 aScale;
layout (location = 3) in vec3 aColor;
layout (location = 4) in float aOpacity;

out vec3 vColor;
out float vOpacity;

uniform mat4 view;
uniform mat4 projection;

void main()
{
    vColor = aColor;
    vOpacity = aOpacity;
    
    vec4 viewPos = view * vec4(aPosition, 1.0);
    gl_Position = projection * viewPos;
    
    // 简单的深度衰减点大小
    float depth = -viewPos.z;
    gl_PointSize = clamp(1000.0 / max(depth, 1.0), 5.0, 50.0);
}

