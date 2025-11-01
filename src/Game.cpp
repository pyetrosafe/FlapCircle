#include "Game.h"
#include <iostream>
#include <random>
#include <fstream>
#include "PipeManager.h"
#include "Renderer.h"
#include <glm/gtc/matrix_transform.hpp>

// Constructor
Game::Game(unsigned int width, unsigned int height)
    : Width(width),
      Height(height),
      State(GAME_MENU),
      player(glm::vec2(-0.5f, 0.0f), 0.1f, 0.4f, -0.8f),
      score(0),
      highScore(0),
      pipeManager(0.2f, 0.4f, 0.3f, 1.5f),
      renderer(),
      gravity(-0.8f) // Default gravity
{
    // Player colors
    playerColors.push_back(glm::vec4(1.0f, 1.0f, 1.0f, 1.0f)); // White
    playerColors.push_back(glm::vec4(1.0f, 0.0f, 0.0f, 1.0f)); // Red
    playerColors.push_back(glm::vec4(0.0f, 0.0f, 1.0f, 1.0f)); // Blue
    playerColors.push_back(glm::vec4(1.0f, 1.0f, 0.0f, 1.0f)); // Yellow
    gameOverColor = glm::vec4(1.0f, 0.84f, 0.0f, 1.0f); // Gold
}

// Destructor
Game::~Game()
{
    glfwTerminate();
}

void Game::Run()
{
    Init();
    float lastFrame = 0.0f;

    while (!glfwWindowShouldClose(this->window))
    {
        // std::cout << "Game loop iteration." << std::flush << std::endl;
        float currentFrame = (float)glfwGetTime();
        float deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;

        ProcessInput(this->window);
        Update(deltaTime);
        Render();

        glfwSwapBuffers(this->window);
        glfwPollEvents();
    }
    saveHighScore();
}

void Game::Init()
{
    std::cout << "Game initialization started." << std::flush << std::endl;
    initOpenGL();
    initGameObjects();
    renderer.Init(pipeManager.GetPipeWidth(), pipeManager.GetPipeGap());
    highScore = loadHighScore();
    resetGame();
    std::cout << "Game initialization complete." << std::flush << std::endl;
}

