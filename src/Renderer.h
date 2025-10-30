#ifndef RENDERER_H
#define RENDERER_H

#include <glm/glm.hpp>
#include <memory>
#include "Shader.h"
#include "Player.h"
#include "PipeManager.h"

#include <ft2build.h>
#include FT_FREETYPE_H
#include <map>

struct Character {
    unsigned int TextureID;  // ID handle of the glyph texture
    glm::ivec2   Size;       // Size of glyph
    glm::ivec2   Bearing;    // Offset from baseline to left/top of glyph
    unsigned int Advance;    // Offset to advance to next glyph
};

class Renderer {
public:
    Renderer();
    ~Renderer();

    void Init(float pipeWidth, float pipeGap);
    void RenderPlayer(Player& player, Shader& playerShader, const glm::vec4& color, const glm::vec4& gameOverColor, int score, int numColors, bool isGameOver);
    void RenderObstacles(Shader& obstacleShader, const std::vector<Pipe>& pipes, float pipeWidth, float pipeGap);
    void RenderText(Shader& textShader, std::string text, float x, float y, float scale, glm::vec3 color);

private:
    unsigned int obstacleVBO, obstacleVAO, obstacleEBO;
    unsigned int textVAO, textVBO;
    std::map<char, Character> Characters;
    void setupObstacleRendering(float pipeWidth, float pipeGap);
    void setupTextRendering();
};

#endif