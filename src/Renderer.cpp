#include "Renderer.h"

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"
#include <iostream>
#include <glm/gtc/matrix_transform.hpp>
#include <vector>
#include <cmath>

Renderer::Renderer() {}

Renderer::~Renderer()
{
    glDeleteVertexArrays(1, &this->obstacleVAO);
    glDeleteBuffers(1, &this->obstacleVBO);
    glDeleteBuffers(1, &this->obstacleEBO);
    glDeleteVertexArrays(1, &this->textVAO);
    glDeleteBuffers(1, &this->textVBO);
    glDeleteVertexArrays(1, &this->rectangleVAO);
    glDeleteBuffers(1, &this->rectangleVBO);
    glDeleteVertexArrays(1, &this->circleVAO);
    glDeleteBuffers(1, &this->circleVBO);
    glDeleteVertexArrays(1, &this->quadOutlineVAO);
    glDeleteBuffers(1, &this->quadOutlineVBO);
    // Delete character textures
    for (auto const& [key, val] : this->Characters)
    {
        glDeleteTextures(1, &val.TextureID);
    }
}

void Renderer::Init(float pipeWidth, float pipeGap)
{
    // Load shaders
    try {
        playerShader = std::make_unique<Shader>("shaders/player.vert", "shaders/player.frag");
        obstacleShader = std::make_unique<Shader>("shaders/obstacle.vert", "shaders/obstacle.frag");
        textShader = std::make_unique<Shader>("shaders/text.vert", "shaders/text.frag");
        rectangleShader = std::make_unique<Shader>("shaders/text_background.vert", "shaders/text_background.frag");
        debugShader = std::make_unique<Shader>("shaders/debug.vert", "shaders/debug.frag");
        LoadTexture("sprites/yellowbird-midflap.png", true, "player_mid");
        LoadTexture("sprites/yellowbird-downflap.png", true, "player_down");
        LoadTexture("sprites/yellowbird-upflap.png", true, "player_up");
        LoadTexture("sprites/pipe-green.png", true, "pipe");
    } catch (const std::exception& e) {
        std::cerr << "Error initializing shaders in Renderer: " << e.what() << std::endl;
        // Handle error appropriately
    }

    setupObstacleRendering(pipeWidth, pipeGap);
    setupTextRendering();
    setupRectangleRendering();
    setupCircleRendering();
    setupQuadOutlineRendering();
}

void Renderer::UpdateProjection(unsigned int width, unsigned int height)
{
    this->projection_ui = glm::ortho(0.0f, static_cast<float>(width), 0.0f, static_cast<float>(height));
    this->projection_world = glm::ortho(-1.0f, 1.0f, -1.0f, 1.0f, -1.0f, 1.0f);
}
void Renderer::setupObstacleRendering(float pipeWidth, float pipeGap)
{
    std::cout << "Setting up obstacle rendering..." << std::flush << std::endl;
    float rectangleVertices[] = {
        // positions         // texture coords
         pipeWidth / 2,  0.5f,  1.0f, 1.0f, // Top Right
         pipeWidth / 2, -0.5f,  1.0f, 0.0f, // Bottom Right
        -pipeWidth / 2, -0.5f,  0.0f, 0.0f, // Bottom Left
        -pipeWidth / 2,  0.5f,  0.0f, 1.0f  // Top Left
    };
    unsigned int rectangleIndices[] = { 0, 1, 3, 1, 2, 3 };

    glGenVertexArrays(1, &this->obstacleVAO);
    glGenBuffers(1, &this->obstacleVBO);
    glGenBuffers(1, &this->obstacleEBO);
    glBindVertexArray(this->obstacleVAO);
    glBindBuffer(GL_ARRAY_BUFFER, this->obstacleVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(rectangleVertices), rectangleVertices, GL_STATIC_DRAW);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, this->obstacleEBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(rectangleIndices), rectangleIndices, GL_STATIC_DRAW);
    
    // position attribute
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    // texture coord attribute
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)(2 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glBindVertexArray(0);
    std::cout << "Obstacle rendering setup complete." << std::flush << std::endl;
}