void Game::initOpenGL()
{
    if (!glfwInit()) {
        std::cerr << "Erro ao inicializar GLFW!" << std::flush << std::endl;
        exit(-1);
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    this->window = glfwCreateWindow(this->Width, this->Height, "Flap Circle", NULL, NULL);
    if (!this->window) {
        std::cerr << "Erro ao criar a janela GLFW!" << std::flush << std::endl;
        glfwTerminate();
        exit(-1);
    }

    // Center the window
    const GLFWvidmode* mode = glfwGetVideoMode(glfwGetPrimaryMonitor());
    glfwSetWindowPos(this->window, (mode->width - this->Width) / 2, (mode->height - this->Height) / 2);
    glfwMakeContextCurrent(this->window);
    glfwSetWindowUserPointer(this->window, this);
    glfwSetKeyCallback(this->window, Game::KeyCallback);
    glfwSetFramebufferSizeCallback(this->window, Game::FramebufferSizeCallback);

    // Set OpenGL viewport
    glViewport(0, 0, this->Width, this->Height);

    glewExperimental = GL_TRUE;
    if (glewInit() != GLEW_OK) {
        std::cerr << "Erro ao inicializar GLEW!" << std::flush << std::endl;
        glfwTerminate();
        exit(-1);
    }
}

void Game::FramebufferSizeCallback(GLFWwindow* window, int width, int height)
{
    Game* game = static_cast<Game*>(glfwGetWindowUserPointer(window));
    if (game) {
        game->onFramebufferSizeChange(width, height);
    }
}

void Game::onFramebufferSizeChange(int width, int height)
{
    // Calculate the new viewport to maintain 16:9 aspect ratio
    float targetAspectRatio = 16.0f / 9.0f;
    int newWidth = width;
    int newHeight = (int)(newWidth / targetAspectRatio);

    if (newHeight > height) {
        newHeight = height;
        newWidth = (int)(newHeight * targetAspectRatio);
    }

    int x = (width - newWidth) / 2;
    int y = (height - newHeight) / 2;

    glViewport(x, y, newWidth, newHeight);
    this->Width = width; // Update internal width/height to reflect actual window size
    this->Height = height;
}

void Game::initGameObjects()
{
    // Player is initialized in constructor
    try {
        playerShader = std::make_unique<Shader>("shaders/player.vert", "shaders/player.frag");
    } catch (const std::exception& e) {
        std::cerr << "Error initializing player shader: " << e.what() << std::flush << std::endl;
        exit(-1);
    }

    try {
        obstacleShader = std::make_unique<Shader>("shaders/obstacle.vert", "shaders/obstacle.frag");
    } catch (const std::exception& e) {
        std::cerr << "Error initializing obstacle shader: " << e.what() << std::flush << std::endl;
        exit(-1);
    }

    try {
        textShader = std::make_unique<Shader>("shaders/text.vert", "shaders/text.frag");
    } catch (const std::exception& e) {
        std::cerr << "Error initializing text shader: " << e.what() << std::flush << std::endl;
        exit(-1);
    }

    player.SetupRenderData();
}

void Game::ProcessInput(GLFWwindow* window)
{
    // Input is handled by KeyCallback
}

void Game::Update(float deltaTime)
{
    if (this->State == GAME_ACTIVE) {
        player.Update(deltaTime);

        if (player.CheckCollisionWithBounds()) {
            this->State = GAME_OVER;
        }

        pipeManager.Update(deltaTime, player.Position.x, score);

        for(const auto& pipe : pipeManager.GetPipes()) {
            if (checkCollision(player.Position, player.Radius, pipe)) {
                this->State = GAME_OVER;
            }
        }
    }
}

void Game::Render()
{
    glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    glm::mat4 projection = glm::ortho(0.0f, static_cast<float>(this->Width), 0.0f, static_cast<float>(this->Height));
    textShader->use();
    textShader->setMat4("projection", projection);

    switch (this->State)
    {
    case GAME_MENU:
        RenderGameMenu(textShader, projection);
        break;

    case GAME_ACTIVE:
        RenderGameActive(textShader, projection);
        break;

    case GAME_PAUSED:
        RenderGameActive(textShader, projection);
        break;

    case GAME_OVER:
        RenderGameOver(textShader, projection);
        break;

    default:
        renderer.RenderPlayer(player, *playerShader, playerColors[this->score % playerColors.size()], gameOverColor, this->score, playerColors.size(), this->State == GAME_OVER);
        break;
    }
}

void Game::RenderGameMenu(const std::unique_ptr<Shader>& textShader, glm::mat4 projection)
{
    // Title: Flap Circle
    renderer.RenderTextBox(*textShader, "Flap Circle", (this->Width / 2) - 250.0f, this->Height - 150.0f, 2.0f, glm::vec3(1.0f, 1.0f, 0.0f), projection, glm::vec3(0.1f, 0.3f, 1.0f), 15.0f);

    // Menu: Iniciar button
    renderer.RenderTextBox(*textShader, "Iniciar", (this->Width / 2) - 75.0f, this->Height / 2, 1.0f, glm::vec3(1.0f, 1.0f, 1.0f), projection, glm::vec3(0.1f, 0.75f, 0.3f), 25.0f);

    // Info Panel
    {
        std::string textSpace = "Space: Jump";
        std::string textP = "P: Pause";
        std::string textR = "R: Reset (Game Over)";

        TextBounds box1 = renderer.GetTextBoundingBox(textSpace, 0.0f, 100.0f, 0.5f);
        TextBounds box2 = renderer.GetTextBoundingBox(textP, 0.0f, 70.0f, 0.5f);
        TextBounds box3 = renderer.GetTextBoundingBox(textR, 0.0f, 40.0f, 0.5f);

        float top = box1.top;
        float bottom = box3.bottom;

        float width = std::max(box1.width, std::max(box2.width, box3.width));
        float left = this->Width / 2 - width / 2;
        float padding = 10.0f;

        renderer.RenderRectangle(left - padding, bottom - padding, width + 2 * padding, (top - bottom) + 2 * padding, glm::vec3(0.5f, 0.2f, 0.2f), projection, 15.0f);

        renderer.RenderText(*textShader, textSpace, left, 100.0f, 0.5f, glm::vec3(1.0f, 1.0f, 1.0f));
        renderer.RenderText(*textShader, textP, left, 70.0f, 0.5f, glm::vec3(1.0f, 1.0f, 1.0f));
        renderer.RenderText(*textShader, textR, left, 40.0f, 0.5f, glm::vec3(1.0f, 1.0f, 1.0f));
    }

}

void Game::RenderGameActive(const std::unique_ptr<Shader>& textShader, glm::mat4 projection)
{
    // Render Player
    renderer.RenderPlayer(player, *playerShader, playerColors[this->score % playerColors.size()], gameOverColor, this->score, playerColors.size(), this->State == GAME_OVER);

    // Render Obstacles
    renderer.RenderObstacles(*obstacleShader, pipeManager.GetPipes(), pipeManager.GetPipeWidth(), pipeManager.GetPipeGap());

    // Render score
    renderer.RenderTextBox(*textShader, "Score: " + std::to_string(this->score), 10.0f, this->Height - 40.0f, 1.0f, glm::vec3(1.0f, 1.0f, 0.0f), projection, glm::vec3(0.2f, 0.2f, 0.2f));
}

void Game::RenderGameOver(const std::unique_ptr<Shader>& textShader, glm::mat4 projection)
{
    std::string textGameOver = "Game Over";
    float textGameOver_x = this->Width / 2 - renderer.GetTextSize(textGameOver, 1.5f).x  / 2;

    renderer.RenderTextBox(*textShader, textGameOver, textGameOver_x, this->Height / 2 + 100.0f, 1.5f, glm::vec3(1.0f, 0.0f, 0.0f), projection, glm::vec3(1.0f, 1.0f, 1.0f));

    // Score Panel
    {
        std::string textScore = "Score: " + std::to_string(this->score);
        std::string textHighScore = "High Score: " + std::to_string(this->highScore);

        float v_center = this->Height / 2;

        TextBounds box1 = renderer.GetTextBoundingBox(textScore, 0, v_center, 1.0f);
        TextBounds box2 = renderer.GetTextBoundingBox(textHighScore, 0, v_center - 100.0f, 1.0f);

        float bottom = box2.bottom;
        float top = box1.top;

        float width = std::max(box1.width, box2.width);
        float left = this->Width / 2 - width / 2;
        float padding = 10.0f;

        renderer.RenderRectangle(left - padding, bottom - padding, width + 2 * padding, (top - bottom) + 2 * padding, glm::vec3(0.5f, 0.7f, 0.2f), projection, 15.0f);

        renderer.RenderTextBox(*textShader, "Score: " + std::to_string(this->score), left, v_center, 1.0f, glm::vec3(1.0f, 1.0f, 1.0f), projection);
        renderer.RenderTextBox(*textShader, "High Score: " + std::to_string(this->highScore), left, v_center - 100.0f, 1.0f, glm::vec3(1.0f, 1.0f, 1.0f), projection);
    }
}

void Game::KeyCallback(GLFWwindow* window, int key, int scancode, int action, int mods)
{
    Game* game = static_cast<Game*>(glfwGetWindowUserPointer(window));
    if (action == GLFW_PRESS) {
        if (key == GLFW_KEY_SPACE) {
            if (game->State == GAME_MENU) {
                game->State = GAME_ACTIVE;
                game->player.Jump();
            } else if (game->State == GAME_ACTIVE) {
                game->player.Jump();
            } else if (game->State == GAME_OVER) {
                game->saveHighScore();
                game->resetGame();
                game->State = GAME_MENU;
            }
        } else if (key == GLFW_KEY_P) {
            if (game->State == GAME_ACTIVE) {
                game->State = GAME_PAUSED;
            } else if (game->State == GAME_PAUSED) {
                game->State = GAME_ACTIVE;
            }
        }
    }
}

void Game::resetGame()
{
    player.Reset(glm::vec2(-0.5f, 0.0f));
    score = 0;
    pipeManager.Reset();
}

void Game::saveHighScore()
{
    if (score > highScore) {
        highScore = score;
        std::ofstream file("highscore.txt");
        if (file.is_open()) {
            file << highScore;
            file.close();
            std::cout << "New High Score: " << highScore << std::endl;
        }
    }
}

int Game::loadHighScore()
{
    int hs = 0;
    std::ifstream file("highscore.txt");
    if (file.is_open()) {
        file >> hs;
        file.close();
    }
    return hs;
}

bool Game::checkCollision(const glm::vec2& playerPos, float playerRadius, const Pipe& pipe)
{
    float circle_x = playerPos.x;
    float circle_y = playerPos.y;

    float pipe_x = pipe.x_position;
    float gap_y = pipe.gap_y_position;

    float pipeWidth = pipeManager.GetPipeWidth();

    float bottom_pipe_x1 = pipe_x - pipeWidth / 2;
    float bottom_pipe_y1 = -1.0f;
    float bottom_pipe_x2 = pipe_x + pipeWidth / 2;
    float bottom_pipe_y2 = gap_y - pipeManager.GetPipeGap() / 2;

    float top_pipe_x1 = pipe_x - pipeWidth / 2;
    float top_pipe_y1 = gap_y + pipeManager.GetPipeGap() / 2;
    float top_pipe_x2 = pipe_x + pipeWidth / 2;
    float top_pipe_y2 = 1.0f;

    auto clamp = [](float val, float min, float max) {
        return std::max(min, std::min(max, val));
    };

    float closest_x_bottom = clamp(circle_x, bottom_pipe_x1, bottom_pipe_x2);
    float closest_y_bottom = clamp(circle_y, bottom_pipe_y1, bottom_pipe_y2);
    float distance_x_bottom = circle_x - closest_x_bottom;
    float distance_y_bottom = circle_y - closest_y_bottom;
    if ((distance_x_bottom * distance_x_bottom + distance_y_bottom * distance_y_bottom) < (playerRadius * playerRadius)) {
        return true;
    }

    float closest_x_top = clamp(circle_x, top_pipe_x1, top_pipe_x2);
    float closest_y_top = clamp(circle_y, top_pipe_y1, top_pipe_y2);
    float distance_x_top = circle_x - closest_x_top;
    float distance_y_top = circle_y - closest_y_top;
    if ((distance_x_top * distance_x_top + distance_y_top * distance_y_top) < (playerRadius * playerRadius)) {
        return true;
    }

    return false;
}