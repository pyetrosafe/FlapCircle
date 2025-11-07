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
    glDeleteVertexArrays(1, &this->pipeBodyVAO);
    glDeleteBuffers(1, &this->pipeBodyVBO);
    glDeleteBuffers(1, &this->pipeBodyEBO);
    glDeleteVertexArrays(1, &this->pipeHeadVAO);
    glDeleteBuffers(1, &this->pipeHeadVBO);
    glDeleteBuffers(1, &this->pipeHeadEBO);
    glDeleteVertexArrays(1, &this->backgroundVAO);
    glDeleteBuffers(1, &this->backgroundVBO);
    glDeleteVertexArrays(1, &this->textVAO);
    glDeleteBuffers(1, &this->textVBO);
    glDeleteVertexArrays(1, &this->rectangleVAO);
    glDeleteBuffers(1, &this->rectangleVBO);
    glDeleteVertexArrays(1, &this->circleVAO);
    glDeleteBuffers(1, &this->circleVBO);
    glDeleteVertexArrays(1, &this->quadOutlineVAO);
    glDeleteBuffers(1, &this->quadOutlineVBO);
    // Delete character textures
    for (auto const& [fontName, characterMap] : this->Fonts)
    {
        for (auto const& [key, val] : characterMap)
        {
            glDeleteTextures(1, &val.TextureID);
        }
    }
}

void Renderer::Init(float pipeWidth, float pipeGap, Player& player)
{
    // Load shaders
    try {
        playerShader = std::make_unique<Shader>("shaders/player.vert", "shaders/player.frag");
        obstacleShader = std::make_unique<Shader>("shaders/obstacle.vert", "shaders/obstacle.frag");
        textShader = std::make_unique<Shader>("shaders/text.vert", "shaders/text.frag");
        rectangleShader = std::make_unique<Shader>("shaders/text_background.vert", "shaders/text_background.frag");
        debugShader = std::make_unique<Shader>("shaders/debug.vert", "shaders/debug.frag");
        backgroundShader = std::make_unique<Shader>("shaders/background.vert", "shaders/background.frag");

        LoadTexture("sprites/yellowbird-midflap-hd.png", true, "player_mid");
        LoadTexture("sprites/yellowbird-downflap-hd.png", true, "player_down");
        LoadTexture("sprites/yellowbird-upflap-hd.png", true, "player_up");
        LoadTexture("sprites/pipe-green-head.png", true, "pipe_head");
        LoadTexture("sprites/pipe-green-body.png", true, "pipe_body");
        this->GetTexture("pipe_body").SetFilters(GL_NEAREST, GL_NEAREST);
        this->GetTexture("pipe_body").SetWrap(GL_REPEAT, GL_CLAMP_TO_EDGE);
        LoadTexture("sprites/background-day.png", false, "background");

    } catch (const std::exception& e) {
        std::cerr << "Error initializing shaders in Renderer: " << e.what() << std::endl;
        // Handle error appropriately
    }

    // Initialize background offset
    background_x_offset = 0.0f;

    setupPipeBodyRendering(pipeWidth);
    setupPipeHeadRendering(pipeWidth);
    setupBackgroundRendering();
    setupTextRendering();
    setupRectangleRendering();
    setupCircleRendering();
    setupQuadOutlineRendering();
    setupPlayerRendering(player);
}

void Renderer::UpdateProjection(unsigned int width, unsigned int height)
{
    this->projection_ui = glm::ortho(0.0f, static_cast<float>(width), 0.0f, static_cast<float>(height));
    this->projection_world = glm::ortho(-1.0f, 1.0f, -1.0f, 1.0f, -1.0f, 1.0f);
}