void Renderer::setupTextRendering()
{
    std::cout << "Setting up text rendering..." << std::endl;
    // FreeType
    FT_Library ft;
    if (FT_Init_FreeType(&ft))
    {
        std::cout << "ERROR::FREETYPE: Could not init FreeType Library" << std::endl;
        return;
    }
    std::cout << "FreeType library initialized." << std::endl;

    FT_Face face;
    // Or can use the font: "fonts/Roboto-Regular.ttf"
    if (FT_New_Face(ft, "fonts/arial.ttf", 0, &face))
    {
        std::cout << "ERROR::FREETYPE: Failed to load font" << std::endl;
        return;
    }
    std::cout << "Font face loaded." << std::endl;

    if (FT_Set_Pixel_Sizes(face, 0, 48))
    {
        std::cout << "ERROR::FREETYPE: Failed to set pixel size" << std::endl;
        return;
    }
    std::cout << "Pixel size set." << std::endl;

    glPixelStorei(GL_UNPACK_ALIGNMENT, 1); // disable byte-alignment restriction
    std::cout << "Pixel store set." << std::endl;

    for (unsigned char c = 0; c < 128; c++)
    {
        // load character glyph
        if (FT_Load_Char(face, c, FT_LOAD_RENDER))
        {
            std::cout << "ERROR::FREETYTPE: Failed to load Glyph for character " << c << std::endl;
            continue;
        }
        // generate texture
        unsigned int texture;
        glGenTextures(1, &texture);
        glBindTexture(GL_TEXTURE_2D, texture);
        glTexImage2D(
            GL_TEXTURE_2D,
            0,
            GL_RED,
            face->glyph->bitmap.width,
            face->glyph->bitmap.rows,
            0,
            GL_RED,
            GL_UNSIGNED_BYTE,
            face->glyph->bitmap.buffer
        );
        // set texture options
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        // now store character for later use
        Character character = {
            texture,
            glm::ivec2(face->glyph->bitmap.width, face->glyph->bitmap.rows),
            glm::ivec2(face->glyph->bitmap_left, face->glyph->bitmap_top),
            static_cast<unsigned int>(face->glyph->advance.x)
        };
        Characters.insert(std::pair<char, Character>(c, character));
    }
    std::cout << "Characters loaded." << std::endl;
    glBindTexture(GL_TEXTURE_2D, 0);
    // destroy FreeType once we're finished
    FT_Done_Face(face);
    FT_Done_FreeType(ft);
    std::cout << "FreeType resources released." << std::endl;

    // configure VAO/VBO for texture quads
    glGenVertexArrays(1, &textVAO);
    glGenBuffers(1, &textVBO);
    glBindVertexArray(textVAO);
    glBindBuffer(GL_ARRAY_BUFFER, textVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(float) * 6 * 4, NULL, GL_DYNAMIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 4, GL_FLOAT, GL_FALSE, 4 * sizeof(float), 0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);

    std::cout << "Text rendering setup complete." << std::endl;
}

void Renderer::setupRectangleRendering()
{
    std::cout << "Setting up rectangle rendering..." << std::flush << std::endl;

    glGenVertexArrays(1, &this->rectangleVAO);
    glGenBuffers(1, &this->rectangleVBO);
    glBindVertexArray(this->rectangleVAO);
    glBindBuffer(GL_ARRAY_BUFFER, this->rectangleVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(float) * 6 * 4, NULL, GL_DYNAMIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 4, GL_FLOAT, GL_FALSE, 4 * sizeof(float), 0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
    std::cout << "Rectangle rendering setup complete." << std::flush << std::endl;
}

void Renderer::RenderPlayer(Player& player, bool isGameOver)
{
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    this->playerShader->use();
    this->playerShader->setMat4("projection", this->projection_world);
    this->playerShader->setInt("image", 0);

    glActiveTexture(GL_TEXTURE0);
    player.getCurrentTexture().Bind();

    player.Render(*this->playerShader, isGameOver);

    glDisable(GL_BLEND);
}

void Renderer::RenderText(std::string text, float x, float y, float scale, glm::vec3 color)
{
    // Render text
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    this->textShader->use();
    this->textShader->setMat4("projection", this->projection_ui);
    this->textShader->setVec3("textColor", color);
    glActiveTexture(GL_TEXTURE0);
    glBindVertexArray(textVAO);

    float original_x = x;
    for (std::string::const_iterator c = text.begin(); c != text.end(); c++)
    {
        Character ch = Characters[*c];
        float xpos = original_x + ch.Bearing.x * scale;
        float ypos = y - (ch.Size.y - ch.Bearing.y) * scale;
        float w = ch.Size.x * scale;
        float h = ch.Size.y * scale;

        float text_vertices[6][4] = {
            { xpos,     ypos + h,   0.0f, 0.0f },
            { xpos,     ypos,       0.0f, 1.0f },
            { xpos + w, ypos,       1.0f, 1.0f },
            { xpos,     ypos + h,   0.0f, 0.0f },
            { xpos + w, ypos,       1.0f, 1.0f },
            { xpos + w, ypos + h,   1.0f, 0.0f }
        };

        glBindTexture(GL_TEXTURE_2D, ch.TextureID);
        glBindBuffer(GL_ARRAY_BUFFER, textVBO);
        glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(text_vertices), text_vertices);
        glDrawArrays(GL_TRIANGLES, 0, 6);
        original_x += (ch.Advance >> 6) * scale;
    }

    glBindVertexArray(0);
    glBindTexture(GL_TEXTURE_2D, 0);
    glDisable(GL_BLEND);
}

