#version 410 core

layout (location = 0) in vec3 aPosition;
layout (location = 1) in vec4 aRotation;
layout (location = 2) in vec3 aScale;
layout (location = 3) in vec3 aColor;
layout (location = 4) in float aOpacity;

out vec3 vColor;
out float vOpacity;
out vec2 vPixelCoord;  // 关键：传递像素空间坐标（不是归一化的！）
out mat2 vCov2DInv;    // 2D协方差逆矩阵（像素空间）
out float vDepth;      // 传递深度用于片段着色器中的距离衰减

uniform mat4 view;
uniform mat4 projection;
uniform vec2 viewportSize;
uniform float focalLength;

void main()
{
    // 1. 变换到视图空间
    vec4 viewPos = view * vec4(aPosition, 1.0);
    float depth = -viewPos.z;
    
    // 裁剪：在相机后面或太近的点（更激进的剔除以减少橙色覆盖）
    if (depth <= 0.8) {  // 剔除距离相机0.8单位以内的点
        gl_Position = vec4(0.0, 0.0, 2.0, 1.0);
        vOpacity = 0.0;
        return;
    }
    
    // 2. 构造3D协方差矩阵 Σ = R * S * S^T * R^T
    float w = aRotation.w, x = aRotation.x, y = aRotation.y, z = aRotation.z;
    mat3 R = mat3(
        1.0 - 2.0*(y*y + z*z), 2.0*(x*y - w*z), 2.0*(x*z + w*y),
        2.0*(x*y + w*z), 1.0 - 2.0*(x*x + z*z), 2.0*(y*z - w*x),
        2.0*(x*z - w*y), 2.0*(y*z + w*x), 1.0 - 2.0*(x*x + y*y)
    );
    
    vec3 s = exp(aScale);
    // 增大高斯球的尺寸以减少丝线感（填补空隙）
    s *= 1.5;  // 放大1.5倍
    mat3 S = mat3(s.x, 0, 0, 0, s.y, 0, 0, 0, s.z);
    mat3 M = R * S;
    mat3 Sigma3D = M * transpose(M);
    
    // 3. 投影到2D（关键部分！）
    // 提取view矩阵的旋转
    mat3 W = mat3(view);
    mat3 T = W * Sigma3D * transpose(W);
    
    // Jacobian矩阵（透视投影）
    float fx = focalLength;
    float fy = focalLength;
    float z2 = depth * depth;
    
    // 完整的Jacobian（3x2）
    mat3x2 J;
    J[0][0] = fx / depth;
    J[0][1] = 0.0;
    J[1][0] = 0.0;
    J[1][1] = fy / depth;
    J[2][0] = -(fx * viewPos.x) / z2;
    J[2][1] = -(fy * viewPos.y) / z2;
    
    // 2D协方差: Σ' = J * T * J^T （结果是2x2矩阵）
    mat2 cov2D;
    // 手动计算矩阵乘法（GLSl 410不支持直接的mat3x2*mat3*mat2x3）
    vec2 Jt0 = vec2(J[0][0], J[1][0]);  // J的第一行的转置
    vec2 Jt1 = vec2(J[0][1], J[1][1]);  // J的第二行的转置
    vec3 Jt2 = vec3(J[2][0], J[2][1], 0.0);
    
    vec3 T0 = T[0];
    vec3 T1 = T[1];
    vec3 T2 = T[2];
    
    // cov2D[0][0] = sum_i sum_j J[i][0] * T[i][j] * J[j][0]
    float c00 = J[0][0] * (T0.x * J[0][0] + T0.y * J[1][0] + T0.z * J[2][0])
              + J[1][0] * (T1.x * J[0][0] + T1.y * J[1][0] + T1.z * J[2][0])
              + J[2][0] * (T2.x * J[0][0] + T2.y * J[1][0] + T2.z * J[2][0]);
              
    float c01 = J[0][0] * (T0.x * J[0][1] + T0.y * J[1][1] + T0.z * J[2][1])
              + J[1][0] * (T1.x * J[0][1] + T1.y * J[1][1] + T1.z * J[2][1])
              + J[2][0] * (T2.x * J[0][1] + T2.y * J[1][1] + T2.z * J[2][1]);
              
    float c11 = J[0][1] * (T0.x * J[0][1] + T0.y * J[1][1] + T0.z * J[2][1])
              + J[1][1] * (T1.x * J[0][1] + T1.y * J[1][1] + T1.z * J[2][1])
              + J[2][1] * (T2.x * J[0][1] + T2.y * J[1][1] + T2.z * J[2][1]);
    
    cov2D = mat2(c00, c01, c01, c11);
    
    // 添加低通滤波（防止奇异矩阵，同时减少锯齿）
    // 增加更多的模糊以填补空隙
    cov2D[0][0] += 0.8;
    cov2D[1][1] += 0.8;
    
    // 4. 计算协方差逆矩阵
    float det = cov2D[0][0] * cov2D[1][1] - cov2D[0][1] * cov2D[1][0];
    if (abs(det) < 0.0001) {
        gl_Position = vec4(0.0, 0.0, 2.0, 1.0);
        vOpacity = 0.0;
        return;
    }
    
    vCov2DInv = mat2(
        cov2D[1][1], -cov2D[0][1],
        -cov2D[1][0], cov2D[0][0]
    ) / det;
    
    // 5. 计算椭圆的半径（基于特征值）
    float trace = cov2D[0][0] + cov2D[1][1];
    float lambda1 = 0.5 * (trace + sqrt(max(0.0, trace * trace - 4.0 * det)));
    float lambda2 = 0.5 * (trace - sqrt(max(0.0, trace * trace - 4.0 * det)));
    
    // 3-sigma 包围框（99.7%置信区间）
    float radius = ceil(3.0 * sqrt(max(lambda1, lambda2)));
    radius = max(radius, 4.0);  // 最小4像素（增加覆盖范围减少空隙）
    
    // 根据深度动态限制半径（越近的点半径限制越小）
    float maxRadius = mix(60.0, 180.0, smoothstep(0.5, 10.0, depth));
    radius = min(radius, maxRadius);
    
    // 6. 投影中心点
    vec4 clipPos = projection * viewPos;
    vec2 ndc = clipPos.xy / clipPos.w;
    vec2 screenCenter = (ndc * 0.5 + 0.5) * viewportSize;
    
    // 7. 生成Quad顶点（正方形包围框）
    vec2 corner;
    if (gl_VertexID == 0) corner = vec2(-1.0, -1.0);
    else if (gl_VertexID == 1) corner = vec2(1.0, -1.0);
    else if (gl_VertexID == 2) corner = vec2(-1.0, 1.0);
    else corner = vec2(1.0, 1.0);
    
    vec2 pixelOffset = corner * radius;
    vec2 screenPos = screenCenter + pixelOffset;
    
    // 转回NDC
    vec2 finalNDC = (screenPos / viewportSize) * 2.0 - 1.0;
    gl_Position = vec4(finalNDC * clipPos.w, clipPos.z, clipPos.w);
    
    // 8. 传递数据（关键：传递像素坐标！）
    vPixelCoord = pixelOffset;  // 单位：像素
    vColor = aColor;
    vOpacity = aOpacity;
    vDepth = depth;  // 传递深度
}
