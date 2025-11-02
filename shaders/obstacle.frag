#version 330 core
out vec4 FragColor;

in vec2 TexCoord;

uniform sampler2D image;
uniform bool flipTexture;

void main()
{
    vec2 flippedTexCoord = TexCoord;
    if (flipTexture) {
        flippedTexCoord.y = 1.0 - TexCoord.y;
    }
    vec4 color = texture(image, flippedTexCoord);
    if(color.a < 0.5) {
        discard;
    }
    FragColor = color;
}
