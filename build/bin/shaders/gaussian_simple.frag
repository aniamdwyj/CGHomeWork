#version 410 core

in vec3 vColor;
in float vOpacity;

out vec4 FragColor;

void main()
{
    FragColor = vec4(vColor, vOpacity);
}