void Renderer::RenderTextBox(std::string text, float x, float y, float scale, glm::vec3 color, std::optional<glm::vec3> backgroundColor, float cornerRadius)
{
    // Render background
    if (backgroundColor.has_value()) {
        TextBounds box = GetTextBoundingBox(text, x, y, scale);

        // Add padding
        float padding_x = box.width < 150.0f ? 15.0f : box.width * 0.1f;
        float padding_y = box.height > box.width ? box.height * 0.1f : padding_x * 0.75f;

        // Render background
        float bg_x = x - padding_x;
        float bg_y = box.bottom - padding_y;
        float bg_w = box.width + 2 * padding_x;
        float bg_h = box.height + 2 * padding_y;
        RenderRectangle(bg_x, bg_y, bg_w, bg_h, backgroundColor.value(), cornerRadius);
    }
    RenderText(text, x, y, scale, color);
}

void Renderer::RenderRectangle(float x, float y, float width, float height, glm::vec3 color, float cornerRadius)
{
    this->rectangleShader->use();
    this->rectangleShader->setMat4("projection", this->projection_ui);
    this->rectangleShader->setVec3("color", color);
    this->rectangleShader->setFloat("cornerRadius", cornerRadius);
    this->rectangleShader->setVec2("rectSize", glm::vec2(width, height));

    float vertices[6][4] = {
        { x,      y + height, 0.0f, 0.0f },
        { x,      y,        0.0f, 1.0f },
        { x + width, y,        1.0f, 1.0f },
        { x,      y + height, 0.0f, 0.0f },
        { x + width, y,        1.0f, 1.0f },
        { x + width, y + height, 1.0f, 0.0f }
    };

    glBindVertexArray(this->rectangleVAO);
    glBindBuffer(GL_ARRAY_BUFFER, this->rectangleVBO);
    glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(vertices), vertices);
    glDrawArrays(GL_TRIANGLES, 0, 6);
    glBindVertexArray(0);
}

glm::vec2 Renderer::GetTextSize(std::string text, float scale)
{
    float width = 0;
    float max_height = 0;

    for (std::string::const_iterator c = text.begin(); c != text.end(); c++)
    {
        Character ch = Characters[*c];
        width += (ch.Advance >> 6) * scale; // bitshift by 6 to get value in pixels (2^6 = 64)
        if (ch.Size.y * scale > max_height)
        {
            max_height = ch.Size.y * scale;
        }
    }
    return glm::vec2(width, max_height);
}

TextBounds Renderer::GetTextBoundingBox(std::string text, float x, float y, float scale)
{
    float y_min = y;
    float y_max = y;
    float x_max = x;
    float width = 0;
    float height = 0;

    for (std::string::const_iterator c = text.begin(); c != text.end(); c++)
    {
        Character ch = Characters[*c];

        float ypos = y - (ch.Size.y - ch.Bearing.y) * scale;
        float h = ch.Size.y * scale;

        if (ypos < y_min) y_min = ypos;
        if (ypos + h > y_max) y_max = ypos + h;

        width += (ch.Advance >> 6) * scale; // bitshift by 6 to get value in pixels (2^6 = 64)
    }

    x_max = width + x;
    height = y_max - y_min;

    return {x, y_min, x_max, y_max, width, height};
}