void Renderer::setupPipeBodyRendering(float pipeWidth)
{
    std::cout << "Setting up pipe body rendering..." << std::flush << std::endl;

    // Set body width to be proportionally smaller than the head (48px vs 52px)
    float bodyWidth = pipeWidth * (48.0f / 52.0f);

    float bodyVertices[] = {
        // positions      // texture coords
         bodyWidth / 2,  1.0f,  1.0f, 1.0f, // Top Right
         bodyWidth / 2,  0.0f,  1.0f, 0.0f, // Bottom Right
        -bodyWidth / 2,  0.0f,  0.0f, 0.0f, // Bottom Left
        -bodyWidth / 2,  1.0f,  0.0f, 1.0f  // Top Left
    };
    unsigned int bodyIndices[] = { 0, 1, 3, 1, 2, 3 };

    glGenVertexArrays(1, &this->pipeBodyVAO);
    glGenBuffers(1, &this->pipeBodyVBO);
    glGenBuffers(1, &this->pipeBodyEBO);
    glBindVertexArray(this->pipeBodyVAO);
    glBindBuffer(GL_ARRAY_BUFFER, this->pipeBodyVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(bodyVertices), bodyVertices, GL_STATIC_DRAW);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, this->pipeBodyEBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(bodyIndices), bodyIndices, GL_STATIC_DRAW);

    // position attribute
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    // texture coord attribute
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)(2 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glBindVertexArray(0);
    std::cout << "Pipe body rendering setup complete." << std::flush << std::endl;
}

void Renderer::setupPipeHeadRendering(float pipeWidth)
{
    std::cout << "Setting up pipe head rendering..." << std::flush << std::endl;
    // aspect ratio 52/25
    float pipeHeadHeight = pipeWidth / (52.0f / 25.0f);

    float headVertices[] = {
        // positions         // texture coords
         pipeWidth / 2,  pipeHeadHeight/2,  1.0f, 1.0f,
         pipeWidth / 2, -pipeHeadHeight/2,  1.0f, 0.0f,
        -pipeWidth / 2, -pipeHeadHeight/2,  0.0f, 0.0f,
        -pipeWidth / 2,  pipeHeadHeight/2,  0.0f, 1.0f
    };
    unsigned int headIndices[] = { 0, 1, 3, 1, 2, 3 };

    glGenVertexArrays(1, &this->pipeHeadVAO);
    glGenBuffers(1, &this->pipeHeadVBO);
    glGenBuffers(1, &this->pipeHeadEBO);
    glBindVertexArray(this->pipeHeadVAO);
    glBindBuffer(GL_ARRAY_BUFFER, this->pipeHeadVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(headVertices), headVertices, GL_STATIC_DRAW);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, this->pipeHeadEBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(headIndices), headIndices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)(2 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glBindVertexArray(0);
    std::cout << "Pipe head rendering setup complete." << std::flush << std::endl;
}

void Renderer::setupTextRendering()
{
    // Load fonts
    if (!LoadFont("arial", "fonts/arial.ttf")) {
        std::cerr << "Failed to load critical font: arial. Exiting." << std::endl;
        exit(-1);
    }

    if (!LoadFont("jaro", "fonts/static/Jaro-Regular.ttf")) {
        std::cerr << "Failed to load critical font: jaro. Exiting." << std::endl;
        exit(-1);
    }

    if (!LoadFont("roboto", "fonts/static/Roboto-Regular.ttf")) {
        std::cerr << "Failed to load critical font: jaro. Exiting." << std::endl;
        exit(-1);
    }

    SetDefaultFont("roboto");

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
}

