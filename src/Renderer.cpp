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
}

void Renderer::Init(float pipeWidth, float pipeGap)
{
    setupObstacleRendering(pipeWidth, pipeGap);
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

void Renderer::RenderPlayer(Player& player, Shader& playerShader, const glm::vec4& color, const glm::vec4& gameOverColor, int score, int numColors, bool isGameOver)
{
    player.Render(playerShader, color, gameOverColor, score, numColors, isGameOver);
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