#version 330 core
out vec4 FragColor;

in vec2 TexCoords;

uniform vec3 color;
uniform float cornerRadius;
uniform vec2 rectSize;

void main()
{
    vec2 p = TexCoords * rectSize; // Convert normalized TexCoords to actual coordinates within the rectangle

    // Calculate distances from corners
    vec2 bl = vec2(cornerRadius, cornerRadius); // Bottom-left corner center
    vec2 br = vec2(rectSize.x - cornerRadius, cornerRadius); // Bottom-right corner center
    vec2 tl = vec2(cornerRadius, rectSize.y - cornerRadius); // Top-left corner center
    vec2 tr = vec2(rectSize.x - cornerRadius, rectSize.y - cornerRadius); // Top-right corner center

    float dist = 0.0;

    if (p.x < cornerRadius && p.y < cornerRadius) { // Bottom-left corner
        dist = distance(p, bl);
    } else if (p.x > rectSize.x - cornerRadius && p.y < cornerRadius) { // Bottom-right corner
        dist = distance(p, br);
    } else if (p.x < cornerRadius && p.y > rectSize.y - cornerRadius) { // Top-left corner
        dist = distance(p, tl);
    } else if (p.x > rectSize.x - cornerRadius && p.y > rectSize.y - cornerRadius) { // Top-right corner
        dist = distance(p, tr);
    }

    if (cornerRadius > 0.0 && dist > cornerRadius) {
        discard;
    }

    FragColor = vec4(color, 1.0);
}
