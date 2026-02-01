#version 330 core

in vec2 TexCoord;

out vec4 FragColor;

uniform sampler2D textTexture;
uniform vec4 textColor;
uniform float alpha;

void main() {
    vec4 sampled = texture(textTexture, TexCoord);
    FragColor = vec4(textColor.rgb, sampled.a * alpha);
}
