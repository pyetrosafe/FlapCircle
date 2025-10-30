#ifndef PIPE_MANAGER_H
#define PIPE_MANAGER_H

#include <vector>
#include <random>
#include <glm/glm.hpp>

// Estrutura para um par de canos
struct Pipe {
    float x_position;
    float gap_y_position;
    bool passed;
};

class PipeManager {
public:
    PipeManager(float pipeWidth, float pipeGap, float pipeSpeed, float pipeInterval);

    void Update(float deltaTime, float playerXPosition, int& score);
    void Reset();
    const std::vector<Pipe>& GetPipes() const { return pipes; }
    float GetPipeWidth() const { return pipeWidth; }
    float GetPipeGap() const { return pipeGap; }

private:
    std::vector<Pipe> pipes;
    float pipeWidth;
    float pipeGap;
    float pipeSpeed;
    float pipeInterval;

    Pipe createPipe(float x_position);
};

#endif