#version 410

in vec3 normal;
in vec4 eye;
in vec4 color;
in vec2 uvPos;
in mat3 TBN;

uniform mat4 viewMat;
uniform mat4 projMat;

uniform vec4 ka; // Ambient reflection coefficient
uniform vec4 kd; // Diffuse reflection coefficient  
uniform vec4 ks; // Specular reflection coefficient
uniform uint shininess; // Shininess exponent

uniform sampler2D myTex;
uniform sampler2D normalMap; 
uniform int enableTex;
uniform int enableNorm;
uniform int lightsEnabled;

out vec4 frag_color;

struct Light {
    vec4 position;
    vec4 color;
    float intensity;
};

#define MAX_LIGHTS 8
uniform Light lights[MAX_LIGHTS];
uniform int lightCount;

void main () 
{
    vec4 baseColor = (enableTex == 1) ? texture(myTex, uvPos) : color;

    if (baseColor.a < 0.1) {
        discard;
    }

    if (enableTex == 1 && baseColor.a < 0.99) {
        frag_color = baseColor;
        return;
    }

    vec3 n;
    if (enableNorm == 1) {
        vec3 tangentNormal = texture(normalMap, uvPos).rgb * 2.0 - 1.0;
        tangentNormal.y = -tangentNormal.y;  // Flip Y component
        n = normalize(TBN * tangentNormal);
    } else {
        n = normalize(normal);
    }
    vec3 e = normalize(vec3(eye));

    float lightFactor = mix(0.1, 1.0, float(lightsEnabled));
    vec4 ambient = ka * lightFactor;
    vec4 diffuse = vec4(0.0);
    vec4 specular = vec4(0.0);

    for (int i = 0; i < lightCount; i++) {
        vec3 lightDir;
        if (lights[i].position.w == 0.0) {
            lightDir = normalize(mat3(viewMat) * lights[i].position.xyz);
        } else {
            vec3 lightPosViewSpace = (viewMat * vec4(lights[i].position.xyz, 1.0)).xyz;
            lightDir = normalize(lightPosViewSpace + vec3(eye));  // eye is already negative
        }
        
        float I = lights[i].intensity * lightFactor;

        float diffuseIntensity = max(dot(n, lightDir), 0.0);
        diffuse += I * diffuseIntensity * kd * lights[i].color;

        if (diffuseIntensity > 0.0) {
            vec3 h = normalize(lightDir + e);
            float specIntensity = max(dot(h, n), 0.0);
            specular += I * ks * pow(specIntensity, shininess) * lights[i].color;
        }
    }

    vec3 lighting = (ambient + diffuse + specular).rgb;
    frag_color = vec4(lighting * baseColor.rgb, baseColor.a);
}
