#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <cmath>
#include <random>

#include <GL/glew.h>
#include <GLFW/glfw3.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

// Enum para os estados do jogo
enum GameState {
    GAME_MENU,
    GAME_ACTIVE,
    GAME_PAUSED,
    GAME_OVER
};

// Estrutura para um par de canos
struct Pipe {
    float x_position;
    float gap_y_position;
    bool passed;
};

// Variáveis globais
GameState State = GAME_MENU;
glm::vec2 playerPosition;
glm::vec2 playerVelocity;
std::vector<Pipe> pipes;
int score;
int highScore = 0;
const float jumpForce = 0.4f;

// Protótipos
void processInput(GLFWwindow *window);
void key_callback(GLFWwindow* window, int key, int scancode, int action, int mods);
void resetGame();
void saveHighScore(int score);
int loadHighScore();
std::string readShaderFile(const std::string& filePath);
unsigned int createShaderProgram(const std::string& vertexPath, const std::string& fragmentPath);
Pipe createPipe(float x_position);
bool checkCollision(const glm::vec2& playerPos, float playerRadius, const Pipe& pipe, float pipeWidth, float pipeGap);


int main() {
    if (!glfwInit()) {
        std::cerr << "Erro ao inicializar GLFW!" << std::endl;
        return -1;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(800, 600, "Flap Circle", NULL, NULL);
    if (!window) {
        std::cerr << "Erro ao criar a janela GLFW!" << std::endl;
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);
    glfwSetKeyCallback(window, key_callback);

    if (glewInit() != GLEW_OK) {
        std::cerr << "Erro ao inicializar GLEW!" << std::endl;
        return -1;
    }

    highScore = loadHighScore();
    std::cout << "High Score: " << highScore << std::endl;

    // Shaders
    unsigned int playerShaderProgram = createShaderProgram("../shaders/player.vert", "../shaders/player.frag");
    unsigned int obstacleShaderProgram = createShaderProgram("../shaders/obstacle.vert", "../shaders/obstacle.frag");

    // Geometria do Jogador (Círculo)
    std::vector<float> circleVertices;
    float radius = 0.1f;
    int numSegments = 50;
    for (int i = 0; i <= numSegments; i++) {
        float angle = i * 2.0f * 3.1415926f / numSegments;
        circleVertices.push_back(radius * cos(angle));
        circleVertices.push_back(radius * sin(angle));
    }

    unsigned int playerVBO, playerVAO;
    glGenVertexArrays(1, &playerVAO);
    glGenBuffers(1, &playerVBO);
    glBindVertexArray(playerVAO);
    glBindBuffer(GL_ARRAY_BUFFER, playerVBO);
    glBufferData(GL_ARRAY_BUFFER, circleVertices.size() * sizeof(float), circleVertices.data(), GL_STATIC_DRAW);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    // Geometria do Obstáculo (Retângulo)
    float pipeWidth = 0.2f;
    float rectangleVertices[] = {
         pipeWidth / 2,  0.5f, // Top Right
         pipeWidth / 2, -0.5f, // Bottom Right
        -pipeWidth / 2, -0.5f, // Bottom Left
        -pipeWidth / 2,  0.5f  // Top Left 
    };
    unsigned int rectangleIndices[] = { 0, 1, 3, 1, 2, 3 };

    unsigned int obstacleVBO, obstacleVAO, obstacleEBO;
    glGenVertexArrays(1, &obstacleVAO);
    glGenBuffers(1, &obstacleVBO);
    glGenBuffers(1, &obstacleEBO);
    glBindVertexArray(obstacleVAO);
    glBindBuffer(GL_ARRAY_BUFFER, obstacleVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(rectangleVertices), rectangleVertices, GL_STATIC_DRAW);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, obstacleEBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(rectangleIndices), rectangleIndices, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glBindVertexArray(0);

    // Constantes do jogo
    const float gravity = -0.8f;
    const float pipeGap = 0.4f;
    const float pipe_speed = 0.3f;
    const float pipe_interval = 1.5f;

    resetGame();

    // Controle de tempo
    float lastFrame = 0.0f;

    // Cores do jogador
    std::vector<glm::vec4> colors = {
        glm::vec4(1.0f, 1.0f, 1.0f, 1.0f), // Branco
        glm::vec4(1.0f, 0.0f, 0.0f, 1.0f), // Vermelho
        glm::vec4(0.0f, 0.0f, 1.0f, 1.0f), // Azul
        glm::vec4(1.0f, 1.0f, 0.0f, 1.0f)  // Amarelo
    };
    glm::vec4 gameOverColor = glm::vec4(1.0f, 0.84f, 0.0f, 1.0f); // Dourado

    // Loop principal do jogo
    while (!glfwWindowShouldClose(window)) {
        float currentFrame = (float)glfwGetTime();
        float deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;

        processInput(window);

        if (State == GAME_ACTIVE) {
            playerVelocity.y += gravity * deltaTime;
            playerPosition.y += playerVelocity.y * deltaTime;

            // Colisão com o teto e o chão
            if (playerPosition.y + radius > 1.0f || playerPosition.y - radius < -1.0f) {
                State = GAME_OVER;
            }

            // Movimento e geração de canos
            for(auto& pipe : pipes) {
                pipe.x_position -= pipe_speed * deltaTime;

                // Checa se o jogador passou pelo cano
                if (!pipe.passed && pipe.x_position < playerPosition.x) {
                    pipe.passed = true;
                    score++;
                    std::cout << "Score: " << score << std::endl;
                }
            }

            if (!pipes.empty() && pipes.back().x_position < (2.0f - pipe_interval)) {
                pipes.push_back(createPipe(pipes.back().x_position + pipe_interval));
            }

            if (!pipes.empty() && pipes.front().x_position < -1.5f) { // Remove canos que saíram da tela
                pipes.erase(pipes.begin());
            }

            // Checa colisão com os canos
            for(const auto& pipe : pipes) {
                if (checkCollision(playerPosition, radius, pipe, pipeWidth, pipeGap)) {
                    State = GAME_OVER;
                }
            }
        }

        glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        // Desenha o jogador
        glUseProgram(playerShaderProgram);
        int colorLoc = glGetUniformLocation(playerShaderProgram, "ourColor");
        
        glm::mat4 playerModel = glm::mat4(1.0f);
        if (State == GAME_OVER) {
            glUniform4fv(colorLoc, 1, glm::value_ptr(gameOverColor));
            playerModel = glm::scale(playerModel, glm::vec3(1.5f, 1.5f, 1.0f));
        } else {
            glUniform4fv(colorLoc, 1, glm::value_ptr(colors[score % colors.size()]));
        }

        playerModel = glm::translate(playerModel, glm::vec3(playerPosition, 0.0f));
        unsigned int modelLoc = glGetUniformLocation(playerShaderProgram, "model");
        glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(playerModel));
        glBindVertexArray(playerVAO);
        glDrawArrays(GL_TRIANGLE_FAN, 0, numSegments + 1);

        // Desenha os obstáculos
        if (State == GAME_ACTIVE || State == GAME_PAUSED) {
            glUseProgram(obstacleShaderProgram);
            glBindVertexArray(obstacleVAO);
            modelLoc = glGetUniformLocation(obstacleShaderProgram, "model");

            for(const auto& pipe : pipes) {
                // Cano de baixo
                float bottomPipeHeight = (pipe.gap_y_position - pipeGap / 2) + 1.0f;
                glm::mat4 bottomObstacleModel = glm::mat4(1.0f);
                bottomObstacleModel = glm::translate(bottomObstacleModel, glm::vec3(pipe.x_position, -1.0f + bottomPipeHeight / 2.0f, 0.0f));
                bottomObstacleModel = glm::scale(bottomObstacleModel, glm::vec3(1.0f, bottomPipeHeight, 1.0f));
                glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(bottomObstacleModel));
                glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

                // Cano de cima
                float topPipeHeight = 1.0f - (pipe.gap_y_position + pipeGap / 2);
                glm::mat4 topObstacleModel = glm::mat4(1.0f);
                topObstacleModel = glm::translate(topObstacleModel, glm::vec3(pipe.x_position, 1.0f - topPipeHeight / 2.0f, 0.0f));
                topObstacleModel = glm::scale(topObstacleModel, glm::vec3(1.0f, topPipeHeight, 1.0f));
                glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(topObstacleModel));
                glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
            }
        }
        
        glBindVertexArray(0);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    saveHighScore(score);

    glDeleteVertexArrays(1, &playerVAO);
    glDeleteBuffers(1, &playerVBO);
    glDeleteProgram(playerShaderProgram);
    glDeleteVertexArrays(1, &obstacleVAO);
    glDeleteBuffers(1, &obstacleVBO);
    glDeleteBuffers(1, &obstacleEBO);
    glDeleteProgram(obstacleShaderProgram);

    glfwTerminate();
    return 0;
}

