#ifndef PLAYER_H
#define PLAYER_H

#include <glm/glm.hpp>
#include "Shader.h"
#include <vector>

class Player
{
public:
    glm::vec2 Position;
    glm::vec2 Velocity;
    float Radius;
    float JumpForce;
    float Gravity;

    Player(glm::vec2 pos, float radius, float jumpForce, float gravity);
    ~Player();

    void Update(float deltaTime);
    void Render(Shader& shader, const glm::vec4& color, const glm::vec4& gameOverColor, int score, int numColors, bool isGameOver);
    void Jump();
    void Reset(glm::vec2 pos);
    bool CheckCollisionWithBounds();
    void SetupRenderData();

private:
    unsigned int VAO, VBO;
    int numSegments;
    void initRenderData();
};

#endif