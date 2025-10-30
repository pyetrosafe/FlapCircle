#include "PipeManager.h"
#include <iostream>

PipeManager::PipeManager(float pipeWidth, float pipeGap, float pipeSpeed, float pipeInterval)
    : pipeWidth(pipeWidth), pipeGap(pipeGap), pipeSpeed(pipeSpeed), pipeInterval(pipeInterval)
{
    pipes.push_back(createPipe(0.8f));
}

void PipeManager::Update(float deltaTime, float playerXPosition, int& score)
{
    for(auto& pipe : this->pipes) {
        pipe.x_position -= pipeSpeed * deltaTime;

        if (!pipe.passed && pipe.x_position < playerXPosition) {
            pipe.passed = true;
            score++;
            std::cout << "Score: " << score << std::endl;
        }
    }

    if (!this->pipes.empty() && this->pipes.back().x_position < (2.0f - pipeInterval)) {
        this->pipes.push_back(createPipe(this->pipes.back().x_position + pipeInterval));
    }

    if (!this->pipes.empty() && this->pipes.front().x_position < -1.5f) {
        this->pipes.erase(this->pipes.begin());
    }
}

void PipeManager::Reset()
{
    pipes.clear();
    pipes.push_back(createPipe(0.8f));
}

Pipe PipeManager::createPipe(float x_position)
{
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<> distr(-0.5, 0.5);

    Pipe pipe;
    pipe.x_position = x_position;
    pipe.gap_y_position = distr(gen);
    pipe.passed = false;
    return pipe;
}