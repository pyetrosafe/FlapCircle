#ifndef TEXTURE_H
#define TEXTURE_H

#include <GL/glew.h>
#include <string>

class Texture2D
{
public:
    // Texture ID
    unsigned int ID;
    // Texture dimensions
    int Width, Height;
    // Formatos
    unsigned int Internal_Format; // Formato interno da textura
    unsigned int Image_Format;    // Formato da imagem carregada
    // Configurações
    unsigned int Wrap_S;     // Wrapping no eixo S (x)
    unsigned int Wrap_T;     // Wrapping no eixo T (y)
    unsigned int Filter_Min; // Filtro de minificação
    unsigned int Filter_Max; // Filtro de magnificação

    // Construtor
    Texture2D(const char* file, bool alpha);

    // Gera a textura a partir dos dados da imagem
    void Generate(int width, int height, unsigned char* data);

    // Ativa a textura para uso
    void Bind() const;

    // Define os filtros de magnificação e minificação da textura
    void SetFilters(unsigned int minFilter, unsigned int maxFilter);

    // Define os modos de wrap da textura
    void SetWrap(unsigned int s, unsigned int t);
};

#endif
