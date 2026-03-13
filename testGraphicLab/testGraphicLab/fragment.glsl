#version 330 core
out vec4 FragColor;

in vec3 vWorldPos;
in vec3 vNormal;
in vec2 vTexCoord;
in float vHeight;  

flat in vec3 vFlatNormal;

uniform vec3 baseColor;      
uniform float shininess;   
uniform vec3 viewPos;        

uniform vec3 lightDir;
uniform vec3 lightColor;
uniform vec3 ambientColor;

uniform bool useTexture;
uniform sampler2D diffuseTex;

uniform bool useFlatShading;
uniform bool useToonShading;
uniform bool useFog;

struct FogInfo
{
    float maxDist;
    float minDist;
    vec3 color;
};
uniform FogInfo Fog;

in float dist;

uniform bool useTransparency;
uniform float transparency;

uniform bool useLandscape;

uniform bool useMultiTexture;
uniform sampler2D diffuseTex1;
uniform sampler2D diffuseTex2;

void main() 
{
    vec3 N;

    if (useFlatShading) N = normalize(cross(dFdx(vWorldPos), dFdy(vWorldPos)));
    else N = normalize(vNormal);

    vec3 L = normalize(-lightDir);
    vec3 V = normalize(viewPos - vWorldPos);
    vec3 H = normalize(L + V);

    float diff = max(dot(N, L), 0.0);
    float spec = pow(max(dot(N, H), 0.0), shininess);

    if(useToonShading)
    {
        if(diff>0.75) diff=1.0;
        else if (diff>0.5) diff=0.7;
        else if(diff>0.25) diff=0.4;
        else diff = 0.2;
        
        if(spec>0.5) spec=1.0;
        else spec=0.0;
    }

    vec3 objectColor = baseColor;

    if (useMultiTexture)
    {
        vec2 uv = vTexCoord;

        vec3 texture1 = texture(diffuseTex1, uv * 2.0).rgb;
        vec3 texture2 = texture(diffuseTex2, uv * 3.0).rgb;

        float h = clamp((vWorldPos.y - 0.8) * 4.0, 0.0, 1.0);

        float rim = 1.0 - exp(-h * 3.0);

        vec3 mixedColor = mix(texture1, texture1 * texture2 * 1.5, rim * 0.6);

        objectColor = mixedColor;
    }

    if (useLandscape) 
    {
        float h = clamp((vHeight + 5.0) / 10.0, 0.0, 1.0);
        vec3 lowColor  = vec3(0.05, 0.25, 0.05); 
        vec3 highColor = vec3(0.7, 0.9, 0.5);  
        objectColor = mix(lowColor, highColor, h);
    }
    else if (useTexture) objectColor = texture(diffuseTex, vTexCoord).rgb;

    vec3 color = ambientColor * objectColor + lightColor * (diff * objectColor + 0.25 * spec);

    if (useFog)
    {
        float fogFactor = clamp( (Fog.maxDist-dist) / (Fog.maxDist-Fog.minDist), 0.0, 1.0);
        vec3 shadeColor = color;
        color = mix(Fog.color, color, fogFactor);
    }

    if(useTransparency) FragColor = vec4(color, transparency);
    else FragColor = vec4(color, 1.0);
}
