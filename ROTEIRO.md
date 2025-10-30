### Roteiro de Desenvolvimento: Flap Circle

- [ ] **Passo 0: Configuração do Ambiente e Estrutura do Projeto**
    - [ ] Criar a estrutura de pastas (ex: `src`, `shaders`, `libs`).
    - [ ] Configurar as bibliotecas essenciais para o projeto:
        - **GLFW:** Para criar a janela, o contexto OpenGL e gerenciar inputs (teclado, mouse).
        - **GLEW:** Para carregar as funções modernas do OpenGL.
        - **GLM:** Para as operações matemáticas (vetores, matrizes).
    - [ ] Criar um `main.cpp` inicial que abre uma janela preta para confirmar que o ambiente está funcionando.

- [ ] **Passo 1: Renderização dos Objetos Básicos**
    - [ ] Criar e renderizar o jogador: um círculo no centro da tela.
    - [ ] Criar e renderizar os obstáculos: retângulos que servirão como canos.
    - [ ] Escrever os shaders básicos (Vertex e Fragment) para desenhar cores sólidas nos objetos.

- [ ] **Passo 2: Implementação da Mecânica do Jogador**
    - [ ] Implementar a "gravidade": uma força constante que puxa o círculo para baixo.
    - [ ] Implementar o "pulo" (flap): ao pressionar a barra de espaço, aplicar uma força para cima no círculo.
    - [ ] Limitar o movimento do círculo para que ele não saia pela parte de cima ou de baixo da tela (ainda sem colisão, apenas como limite inicial).

- [ ] **Passo 3: Gerenciamento e Movimento dos Obstáculos**
    - [ ] Criar uma classe ou struct para gerenciar um par de canos (superior e inferior) com uma abertura aleatória entre eles.
    - [ ] Fazer os canos se moverem da direita para a esquerda em uma velocidade constante.
    - [ ] Implementar um sistema que gera novos canos à direita da tela e remove os que já saíram pela esquerda.

- [ ] **Passo 4: Lógica do Jogo e Colisão**
    - [ ] Implementar a detecção de colisão entre o círculo e os canos.
    *   Implementar a detecção de colisão com o chão e o teto.
    - [ ] Implementar o sistema de pontuação: incrementar um ponto cada vez que o jogador passar por um par de canos.
    - [ ] Exibir a pontuação na tela durante o jogo.

- [ ] **Passo 5: Telas e Estados do Jogo**
    - [ ] Criar um sistema para gerenciar os estados do jogo (Ex: `MENU_INICIAL`, `JOGANDO`, `PAUSADO`, `GAME_OVER`).
    - [ ] **Tela Inicial:** Mostrar o nome do jogo e uma instrução como "Pressione Espaço para Começar".
    - [ ] **Tela de Game Over:** Mostrar "Game Over", a pontuação final e um botão/instrução para reiniciar.
    - [ ] Implementar a funcionalidade de **Pause** (ex: ao pressionar a tecla 'P').
    - [ ] Implementar a lógica para reiniciar o jogo, resetando a posição do jogador, os canos e a pontuação.

- [ ] **Passo 6: Ranking e Finalização**
    - [ ] Criar um sistema para salvar as melhores pontuações em um arquivo local.
    - [ ] Criar uma tela ou uma área na tela de Game Over para exibir o ranking.
    - [ ] Polimento final: ajustar a física, as cores e a velocidade para deixar o jogo mais divertido.
