#version 410 core

out vec4 FragColor;

in vec2 TexCoord;

uniform sampler2D screenTexture;

void main()
{
    vec3 color = texture(screenTexture, TexCoord).rgb;
    
    // 简单的后处理：可以添加更多效果
    FragColor = vec4(color, 1.0);
}