bool Renderer::LoadFont(const std::string& fontName, const std::string& fontPath)
{
    std::cout << "Loading font: " << fontName << " from " << fontPath << std::endl;
    std::map<char, Character> characters;
    FT_Library ft;
    if (FT_Init_FreeType(&ft))
    {
        std::cout << "ERROR::FREETYPE: Could not init FreeType Library" << std::endl;
        return false;
    }
    std::cout << "FreeType library initialized." << std::endl;

    FT_Face face;
    // Or can use the font: "fonts/Roboto-Regular.ttf"
    if (FT_New_Face(ft, fontPath.c_str(), 0, &face))
    {
        std::cout << "ERROR::FREETYPE: Failed to load font" << std::endl;
        return false;
    }
    std::cout << "Font face loaded." << std::endl;

    if (FT_Set_Pixel_Sizes(face, 0, 48))
    {
        std::cout << "ERROR::FREETYPE: Failed to set pixel size" << std::endl;
        return false;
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
            GL_TEXTURE_2D, 0, GL_RED,
            face->glyph->bitmap.width, face->glyph->bitmap.rows, 0,
            GL_RED, GL_UNSIGNED_BYTE, face->glyph->bitmap.buffer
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
        characters.insert(std::pair<char, Character>(c, character));
    }
    std::cout << "Characters loaded." << std::endl;
    glBindTexture(GL_TEXTURE_2D, 0);
    // destroy FreeType once we're finished
    FT_Done_Face(face);
    FT_Done_FreeType(ft);
    std::cout << "FreeType resources released." << std::endl;

    this->Fonts.insert(std::make_pair(fontName, characters));
    std::cout << "Font " << fontName << " loaded successfully." << std::endl;
    return true;
}

void Renderer::SetDefaultFont(const std::string& fontName)
{
    this->m_defaultFontName = fontName;
    this->m_activeFontName = fontName;
}

