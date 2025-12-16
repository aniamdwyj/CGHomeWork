#version 410 core

in vec3 vColor;
in float vOpacity;
in vec2 vPixelCoord;   // 像素空间坐标
in mat2 vCov2DInv;     // 2D协方差逆矩阵（像素空间）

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
    
    // 提前剔除（3-sigma以外）
    if (power < -4.5) discard;
    
    float alpha = vOpacity * exp(power);
    
    // Alpha测试
    if (alpha < 0.005) discard;
    
    // 输出（预乘Alpha用于正确混合）
    FragColor = vec4(vColor * alpha, alpha);
}
