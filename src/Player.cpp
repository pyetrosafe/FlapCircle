#include "Player.h"
#include <GL/glew.h>
#include <cmath>
#include <iostream>

Player::Player(glm::vec2 pos, float radius, float jumpForce, float gravity)
    : Position(pos), Radius(radius), JumpForce(jumpForce), Gravity(gravity), Velocity(0.0f, 0.0f)
{
}

void Player::SetupRenderData()
{
    initRenderData();
}

Player::~Player()
{
    glDeleteVertexArrays(1, &this->VAO);
    glDeleteBuffers(1, &this->VBO);
}

void Player::initRenderData()
{
    numSegments = 50;
    std::vector<float> circleVertices;
    for (int i = 0; i <= numSegments; i++) {
        float angle = i * 2.0f * 3.1415926f / numSegments;
        circleVertices.push_back(Radius * cos(angle));
        circleVertices.push_back(Radius * sin(angle));
    }

    glGenVertexArrays(1, &this->VAO);
    glGenBuffers(1, &this->VBO);
    glBindVertexArray(this->VAO);
    glBindBuffer(GL_ARRAY_BUFFER, this->VBO);
    glBufferData(GL_ARRAY_BUFFER, circleVertices.size() * sizeof(float), circleVertices.data(), GL_STATIC_DRAW);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
}

void Player::Update(float deltaTime)
{
    Velocity.y += Gravity * deltaTime;
    Position.y += Velocity.y * deltaTime;
}

void Player::Render(Shader& shader, const glm::vec4& color, const glm::vec4& gameOverColor, int score, int numColors, bool isGameOver)
{
    shader.use();
    glm::mat4 model = glm::mat4(1.0f);
    if (isGameOver) {
        shader.setVec4("ourColor", gameOverColor);
        model = glm::scale(model, glm::vec3(1.5f, 1.5f, 1.0f));
    } else {
        shader.setVec4("ourColor", color);
    }

    model = glm::translate(model, glm::vec3(Position, 0.0f));
    shader.setMat4("model", model);

    glBindVertexArray(this->VAO);
    glDrawArrays(GL_TRIANGLE_FAN, 0, numSegments + 1);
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
