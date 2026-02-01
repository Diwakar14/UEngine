#version 330 core
out vec4 FragColor;

struct Light
{
    vec3 color;
    vec3 position;
};

uniform Light uLight;

in vec2 vUV;
in vec3 vNormal;
in vec3 vFragPos;


uniform sampler2D baseColorTexture;


void main()
{
    vec3 norm = normalize(vNormal);
    vec3 lightDirection = normalize(uLight.position - vFragPos);
    float diff = max(dot(norm, lightDirection),0.0);

    vec3 diffuse = diff * uLight.color;

    vec4 texColor = texture(baseColorTexture, vUV);
    FragColor = texColor * vec4(diffuse, 1.0);
}