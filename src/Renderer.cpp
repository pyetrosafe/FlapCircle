#include "Renderer.h"
#include <iostream>

Renderer::Renderer()
{
}

Renderer::~Renderer()
{
    glDeleteVertexArrays(1, &this->obstacleVAO);
    glDeleteBuffers(1, &this->obstacleVBO);
    glDeleteBuffers(1, &this->obstacleEBO);
    glDeleteVertexArrays(1, &this->textVAO);
    glDeleteBuffers(1, &this->textVBO);
    // Delete character textures
    for (auto const& [key, val] : this->Characters)
    {
        glDeleteTextures(1, &val.TextureID);
    }
}

void Renderer::Init(float pipeWidth, float pipeGap)
{
    setupObstacleRendering(pipeWidth, pipeGap);
    setupTextRendering();
}

void Renderer::setupObstacleRendering(float pipeWidth, float pipeGap)
{
    std::cout << "Setting up obstacle rendering..." << std::flush << std::endl;
    float rectangleVertices[] = {
         pipeWidth / 2,  0.5f, // Top Right
         pipeWidth / 2, -0.5f, // Bottom Right
        -pipeWidth / 2, -0.5f, // Bottom Left
        -pipeWidth / 2,  0.5f  // Top Left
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
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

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

void Renderer::RenderPlayer(Player& player, Shader& playerShader, const glm::vec4& color, const glm::vec4& gameOverColor, int score, int numColors, bool isGameOver)
{
    player.Render(playerShader, color, gameOverColor, score, numColors, isGameOver);
}

void Renderer::RenderText(Shader& shader, std::string text, float x, float y, float scale, glm::vec3 color)
{
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    // activate corresponding render state
    shader.use();
    glUniform3f(glGetUniformLocation(shader.ID, "textColor"), color.x, color.y, color.z);
    glActiveTexture(GL_TEXTURE0);
    glBindVertexArray(textVAO);

    // iterate through all characters
    std::string::const_iterator c;
    for (c = text.begin(); c != text.end(); c++)
    {
        Character ch = Characters[*c];

        float xpos = x + ch.Bearing.x * scale;
        float ypos = y - (ch.Size.y - ch.Bearing.y) * scale;

        float w = ch.Size.x * scale;
        float h = ch.Size.y * scale;
        // update VBO for each character
        float vertices[6][4] = {
            { xpos,     ypos + h,   0.0f, 0.0f },
            { xpos,     ypos,       0.0f, 1.0f },
            { xpos + w, ypos,       1.0f, 1.0f },

            { xpos,     ypos + h,   0.0f, 0.0f },
            { xpos + w, ypos,       1.0f, 1.0f },
            { xpos + w, ypos + h,   1.0f, 0.0f }
        };
        // render glyph texture over quad
        glBindTexture(GL_TEXTURE_2D, ch.TextureID);
        // update content of VBO memory
        glBindBuffer(GL_ARRAY_BUFFER, textVBO);
        glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(vertices), vertices); // be sure to use glBufferSubData and not glBufferData
        glBindBuffer(GL_ARRAY_BUFFER, 0);
        // render quad
        glDrawArrays(GL_TRIANGLES, 0, 6);
        // now advance cursors for next glyph (note that advance is number of 1/64 pixels)
        x += (ch.Advance >> 6) * scale; // bitshift by 6 to get value in pixels (2^6 = 64 (divide amount of 1/64th pixels by 64 to get amount of pixels))
    }
    glBindVertexArray(0);
    glBindTexture(GL_TEXTURE_2D, 0);
    glDisable(GL_BLEND);
}

void Renderer::RenderObstacles(Shader& obstacleShader, const std::vector<Pipe>& pipes, float pipeWidth, float pipeGap)
{
    obstacleShader.use();
    glBindVertexArray(this->obstacleVAO);

    for(const auto& pipe : pipes) {
        float bottomPipeHeight = (pipe.gap_y_position - pipeGap / 2) + 1.0f;
        glm::mat4 bottomObstacleModel = glm::mat4(1.0f);
        bottomObstacleModel = glm::translate(bottomObstacleModel, glm::vec3(pipe.x_position, -1.0f + bottomPipeHeight / 2.0f, 0.0f));
        bottomObstacleModel = glm::scale(bottomObstacleModel, glm::vec3(1.0f, bottomPipeHeight, 1.0f));
        obstacleShader.setMat4("model", bottomObstacleModel);
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

        float topPipeHeight = 1.0f - (pipe.gap_y_position + pipeGap / 2);
        glm::mat4 topObstacleModel = glm::mat4(1.0f);
        topObstacleModel = glm::translate(topObstacleModel, glm::vec3(pipe.x_position, 1.0f - topPipeHeight / 2.0f, 0.0f));
        topObstacleModel = glm::scale(topObstacleModel, glm::vec3(1.0f, topPipeHeight, 1.0f));
        obstacleShader.setMat4("model", topObstacleModel);
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
    }

    glBindVertexArray(0);
}
