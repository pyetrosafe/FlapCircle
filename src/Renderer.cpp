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
    glDeleteVertexArrays(1, &this->textBackgroundVAO);
    glDeleteBuffers(1, &this->textBackgroundVBO);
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

    // Setup text background
    this->textBackgroundShader = Shader("shaders/text_background.vert", "shaders/text_background.frag");
    glGenVertexArrays(1, &this->textBackgroundVAO);
    glGenBuffers(1, &this->textBackgroundVBO);
    glBindVertexArray(this->textBackgroundVAO);
    glBindBuffer(GL_ARRAY_BUFFER, this->textBackgroundVBO);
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

void Renderer::RenderText(Shader& shader, std::string text, float x, float y, float scale, glm::vec3 color, glm::mat4 projection, std::optional<glm::vec3> backgroundColor)
{
    if (backgroundColor.has_value())
    {
        // First pass: calculate bounding box
        float x_cursor = x;
        float y_min = y;
        float y_max = y;
        float total_width = 0;

        for (std::string::const_iterator c = text.begin(); c != text.end(); c++)
        {
            Character ch = Characters[*c];
            float ypos = y - (ch.Size.y - ch.Bearing.y) * scale;
            float h = ch.Size.y * scale;
            if (ypos < y_min) y_min = ypos;
            if (ypos + h > y_max) y_max = ypos + h;
            x_cursor += (ch.Advance >> 6) * scale;
        }
        total_width = x_cursor - x;

        // Add padding
        float padding_x = total_width * 0.1f;
        float padding_y = (y_max - y_min) * 0.1f;

        // Render background
        this->textBackgroundShader.use();
        this->textBackgroundShader.setMat4("projection", projection);
        this->textBackgroundShader.setVec3("color", backgroundColor.value());

        float bg_x = x - padding_x;
        float bg_y = y_min - padding_y;
        float bg_w = total_width + 2 * padding_x;
        float bg_h = (y_max - y_min) + 2 * padding_y;

        float vertices[6][4] = {
            { bg_x,      bg_y + bg_h, 0.0f, 0.0f },
            { bg_x,      bg_y,        0.0f, 1.0f },
            { bg_x + bg_w, bg_y,        1.0f, 1.0f },
            { bg_x,      bg_y + bg_h, 0.0f, 0.0f },
            { bg_x + bg_w, bg_y,        1.0f, 1.0f },
            { bg_x + bg_w, bg_y + bg_h, 1.0f, 0.0f }
        };

        glBindVertexArray(this->textBackgroundVAO);
        glBindBuffer(GL_ARRAY_BUFFER, this->textBackgroundVBO);
        glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(vertices), vertices);
        glDrawArrays(GL_TRIANGLES, 0, 6);
        glBindVertexArray(0);
    }

    // Render text
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    shader.use();
    glUniform3f(glGetUniformLocation(shader.ID, "textColor"), color.x, color.y, color.z);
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

void Renderer::RenderRectangle(float x, float y, float width, float height, glm::vec3 color, glm::mat4 projection)
{
    this->textBackgroundShader.use();
    this->textBackgroundShader.setMat4("projection", projection);
    this->textBackgroundShader.setVec3("color", color);

    float vertices[6][4] = {
        { x,      y + height, 0.0f, 0.0f },
        { x,      y,        0.0f, 1.0f },
        { x + width, y,        1.0f, 1.0f },

        { x,      y + height, 0.0f, 0.0f },
        { x + width, y,        1.0f, 1.0f },
        { x + width, y + height, 1.0f, 0.0f }
    };

    glBindVertexArray(this->textBackgroundVAO);
    glBindBuffer(GL_ARRAY_BUFFER, this->textBackgroundVBO);
    glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(vertices), vertices);
    glDrawArrays(GL_TRIANGLES, 0, 6);
    glBindVertexArray(0);
}

glm::vec2 Renderer::GetTextSize(std::string text, float scale)
{
    float total_width = 0;
    float max_height = 0;

    for (std::string::const_iterator c = text.begin(); c != text.end(); c++)
    {
        Character ch = Characters[*c];
        total_width += (ch.Advance >> 6) * scale; // bitshift by 6 to get value in pixels (2^6 = 64)
        if (ch.Size.y * scale > max_height)
        {
            max_height = ch.Size.y * scale;
        }
    }
    return glm::vec2(total_width, max_height);
}

glm::vec4 Renderer::GetTextBoundingBox(std::string text, float x, float y, float scale)
{
    float x_cursor = x;
    float y_min = y;
    float y_max = y;
    float x_max = x;

    for (std::string::const_iterator c = text.begin(); c != text.end(); c++)
    {
        Character ch = Characters[*c];

        float xpos = x_cursor + ch.Bearing.x * scale;
        float ypos = y - (ch.Size.y - ch.Bearing.y) * scale;
        float w = ch.Size.x * scale;
        float h = ch.Size.y * scale;

        if (ypos < y_min) y_min = ypos;
        if (ypos + h > y_max) y_max = ypos + h;

        x_cursor += (ch.Advance >> 6) * scale; // bitshift by 6 to get value in pixels (2^6 = 64)
    }
    x_max = x_cursor;

    return glm::vec4(x, y_min, x_max, y_max);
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
