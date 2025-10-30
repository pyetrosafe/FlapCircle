#ifndef RENDERER_H
#define RENDERER_H

#include <glm/glm.hpp>
#include <memory>
#include "Shader.h"
#include "Player.h"
#include "PipeManager.h"

class Renderer {
public:
    Renderer();
    ~Renderer();

    void Init(float pipeWidth, float pipeGap);
    void RenderPlayer(Player& player, Shader& playerShader, const glm::vec4& color, const glm::vec4& gameOverColor, int score, int numColors, bool isGameOver);
    void RenderObstacles(Shader& obstacleShader, const std::vector<Pipe>& pipes, float pipeWidth, float pipeGap);

private:
    unsigned int obstacleVBO, obstacleVAO, obstacleEBO;
    void setupObstacleRendering(float pipeWidth, float pipeGap);
};

#endif