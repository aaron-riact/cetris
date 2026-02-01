#version 330 core

in vec3 FragPos;
in vec3 Normal;
in vec2 TexCoord;

out vec4 FragColor;

uniform vec4 objectColor;
uniform vec3 lightPos;
uniform vec3 lightColor;
uniform vec3 ambientColor;
uniform float alpha;

void main() {
    // Ambient
    vec3 ambient = ambientColor * objectColor.rgb;
    
    // Diffuse
    vec3 norm = normalize(Normal);
    vec3 lightDir = normalize(lightPos - FragPos);
    float diff = max(dot(norm, lightDir), 0.0);
    vec3 diffuse = diff * lightColor * objectColor.rgb;
    
    vec3 result = ambient + diffuse;
    FragColor = vec4(result, objectColor.a * alpha);
}
