#version 330 core

in vec3 FragPos;
in vec3 Normal;
in vec3 VertexColor;
in vec2 TexCoord;

out vec4 FragColor;

uniform bool useTexture;
uniform bool noLuz;
uniform sampler2D diffuseTexture;

uniform vec3 Color;
uniform vec3 lightDir;
uniform vec3 lightColor;
uniform vec3 viewPos;

void main()
{
    vec3 norm = normalize(Normal);
    vec3 light = normalize(-lightDir); // Invertimos para simular dirección "hacia el objeto"

    // Luz difusa
    float diff = max(dot(norm, light), 0.0);
    vec3 diffuse = lightColor * diff;

    vec3 colorBase;
    if (useTexture) {
        colorBase = texture(diffuseTexture, TexCoord).rgb;
    } else {
        colorBase = Color;
    }

    if (noLuz){
        FragColor = vec4(colorBase, 1.0);
        return;
    }

    vec3 result = diffuse * colorBase;
    FragColor = vec4(result, 1.0);
}
