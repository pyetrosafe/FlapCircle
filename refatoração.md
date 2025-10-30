# Refatoração do Projeto OpenGL

## Plano de Análise e Melhorias

### Fase 1: `main.cpp` Análise
*   **Problema:** `main.cpp` é um "God object" ou "God function" que orquestra quase tudo.
*   **Solução:** Introduzir uma classe `Game` (ou `GameEngine`) para encapsular a lógica, estado e objetos relacionados ao jogo.
    *   **`Game` Class Responsibilities:**
        *   Inicializar GLFW, GLEW, janela.
        *   Gerenciar o estado do jogo (`GAME_MENU`, `GAME_ACTIVE`, etc.).
        *   Manter instâncias de `Player`, `PipeManager`, `Renderer`, `InputHandler`, `ScoreManager`.
        *   Lidar com o loop principal do jogo (update, render).
        *   Gerenciar variáveis globais (`State`, `pipes`, `score`, `highScore`) como variáveis membro.
        *   Lidar com eventos de entrada (possivelmente delegando para um `InputHandler`).
        *   Coordenar a detecção de colisão.
*   **Refatorar Variáveis Globais:** Mover `State`, `pipes`, `score`, `highScore` para a classe `Game` como membros privados.
*   **Refatorar Funções:**
    *   `processInput`, `key_callback`: Deveriam fazer parte de uma classe `InputHandler` ou integradas ao tratamento de entrada da classe `Game`.
    *   `resetGame`: Deveria ser um método da classe `Game`.
    *   `saveHighScore`, `loadHighScore`: Poderiam fazer parte de uma classe `ScoreManager` ou integradas à classe `Game`.
    *   `createPipe`: Poderia fazer parte de uma classe `PipeManager` ou `PipeFactory`.
    *   `checkCollision`: Poderia ser uma função utilitária estática ou parte de uma classe `CollisionManager`.

### Fase 2: `Player` Class Análise
*   **Problema:** Parece razoavelmente bem encapsulada, mas poderia potencialmente interagir com um `Renderer` ou `PhysicsEngine` se esses fossem introduzidos.
*   **Solução:** Garantir que ela lide apenas com a lógica e os dados específicos do jogador. Seu método `Render` atualmente aceita parâmetros `Shader` e de cor, o que é aceitável por enquanto, mas poderia ser simplificado se uma classe `Renderer` dedicada existisse.

### Fase 3: `Shader` Class Análise
*   **Problema:** Parece bem encapsulada para o gerenciamento de shaders.
*   **Solução:** Garantir que ela adere à sua única responsabilidade: compilar, linkar e usar programas de shader.

### Fase 4: Introduzir Novas Classes/Módulos (Padrões de Projeto e Clean Code)
*   **`Game` Class:** Conforme descrito acima, para gerenciar o jogo como um todo.
*   **`PipeManager` Class:** Para lidar com a geração, movimento e remoção de canos. Isso encapsularia o vetor `pipes` e a lógica `createPipe`.
    - [x] Implementado `PipeManager` para gerenciar a lógica dos canos.
*   **`Renderer` Class:** Para abstrair as chamadas de renderização OpenGL. Isso poderia cuidar da configuração de VAOs, VBOs e desenho de objetos, reduzindo o boilerplate OpenGL em `main.cpp` (ou na classe `Game`).
    - [x] Implementado `Renderer` para abstrair as chamadas de renderização OpenGL.
*   **`InputHandler` Class:** Para gerenciar a entrada do teclado e do mouse, desacoplando a entrada da lógica do jogo.

---

## Progresso da Refatoração

### Fase 1: `main.cpp` Análise
- [x] Introduzir uma classe `Game` para encapsular a lógica, estado e objetos relacionados ao jogo.
    - [x] Criado `Game.h`
    - [x] Criado `Game.cpp`
    - [x] `main.cpp` refatorado para usar a classe `Game`.
    - [x] `CMakeLists.txt` atualizado para incluir `Game.cpp`.
- [x] Refatorar Variáveis Globais: Mover `State`, `pipes`, `score`, `highScore` para a classe `Game` como membros privados. (Feito na criação da classe Game)
- [x] Refatorar Funções: Mover funções de `main.cpp` para a classe `Game`. (Feito na criação da classe Game)

### Correções e Melhorias Recentes
- Corrigido o problema de crash na inicialização do jogo: A inicialização dos dados de renderização do `Player` foi movida para após a criação do contexto OpenGL, garantindo que as chamadas OpenGL sejam feitas em um ambiente válido.

### Fase 2: Implementação de `PipeManager`
- [x] Criado `PipeManager` para gerenciar a lógica dos canos.
- [x] Movida a estrutura `Pipe` e a lógica de gerenciamento de canos para `PipeManager`.
- [x] `Game.h` e `Game.cpp` atualizados para utilizar a instância de `PipeManager`.
- [x] `CMakeLists.txt` atualizado para incluir `PipeManager.cpp`.

### Fase 3: Análise da Classe Player
- [x] Revisado: A classe `Player` lida com a lógica e os dados específicos do jogador. A interação com o `Renderer` é aceitável por enquanto.

### Fase 4: Análise da Classe Shader
- [x] Revisado: A classe `Shader` adere à sua única responsabilidade de compilar, linkar e usar programas de shader.

### Fase 5: Introduzir Novas Classes/Módulos

- Game: Gerenciamento geral.
    - [x] Criado `Game` para encapsular os processos de start, loop, etc do jogo.
- PipeManager: Geração, movimento e remoção de canos.
    - [x] Criado `PipeManager` para abstrair a lógica dos canos.
- Renderer: Abstração de chamadas OpenGL.
    - [x] Criado `Renderer` para abstrair as chamadas de renderização OpenGL.
- InputHandler: Gerenciamento de entrada.