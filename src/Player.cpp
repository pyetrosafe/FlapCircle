#include "Player.h"
#include <GL/glew.h>
#include <cmath>
#include <iostream>

Player::Player(glm::vec2 pos, float radius, float jumpForce, float gravity)
    : Position(pos), Radius(radius), JumpForce(jumpForce), Gravity(gravity), Velocity(0.0f, 0.0f),
      currentFrame(0), animationTimer(0.0f), animationFrameIndex(0)
{
    animationSequence = {0, 1, 0, 2}; // mid, down, mid, up
}

void Player::SetupRenderData()
{
    initRenderData();
}

Player::~Player()
{
    glDeleteVertexArrays(1, &this->VAO);
    glDeleteBuffers(1, &this->VBO);
    glDeleteBuffers(1, &this->EBO);
}

void Player::initRenderData()
{
    // numSegments = 50;
    // std::vector<float> circleVertices;
    // for (int i = 0; i <= numSegments; i++) {
    //     float angle = i * 2.0f * 3.1415926f / numSegments;
    //     circleVertices.push_back(Radius * cos(angle));
    //     circleVertices.push_back(Radius * sin(angle));
    // }

    // Configure a quad
    float vertices[] = {
        // positions    // texture coords
         Radius,  Radius, 1.0f, 1.0f, // top right
         Radius, -Radius, 1.0f, 0.0f, // bottom right
        -Radius, -Radius, 0.0f, 0.0f, // bottom left
        -Radius,  Radius, 0.0f, 1.0f  // top left
    };
    unsigned int indices[] = {
        0, 1, 3, // first triangle
        1, 2, 3  // second triangle
    };

    glGenVertexArrays(1, &this->VAO);
    glGenBuffers(1, &this->VBO);
    glGenBuffers(1, &this->EBO);

    glBindVertexArray(this->VAO);

    glBindBuffer(GL_ARRAY_BUFFER, this->VBO);
    // glBufferData(GL_ARRAY_BUFFER, circleVertices.size() * sizeof(float), circleVertices.data(), GL_STATIC_DRAW);

    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, this->EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

    // Position attribute
    // glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), (void*)0);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    // glBindBuffer(GL_ARRAY_BUFFER, 0);

    // Texture coord attribute
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)(2 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glBindVertexArray(0);
}

void Player::Update(float deltaTime)
{
    Velocity.y += Gravity * deltaTime;
    Position.y += Velocity.y * deltaTime;
    updateAnimation(deltaTime);
}

void Player::Render(Shader& shader, bool isGameOver)
{
    shader.use();
    glm::mat4 model = glm::mat4(1.0f);
    if (isGameOver) {
        model = glm::scale(model, glm::vec3(1.5f, 1.5f, 1.0f));
    }

    model = glm::translate(model, glm::vec3(Position, 0.0f));
    shader.setMat4("model", model);

    glBindVertexArray(this->VAO);
    // glDrawArrays(GL_TRIANGLE_FAN, 0, numSegments + 1);
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
    glBindVertexArray(0);
}

void Player::Jump()
{
    Velocity.y = JumpForce;
}

void Player::Reset(glm::vec2 pos)
{
    Position = pos;
    Velocity = glm::vec2(0.0f, 0.0f);
}

bool Player::CheckCollisionWithBounds()
{
    return (Position.y + Radius > 1.0f || Position.y - Radius < -1.0f);
}

void Player::setTextures(std::vector<std::reference_wrapper<Texture2D>> textures)
{
    this->textures = textures;
}

Texture2D& Player::getCurrentTexture()
{
    return this->textures[currentFrame];
}

void Player::updateAnimation(float deltaTime)
{
    animationTimer += deltaTime;
    if (animationTimer > 0.1f) { // Change frame every 0.1 seconds
        animationTimer = 0.0f;
        animationFrameIndex = (animationFrameIndex + 1) % animationSequence.size();
        currentFrame = animationSequence[animationFrameIndex];
    }
}