void Renderer::RenderObstacles(const std::vector<Pipe>& pipes, float pipeWidth, float pipeGap)
{
    this->obstacleShader->use();
    this->obstacleShader->setMat4("projection", this->projection_world);
    this->obstacleShader->setInt("image", 0);

    glActiveTexture(GL_TEXTURE0);
    this->GetTexture("pipe").Bind();

    glBindVertexArray(this->obstacleVAO);

    for(const auto& pipe : pipes) {
        float bottomPipeHeight = (pipe.gap_y_position - pipeGap / 2) + 1.0f;
        glm::mat4 bottomObstacleModel = glm::mat4(1.0f);
        bottomObstacleModel = glm::translate(bottomObstacleModel, glm::vec3(pipe.x_position, -1.0f + bottomPipeHeight / 2.0f, 0.0f));
        bottomObstacleModel = glm::scale(bottomObstacleModel, glm::vec3(1.0f, bottomPipeHeight, 1.0f));
        this->obstacleShader->setMat4("model", bottomObstacleModel);
        this->obstacleShader->setBool("flipTexture", false);
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

        float topPipeHeight = 1.0f - (pipe.gap_y_position + pipeGap / 2);
        glm::mat4 topObstacleModel = glm::mat4(1.0f);
        topObstacleModel = glm::translate(topObstacleModel, glm::vec3(pipe.x_position, 1.0f - topPipeHeight / 2.0f, 0.0f));
        topObstacleModel = glm::scale(topObstacleModel, glm::vec3(1.0f, topPipeHeight, 1.0f));
        this->obstacleShader->setMat4("model", topObstacleModel);
        this->obstacleShader->setBool("flipTexture", true);
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
    }

    glBindVertexArray(0);
}

void Renderer::LoadTexture(const char* file, bool alpha, std::string name)
{
    Texture2D texture(file, alpha);
    this->Textures.insert(std::make_pair(name, texture));
}

void Renderer::RenderPlayerCollisionShape(Player& player)
{
    if (!m_RenderDebug) return;

    this->debugShader->use();
    this->debugShader->setMat4("projection", this->projection_world);
    this->debugShader->setVec3("color", glm::vec3(1.0f, 0.0f, 0.0f)); // Red color for the circle

    glm::mat4 model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3(player.Position, 0.0f));
    model = glm::scale(model, glm::vec3(player.Radius, player.Radius, 1.0f));
    this->debugShader->setMat4("model", model);

    glBindVertexArray(this->circleVAO);
    glDrawArrays(GL_LINE_LOOP, 0, 50);
    glBindVertexArray(0);
}

void Renderer::setupCircleRendering()
{
    int numSegments = 50;
    std::vector<float> circleVertices;
    for (int i = 0; i < numSegments; i++) {
        float angle = i * 2.0f * 3.1415926f / numSegments;
        circleVertices.push_back(cos(angle));
        circleVertices.push_back(sin(angle));
    }

    glGenVertexArrays(1, &this->circleVAO);
    glGenBuffers(1, &this->circleVBO);

    glBindVertexArray(this->circleVAO);

    glBindBuffer(GL_ARRAY_BUFFER, this->circleVBO);
    glBufferData(GL_ARRAY_BUFFER, circleVertices.size() * sizeof(float), circleVertices.data(), GL_STATIC_DRAW);

    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glBindVertexArray(0);
}

void Renderer::RenderPlayerRenderShape(Player& player)
{
    if (!m_RenderDebug) return;

    this->debugShader->use();
    this->debugShader->setMat4("projection", this->projection_world);
    this->debugShader->setVec3("color", glm::vec3(0.0f, 1.0f, 0.0f)); // Green color for the quad

    glm::mat4 model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3(player.Position, 0.0f));
    model = glm::scale(model, glm::vec3(player.Radius, player.Radius, 1.0f));
    this->debugShader->setMat4("model", model);

    glBindVertexArray(this->quadOutlineVAO);
    glDrawArrays(GL_LINE_LOOP, 0, 4);
    glBindVertexArray(0);
}

void Renderer::setupQuadOutlineRendering()
{
    float vertices[] = {
        // positions
         1.0f,  1.0f, // top right
         1.0f, -1.0f, // bottom right
        -1.0f, -1.0f, // bottom left
        -1.0f,  1.0f  // top left
    };

    glGenVertexArrays(1, &this->quadOutlineVAO);
    glGenBuffers(1, &this->quadOutlineVBO);

    glBindVertexArray(this->quadOutlineVAO);

    glBindBuffer(GL_ARRAY_BUFFER, this->quadOutlineVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glBindVertexArray(0);
}

Texture2D& Renderer::GetTexture(std::string name)
{
    return this->Textures.at(name);
}