void Renderer::SetFont(const std::string& fontName)
{
    this->m_activeFontName = fontName;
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

void Renderer::setupPlayerRendering(Player& player)
{
    std::vector<std::reference_wrapper<Texture2D>> playerTextures;
    playerTextures.push_back(std::ref(GetTexture("player_mid")));
    playerTextures.push_back(std::ref(GetTexture("player_down")));
    playerTextures.push_back(std::ref(GetTexture("player_up")));
    player.setTextures(playerTextures);
}

void Renderer::RenderPlayer(Player& player)
{
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    this->playerShader->use();
    this->playerShader->setMat4("projection", this->projection_world);
    this->playerShader->setInt("image", 0);

    glActiveTexture(GL_TEXTURE0);
    player.getCurrentTexture().Bind();

    player.Render(*this->playerShader);

    glDisable(GL_BLEND);
}

void Renderer::RenderText(std::string text, float x, float y, float scale, glm::vec3 color)
{
    // Get the character map for the currently active font
    auto& characterMap = this->Fonts.at(this->m_activeFontName);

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
        Character ch = characterMap.at(*c);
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

    // Reset active font to default
    this->m_activeFontName = this->m_defaultFontName;
}

void Renderer::RenderTextShadow(std::string text, float x, float y, float scale, glm::vec3 color, glm::vec3 shadowColor, float distance, float angleDegrees)
{
    // Calculate shadow offset
    float angleRadians = glm::radians(angleDegrees);
    float offsetX = distance * cos(angleRadians);
    float offsetY = distance * sin(angleRadians);

    std::string tempActiveFontName = this->m_activeFontName;

    // Render shadow text
    RenderText(text, x + offsetX, y + offsetY, scale, shadowColor);

    // Set again the same font to shadow
    SetFont(tempActiveFontName);

    // Render main text
    RenderText(text, x, y, scale, color);
}

void Renderer::RenderTextBox(std::string text, float x, float y, float scale, glm::vec3 color, std::optional<glm::vec4> backgroundColor, float cornerRadius)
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

void Renderer::RenderRectangle(float x, float y, float width, float height, glm::vec4 color, float cornerRadius)
{
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    this->rectangleShader->use();
    this->rectangleShader->setMat4("projection", this->projection_ui);
    this->rectangleShader->setVec4("color", color);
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

    glDisable(GL_BLEND);
}

glm::vec2 Renderer::GetTextSize(std::string text, float scale)
{
    auto& characterMap = this->Fonts.at(this->m_activeFontName);
    float width = 0;
    float max_height = 0;

    for (std::string::const_iterator c = text.begin(); c != text.end(); c++)
    {
        Character ch = characterMap.at(*c);
        width += (ch.Advance >> 6) * scale; // bitshift by 6 to get value in pixels (2^6 = 64)
        if (ch.Size.y * scale > max_height)
        {
            max_height = ch.Size.y * scale;
        }
    }

    // Reset active font to default
    // this->m_activeFontName = this->m_defaultFontName;
    return glm::vec2(width, max_height);
}

TextBounds Renderer::GetTextBoundingBox(std::string text, float x, float y, float scale)
{
    auto& characterMap = this->Fonts.at(this->m_activeFontName);
    float y_min = y;
    float y_max = y;
    float x_max = x;
    float width = 0;
    float height = 0;

    for (std::string::const_iterator c = text.begin(); c != text.end(); c++)
    {
        Character ch = characterMap.at(*c);

        float ypos = y - (ch.Size.y - ch.Bearing.y) * scale;
        float h = ch.Size.y * scale;

        if (ypos < y_min) y_min = ypos;
        if (ypos + h > y_max) y_max = ypos + h;

        width += (ch.Advance >> 6) * scale; // bitshift by 6 to get value in pixels (2^6 = 64)
    }

    x_max = width + x;
    height = y_max - y_min;

    // Reset active font to default
    // this->m_activeFontName = this->m_defaultFontName;
    return {x, y_min, x_max, y_max, width, height};
}

void Renderer::RenderObstacles(const std::vector<Pipe>& pipes, float pipeWidth, float pipeGap)
{
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    this->obstacleShader->use();
    this->obstacleShader->setMat4("projection", this->projection_world);
    this->obstacleShader->setInt("image", 0);

    glActiveTexture(GL_TEXTURE0);

    // aspect ratio 52/25
    const float pipeHeadHeight = pipeWidth / (52.0f / 25.0f);

    for(const auto& pipe : pipes) {
        // --- Bottom Pipe ---
        float bottomPipeTotalHeight = (pipe.gap_y_position - pipeGap / 2) + 1.0f;

        // 1. Render Bottom Pipe Body
        if (bottomPipeTotalHeight > pipeHeadHeight) {
            this->GetTexture("pipe_body").Bind();
            glBindVertexArray(this->pipeBodyVAO);

            float bottomPipeBodyHeight = bottomPipeTotalHeight - pipeHeadHeight;
            glm::mat4 bottomBodyModel = glm::mat4(1.0f);
            bottomBodyModel = glm::translate(bottomBodyModel, glm::vec3(pipe.x_position, -1.0f, 0.0f));
            bottomBodyModel = glm::scale(bottomBodyModel, glm::vec3(1.0f, bottomPipeBodyHeight, 1.0f));
            this->obstacleShader->setMat4("model", bottomBodyModel);
            this->obstacleShader->setBool("flipTexture", false);

            glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
        }

        // 2. Render Bottom Pipe Head
        this->GetTexture("pipe_head").Bind();
        glBindVertexArray(this->pipeHeadVAO);

        glm::mat4 bottomHeadModel = glm::mat4(1.0f);
        float bottomHeadY = -1.0f + bottomPipeTotalHeight - pipeHeadHeight / 2.0f;
        bottomHeadModel = glm::translate(bottomHeadModel, glm::vec3(pipe.x_position, bottomHeadY, 0.0f));
        this->obstacleShader->setMat4("model", bottomHeadModel);
        this->obstacleShader->setBool("flipTexture", false);
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);


        // --- Top Pipe ---
        float topPipeTotalHeight = 1.0f - (pipe.gap_y_position + pipeGap / 2);

        // 1. Render Top Pipe Body
        if (topPipeTotalHeight > pipeHeadHeight) {
            this->GetTexture("pipe_body").Bind();
            glBindVertexArray(this->pipeBodyVAO);

            float topPipeBodyHeight = topPipeTotalHeight - pipeHeadHeight;
            glm::mat4 topBodyModel = glm::mat4(1.0f);
            topBodyModel = glm::translate(topBodyModel, glm::vec3(pipe.x_position, 1.0f - topPipeBodyHeight, 0.0f));
            topBodyModel = glm::scale(topBodyModel, glm::vec3(1.0f, topPipeBodyHeight, 1.0f));
            this->obstacleShader->setMat4("model", topBodyModel);
            this->obstacleShader->setBool("flipTexture", false); // Body texture is not flipped

            glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
        }

        // 2. Render Top Pipe Head
        this->GetTexture("pipe_head").Bind();
        glBindVertexArray(this->pipeHeadVAO);

        glm::mat4 topHeadModel = glm::mat4(1.0f);
        float topHeadY = 1.0f - topPipeTotalHeight + pipeHeadHeight / 2.0f;
        topHeadModel = glm::translate(topHeadModel, glm::vec3(pipe.x_position, topHeadY, 0.0f));
        this->obstacleShader->setMat4("model", topHeadModel);
        this->obstacleShader->setBool("flipTexture", true); // Flip the head
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
    }

    glBindVertexArray(0);
    glDisable(GL_BLEND);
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

void Renderer::setupBackgroundRendering()
{
    float worldAspectRatio = 16.0f / 9.0f;
    float worldWidth = 2.0f * worldAspectRatio;
    float worldHeight = 2.0f;

    // Calculate how many times the texture should repeat horizontally
    // to maintain its aspect ratio given the new world dimensions.
    float textureAspectRatio = 288.0f / 512.0f;
    float numHorizontalRepeats = worldWidth / (worldHeight * textureAspectRatio);

    float vertices[] = {
        // positions                       // texture coords
        -worldWidth / 2,  1.0f, 0.0f,                  1.0f, // top-left
         worldWidth / 2,  1.0f, numHorizontalRepeats,  1.0f, // top-right
         worldWidth / 2, -1.0f, numHorizontalRepeats,  0.0f, // bottom-right
        -worldWidth / 2, -1.0f, 0.0f,                  0.0f  // bottom-left
    };

    unsigned int indices[] = {
        0, 2, 3, // first triangle
        0, 1, 2  // second triangle
    };

    unsigned int EBO;
    glGenVertexArrays(1, &this->backgroundVAO);
    glGenBuffers(1, &this->backgroundVBO);
    glGenBuffers(1, &EBO);

    glBindVertexArray(this->backgroundVAO);

    glBindBuffer(GL_ARRAY_BUFFER, this->backgroundVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

    // Position attribute
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    // Texture coord attribute
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)(2 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glBindVertexArray(0);
}

void Renderer::RenderBackground(float deltaTime)
{
    // Update offset
    background_x_offset += background_scroll_speed * deltaTime;
    // Wrap the offset to prevent it from growing indefinitely
    if (background_x_offset > 100.0f) { // Arbitrary large number
        background_x_offset = fmod(background_x_offset, 1.0f);
    }

    // The texture wrap mode GL_REPEAT handles the tiling.
    // We just need to draw one large quad.
    glm::mat4 backgroundProjection = glm::ortho(-1.0f * (16.0f / 9.0f), 1.0f * (16.0f / 9.0f), -1.0f, 1.0f, -1.0f, 1.0f);
    this->backgroundShader->use();
    this->backgroundShader->setMat4("projection", backgroundProjection);
    this->backgroundShader->setInt("image", 0);
    this->backgroundShader->setFloat("x_offset", background_x_offset);

    glActiveTexture(GL_TEXTURE0);
    this->GetTexture("background").Bind();

    glBindVertexArray(this->backgroundVAO);
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
    glBindVertexArray(0);
}

Texture2D& Renderer::GetTexture(std::string name)
{
    return this->Textures.at(name);
}
