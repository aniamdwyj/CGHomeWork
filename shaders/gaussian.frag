#version 410 core

in vec3 vColor;
in float vOpacity;
in vec2 vPixelCoord;   // 像素空间坐标
in mat2 vCov2DInv;     // 2D协方差逆矩阵（像素空间）
in float vDepth;       // 深度

out vec4 FragColor;

void main()
{
    // 计算马氏距离（现在单位匹配了！）
    // d = (x - μ)^T * Σ^{-1} * (x - μ)
    // 其中 x = vPixelCoord（像素），Σ^{-1} = vCov2DInv（1/像素²）
    
    vec2 d = vCov2DInv * vPixelCoord;
    float mahalanobis = dot(vPixelCoord, d);
    
    // 高斯权重: exp(-0.5 * mahalanobis)
    float power = -0.5 * mahalanobis;
    
    // 提前剔除（放宽范围以减少空隙）
    if (power < -5.0) discard;
    
    float alpha = vOpacity * exp(power);
    
    // 基于深度的透明度衰减（更激进地降低近距离点的不透明度）
    // 在0.5-3.0单位范围内从0.15渐变到1.0
    float depthFade = smoothstep(0.5, 3.0, vDepth);
    depthFade = mix(0.15, 1.0, depthFade);
    alpha *= depthFade;
    
    // Alpha测试（降低阈值以保留更多细节）
    if (alpha < 0.003) discard;
    
    // 降低颜色饱和度以减少橙色氛围感
    vec3 finalColor = vColor;
    // 将颜色向中性灰调整（降低饱和度）
    float luminance = dot(finalColor, vec3(0.299, 0.587, 0.114));
    finalColor = mix(vec3(luminance), finalColor, 0.75);  // 保留75%的饱和度
    
    // 输出（预乘Alpha用于正确混合）
    FragColor = vec4(finalColor * alpha, alpha);
}