// Implementações das funções

void processInput(GLFWwindow *window) {
    // A função de input agora é tratada pelo key_callback
}

void key_callback(GLFWwindow* window, int key, int scancode, int action, int mods) {
    if (action == GLFW_PRESS) {
        if (key == GLFW_KEY_SPACE) {
            if (State == GAME_MENU) {
                State = GAME_ACTIVE;
                playerVelocity.y = jumpForce;
            } else if (State == GAME_ACTIVE) {
                playerVelocity.y = jumpForce;
            } else if (State == GAME_OVER) {
                saveHighScore(score);
                resetGame();
                State = GAME_MENU;
            }
        } else if (key == GLFW_KEY_P) {
            if (State == GAME_ACTIVE) {
                State = GAME_PAUSED;
            } else if (State == GAME_PAUSED) {
                State = GAME_ACTIVE;
            }
        }
    }
}

void resetGame() {
    playerPosition = glm::vec2(-0.5f, 0.0f);
    playerVelocity = glm::vec2(0.0f, 0.0f);
    score = 0;
    pipes.clear();
    pipes.push_back(createPipe(0.8f));
}

void saveHighScore(int score) {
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

int loadHighScore() {
    int hs = 0;
    std::ifstream file("highscore.txt");
    if (file.is_open()) {
        file >> hs;
        file.close();
    }
    return hs;
}

std::string readShaderFile(const std::string& filePath) {
    std::ifstream shaderFile(filePath);
    if (!shaderFile.is_open()) {
        std::cerr << "Erro ao abrir o arquivo: " << filePath << std::endl;
        return "";
    }
    std::stringstream shaderStream;
    shaderStream << shaderFile.rdbuf();
    shaderFile.close();
    return shaderStream.str();
}

unsigned int createShaderProgram(const std::string& vertexPath, const std::string& fragmentPath) {
    std::string vertexCode = readShaderFile(vertexPath);
    std::string fragmentCode = readShaderFile(fragmentPath);

    const char* vShaderCode = vertexCode.c_str();
    const char* fShaderCode = fragmentCode.c_str();

    unsigned int vertex, fragment;
    int success;
    char infoLog[512];

    vertex = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertex, 1, &vShaderCode, NULL);
    glCompileShader(vertex);
    glGetShaderiv(vertex, GL_COMPILE_STATUS, &success);
    if (!success) {
        glGetShaderInfoLog(vertex, 512, NULL, infoLog);
        std::cerr << "ERRO::SHADER::VERTEX::COMPILACAO_FALHOU\n" << infoLog << std::endl;
    }

    fragment = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragment, 1, &fShaderCode, NULL);
    glCompileShader(fragment);
    glGetShaderiv(fragment, GL_COMPILE_STATUS, &success);
    if (!success) {
        glGetShaderInfoLog(fragment, 512, NULL, infoLog);
        std::cerr << "ERRO::SHADER::FRAGMENT::COMPILACAO_FALHOU\n" << infoLog << std::endl;
    }

    unsigned int ID = glCreateProgram();
    glAttachShader(ID, vertex);
    glAttachShader(ID, fragment);
    glLinkProgram(ID);
    glGetProgramiv(ID, GL_LINK_STATUS, &success);
    if (!success) {
        glGetProgramInfoLog(ID, 512, NULL, infoLog);
        std::cerr << "ERRO::PROGRAMA::LINKAGEM_FALHOU\n" << infoLog << std::endl;
    }

    glDeleteShader(vertex);
    glDeleteShader(fragment);

    return ID;
}

