# Projeto OpenGL

Este é um projeto de exemplo que demonstra o uso de OpenGL com as bibliotecas GLEW, GLFW e GLM.

## Bibliotecas

As seguintes bibliotecas são usadas neste projeto:

*   **GLEW (The OpenGL Extension Wrangler Library)** - Versão 2.1.0: Uma biblioteca de extensão de plataforma cruzada C/C++ que ajuda na consulta e carregamento de extensões OpenGL.
*   **GLFW (Graphics Library Framework)** - Versão 3.4: Uma biblioteca de código aberto para criar janelas com contextos OpenGL, e para gerenciar entradas e eventos.
*   **GLM (OpenGL Mathematics)** - Versão 1.0.2: Uma biblioteca de matemática apenas de cabeçalho para gráficos de software que exigem o uso de uma linguagem de sombreamento de alto nível como GLSL.

## Ferramentas

As seguintes ferramentas são usadas para desenvolver e construir este projeto:

*   **Visual Studio Code:** Um editor de código-fonte leve, mas poderoso, que é executado em seu desktop e está disponível para Windows, macOS e Linux.
*   **CMake:** Uma família de ferramentas de código aberto e de plataforma cruzada projetada para construir, testar e empacotar software.
*   **MSYS2:** Uma coleção de ferramentas e bibliotecas que fornecem um ambiente semelhante ao Unix no Windows.
*   **OpenGL:** Uma API de gráficos de plataforma cruzada que especifica uma interface de software padrão para hardware de processamento de gráficos 3D.

## Compilando o Projeto

Para compilar o projeto, siga estas etapas:

1.  **Clone o repositório:**
    ```bash
    git clone <url-do-repositorio>
    ```
2.  **Navegue até o diretório do projeto:**
    ```bash
    cd <nome-do-diretorio>
    ```
3.  **Crie um diretório de compilação:**
    ```bash
    mkdir build
    ```
4.  **Execute o CMake para gerar os arquivos de compilação:**
    ```bash
    cd build
    cmake ..
    ```
5.  **Compile o projeto:**
    ```bash
    cmake --build .
    ```

## Executando o Projeto

Após a compilação, o executável estará localizado no diretório `build`. Para executar o projeto, execute o seguinte comando no diretório `build`:

```bash
./OpenGLProject.exe
```
