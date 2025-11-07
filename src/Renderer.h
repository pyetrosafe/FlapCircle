#ifndef RENDERER_H
#define RENDERER_H

#include <glm/glm.hpp>
#include <memory>
#include "Shader.h"
#include "Texture.h"
#include "Player.h"
#include "PipeManager.h"

#include <ft2build.h>
#include FT_FREETYPE_H
#include <map>

#include <optional>

/**
 * TextureID:   ID handle of the glyph texture
 * Size:        Size of glyph - Real printed area with alpha color (transparency colors)
 * Bearing:     Offset from baseline to left/top of glyph. Left side padding glyph (It can be negative, moving the area to the right).
 * Advance:     Offset to advance to next glyph
 *
 * To get the full width of the text, loop through each letter:
 *      float total_width = 0;
 *      for (std::string::const_iterator c = text.begin(); c != text.end(); c++) {
 *          total_width += (ch.Advance >> 6) * scale; // It's a bit shift by 6 to get the value in pixels (2^6 = 64).
 *      }
 *
 * To get the final x position of the text, add the total_width with start x position:
 *      x_end_pos = total_width + x_start_pos;
 */
struct Character {
    unsigned int TextureID;
    glm::ivec2   Size;
    glm::ivec2   Bearing;
    unsigned int Advance;
};

struct TextBounds {
    float left, bottom, right, top, width, height;
};

class Renderer {
public:
    bool m_RenderDebug = false;
    Renderer();
    ~Renderer();

    void Init(float pipeWidth, float pipeGap, Player& player);
    void UpdateProjection(unsigned int width, unsigned int height);
    void RenderPlayer(Player& player);
    void RenderPlayerCollisionShape(Player& player);
    void RenderPlayerRenderShape(Player& player);
    void RenderObstacles(const std::vector<Pipe>& pipes, float pipeWidth, float pipeGap);
    void RenderBackground(float deltaTime);
    void RenderText(std::string text, float x, float y, float scale, glm::vec3 color);
    void RenderTextShadow(std::string text, float x, float y, float scale, glm::vec3 color, glm::vec3 shadowColor, float distance = 2.0f, float angleDegrees = -45.0f);
    void RenderTextBox(std::string text, float x, float y, float scale, glm::vec3 color, std::optional<glm::vec4> backgroundColor = std::nullopt, float cornerRadius = 0.0f);
    void RenderRectangle(float x, float y, float width, float height, glm::vec4 color, float cornerRadius = 0.0f);
    glm::vec2 GetTextSize(std::string text, float scale);
    TextBounds GetTextBoundingBox(std::string text, float x, float y, float scale);

    // Font management
    bool LoadFont(const std::string& fontName, const std::string& fontPath);
    void SetDefaultFont(const std::string& fontName);
    void SetFont(const std::string& fontName);

    // Resource management
    void LoadTexture(const char* file, bool alpha, std::string name);
    Texture2D& GetTexture(std::string name);

private:
    unsigned int pipeBodyVBO, pipeBodyVAO, pipeBodyEBO;
    unsigned int pipeHeadVBO, pipeHeadVAO, pipeHeadEBO;
    unsigned int textVAO, textVBO;
    unsigned int rectangleVAO, rectangleVBO;
    unsigned int circleVAO, circleVBO;
    unsigned int quadOutlineVAO, quadOutlineVBO;
    std::map<std::string, Texture2D> Textures;
    std::map<std::string, std::map<char, Character>> Fonts;
    std::string m_defaultFontName;
    std::string m_activeFontName;


    std::unique_ptr<Shader> playerShader;
    std::unique_ptr<Shader> obstacleShader;
    std::unique_ptr<Shader> textShader;
    std::unique_ptr<Shader> rectangleShader;
    std::unique_ptr<Shader> debugShader;
    std::unique_ptr<Shader> backgroundShader;

    glm::mat4 projection_world;
    glm::mat4 projection_ui;

    // Background
    unsigned int backgroundVAO, backgroundVBO;
    float background_x_offset;
    const float background_scroll_speed = 0.15f;


    void setupPipeBodyRendering(float pipeWidth);
    void setupPipeHeadRendering(float pipeWidth);
    void setupBackgroundRendering();
    void setupTextRendering();
    void setupRectangleRendering();
    void setupCircleRendering();
    void setupQuadOutlineRendering();
    void setupPlayerRendering(Player& player);

};

#endif