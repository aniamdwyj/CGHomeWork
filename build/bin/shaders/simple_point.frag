#version 410 core

in vec3 vColor;
in float vOpacity;

out vec4 FragColor;

void main()
{
    // 简单的圆形遮罩
    vec2 coord = gl_PointCoord - vec2(0.5);
    if(length(coord) > 0.5)
        discard;
        
    FragColor = vec4(vColor, vOpacity);
}

