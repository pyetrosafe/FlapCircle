#ifndef PLAYER_H
#define PLAYER_H

#include <glm/glm.hpp>
#include "Shader.h"
#include <vector>
#include "Texture.h"
#include <functional>

class Player
{
public:
    glm::vec2 Position;
    glm::vec2 Velocity;
    float Radius;
    float JumpForce;
    float Gravity;
    float rotation; // Rotation in degrees
    float timeSinceLastJump;

    Player(glm::vec2 pos, float radius, float jumpForce, float gravity);
    ~Player();

    void Update(float deltaTime);
    void Render(Shader& shader, bool isGameOver);
    void Jump();
    void Reset(glm::vec2 pos);
    bool CheckCollisionWithBounds();
    void SetupRenderData();
    void updateAnimation(float deltaTime);
    void setTextures(std::vector<std::reference_wrapper<Texture2D>> textures);
    Texture2D& getCurrentTexture();

private:
    unsigned int VAO, VBO, EBO;
    int numSegments;
    void initRenderData();

    std::vector<std::reference_wrapper<Texture2D>> textures;
    int currentFrame;
    int animationFrameIndex;
    float animationTimer;
    std::vector<int> animationSequence;
};

#endif