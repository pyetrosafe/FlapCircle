#ifndef GAME_H
#define GAME_H

#include <vector>
#include <string>
#include <memory> // Added for std::unique_ptr

#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>

#include "Player.h"
#include "Shader.h"
#include "PipeManager.h"
#include "Renderer.h"

// Enum para os estados do jogo
enum GameState {
    GAME_MENU,
    GAME_ACTIVE,
    GAME_PAUSED,
    GAME_OVER
};

class Game {
public:
    Game(unsigned int width, unsigned int height);
    ~Game();

    void Init();
    void ProcessInput(GLFWwindow* window);
    void Update(float deltaTime);
    void Render();
    void RenderGameMenu(const std::unique_ptr<Shader>& textShader, glm::mat4 projection);
    void RenderGameActive(const std::unique_ptr<Shader>& textShader, glm::mat4 projection);
    void RenderGameOver(const std::unique_ptr<Shader>& textShader, glm::mat4 projection);
    void Run();

    // Callbacks
    static void KeyCallback(GLFWwindow* window, int key, int scancode, int action, int mods);
    static void FramebufferSizeCallback(GLFWwindow* window, int width, int height);

private:
    unsigned int Width, Height;
    GLFWwindow* window;
    GameState State;

    Player player;
    PipeManager pipeManager;
    Renderer renderer;
    int score;
    int highScore;

    std::unique_ptr<Shader> playerShader;
    std::unique_ptr<Shader> obstacleShader;
    std::unique_ptr<Shader> textShader;

    float gravity;

    std::vector<glm::vec4> playerColors;
    glm::vec4 gameOverColor;

    void initOpenGL();
    void initGameObjects();
    void resetGame();
    void saveHighScore();
    int loadHighScore();
    bool checkCollision(const glm::vec2& playerPos, float playerRadius, const Pipe& pipe);
    void onFramebufferSizeChange(int width, int height);
};

#endif