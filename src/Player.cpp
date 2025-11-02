#include "Player.h"
#include <GL/glew.h>
#include <cmath>
#include <iostream>
#include <algorithm>
#include <glm/gtc/matrix_transform.hpp>

Player::Player(glm::vec2 pos, float radius, float jumpForce, float gravity)
    : Position(pos), Radius(radius), JumpForce(jumpForce), Gravity(gravity), Velocity(0.0f, 0.0f),
      currentFrame(0), animationTimer(0.0f), animationFrameIndex(0), rotation(0.0f), timeSinceLastJump(0.0f)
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

    // Rotation logic
    timeSinceLastJump += deltaTime;

    const float maxUpwardRotation = 15.0f; // degrees (positive is counter-clockwise)
    const float maxDownwardRotation = -60.0f; // degrees (negative is clockwise)
    const float rotationInterpolationSpeed = 10.0f;

    float targetRotation = 0.0f;

    if (Velocity.y > 0) { // Moving upwards
        // Rotate up to -15 degrees based on upward velocity
        float upwardFactor = std::min(Velocity.y / JumpForce, 1.0f);
        targetRotation = upwardFactor * maxUpwardRotation;
    } else { // Falling
        if (timeSinceLastJump <= 1.0f) {
            // Return to 0 rotation over the first second of falling
            targetRotation = 0.0f;
        } else {
            // After 1s, start nose-diving
            float diveTime = timeSinceLastJump - 1.0f;
            // The dive rotation happens over 2 seconds
            float diveFactor = std::min(diveTime / 2.0f, 1.0f);
            targetRotation = diveFactor * maxDownwardRotation;
        }
    }

    // Smoothly interpolate to the target rotation
    rotation += (targetRotation - rotation) * rotationInterpolationSpeed * deltaTime;
}

void Player::Render(Shader& shader, bool isGameOver)
{
    shader.use();

    // Build transformation matrices separately for clarity and correctness
    glm::mat4 translationMatrix = glm::translate(glm::mat4(1.0f), glm::vec3(Position, 0.0f));
    glm::mat4 rotationMatrix = glm::rotate(glm::mat4(1.0f), glm::radians(rotation), glm::vec3(0.0f, 0.0f, 1.0f));

    glm::mat4 scaleMatrix = glm::mat4(1.0f);
    if (isGameOver) {
        scaleMatrix = glm::scale(glm::mat4(1.0f), glm::vec3(1.5f, 1.5f, 1.0f));
    }

    // Combine matrices in T * R * S order
    glm::mat4 model = translationMatrix * rotationMatrix * scaleMatrix;

    shader.setMat4("model", model);

    glBindVertexArray(this->VAO);
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
    glBindVertexArray(0);
}

void Player::Jump()
{
    Velocity.y = JumpForce;
    timeSinceLastJump = 0.0f;
}

void Player::Reset(glm::vec2 pos)
{
    Position = pos;
    Velocity = glm::vec2(0.0f, 0.0f);
    rotation = 0.0f;
    timeSinceLastJump = 0.0f;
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
