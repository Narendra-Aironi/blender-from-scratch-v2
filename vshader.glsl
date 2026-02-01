#version 410

in vec4 vPosition;
in vec4 vColor;
in vec4 vNormal;
in vec2 uvPosition;
in vec3 vTangent;

out vec3 normal;
out vec4 eye;
out vec4 color;
out vec2 uvPos;
out mat3 TBN;

uniform mat4 projMat;
uniform mat4 viewMat;
uniform mat4 rotMat;
uniform sampler2D displacementMap;
uniform int enableDisp;
uniform float dispScale;

void main() {
    vec4 displacedPosition = vPosition;
    
    // Apply displacement mapping if enabled
    if (enableDisp == 1) {
        // Sample displacement map with bilinear filtering using multiple samples
        // This reduces spikiness by smoothing the height values
        vec2 texelSize = vec2(1.0) / vec2(textureSize(displacementMap, 0));
        float height = 0.0;
        
        // 3x3 box filter for smoother displacement
        for (int i = -1; i <= 1; i++) {
            for (int j = -1; j <= 1; j++) {
                vec2 offset = vec2(float(i), float(j)) * texelSize;
                height += textureLod(displacementMap, uvPosition + offset, 0.0).r;
            }
        }
        height /= 9.0;  // Average of 9 samples
        
        // Center the displacement: height [0,1] -> [-0.5, 0.5]
        // This prevents overall shape expansion and reduces spikiness
        height = height - 0.5;
        
        // Displace vertex along normal direction
        displacedPosition = vPosition + vec4(normalize(vNormal.xyz) * height * dispScale, 0.0);
    }
    
    mat4 uModelViewMatrix = projMat * viewMat * rotMat;
    gl_Position = uModelViewMatrix * displacedPosition;

    mat3 normalMatrix = transpose(inverse(mat3(viewMat * rotMat)));
    vec3 N = normalize(normalMatrix * vNormal.xyz);
    vec3 T = normalize(normalMatrix * vTangent);
    T = normalize(T - dot(T, N) * N);  // Gram-Schmidt orthogonalize
    vec3 B = cross(N, T);
    TBN = mat3(T, B, N);
    
    normal = N;
    eye = -(viewMat * rotMat * displacedPosition);  // Eye vector in view space
    color = vColor;
    uvPos = uvPosition;
}