Pipe createPipe(float x_position) {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<> distr(-0.5, 0.5);

    Pipe pipe;
    pipe.x_position = x_position;
    pipe.gap_y_position = distr(gen);
    pipe.passed = false;
    return pipe;
}

bool checkCollision(const glm::vec2& playerPos, float playerRadius, const Pipe& pipe, float pipeWidth, float pipeGap) {
    // Posições do jogador
    float circle_x = playerPos.x;
    float circle_y = playerPos.y;

    // Posições do cano
    float pipe_x = pipe.x_position;
    float gap_y = pipe.gap_y_position;

    // AABB do cano de baixo
    float bottom_pipe_x1 = pipe_x - pipeWidth / 2;
    float bottom_pipe_y1 = -1.0f; // O cano vai até o chão
    float bottom_pipe_x2 = pipe_x + pipeWidth / 2;
    float bottom_pipe_y2 = gap_y - pipeGap / 2;

    // AABB do cano de cima
    float top_pipe_x1 = pipe_x - pipeWidth / 2;
    float top_pipe_y1 = gap_y + pipeGap / 2;
    float top_pipe_x2 = pipe_x + pipeWidth / 2;
    float top_pipe_y2 = 1.0f; // O cano vai até o teto

    // Ponto mais próximo no AABB ao centro do círculo
    auto clamp = [](float val, float min, float max) {
        return std::max(min, std::min(max, val));
    };

    // Colisão com o cano de baixo
    float closest_x_bottom = clamp(circle_x, bottom_pipe_x1, bottom_pipe_x2);
    float closest_y_bottom = clamp(circle_y, bottom_pipe_y1, bottom_pipe_y2);
    float distance_x_bottom = circle_x - closest_x_bottom;
    float distance_y_bottom = circle_y - closest_y_bottom;
    if ((distance_x_bottom * distance_x_bottom + distance_y_bottom * distance_y_bottom) < (playerRadius * playerRadius)) {
        return true;
    }

    // Colisão com o cano de cima
    float closest_x_top = clamp(circle_x, top_pipe_x1, top_pipe_x2);
    float closest_y_top = clamp(circle_y, top_pipe_y1, top_pipe_y2);
    float distance_x_top = circle_x - closest_x_top;
    float distance_y_top = circle_y - closest_y_top;
    if ((distance_x_top * distance_x_top + distance_y_top * distance_y_top) < (playerRadius * playerRadius)) {
        return true;
    }

    return false;
}
