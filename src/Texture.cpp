#include <iostream>
#include "Texture.h"

// A implementação de stbi_load já está em Renderer.cpp
// #define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

Texture2D::Texture2D(const char* file, bool alpha)
    : Width(0), Height(0), Wrap_S(GL_REPEAT), Wrap_T(GL_REPEAT), Filter_Min(GL_LINEAR), Filter_Max(GL_LINEAR)
{
    int width, height, nrChannels;
    stbi_set_flip_vertically_on_load(true); // Descomente se suas texturas estiverem de cabeça para baixo
    unsigned char* data = stbi_load(file, &width, &height, &nrChannels, 0);

    if (data)
    {
        if (nrChannels == 4) {
            this->Internal_Format = GL_RGBA;
            this->Image_Format = GL_RGBA;
        } else if (nrChannels == 3) {
            this->Internal_Format = GL_RGB;
            this->Image_Format = GL_RGB;
        } else if (nrChannels == 1) {
            this->Internal_Format = GL_RED;
            this->Image_Format = GL_RED;
        }

        this->Generate(width, height, data);
    }
    else
    {
        std::cout << "Failed to load texture: " << file << std::endl;
    }

    stbi_image_free(data);
}

void Texture2D::Generate(int width, int height, unsigned char* data)
{
    this->Width = width;
    this->Height = height;

    // Criar textura
    glGenTextures(1, &this->ID);
    glBindTexture(GL_TEXTURE_2D, this->ID);

    // Definir os dados da textura
    glTexImage2D(GL_TEXTURE_2D, 0, this->Internal_Format, width, height, 0, this->Image_Format, GL_UNSIGNED_BYTE, data);

    // Gerar mipmaps
    glGenerateMipmap(GL_TEXTURE_2D);

    // Configurar wrapping e filtering
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, this->Wrap_S);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, this->Wrap_T);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, this->Filter_Min);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, this->Filter_Max);

    // Desvincular textura
    glBindTexture(GL_TEXTURE_2D, 0);
}

void Texture2D::Bind() const
{
    glBindTexture(GL_TEXTURE_2D, this->ID);
}

void Texture2D::SetFilters(unsigned int minFilter, unsigned int maxFilter)
{
    this->Filter_Min = minFilter;
    this->Filter_Max = maxFilter;
    glBindTexture(GL_TEXTURE_2D, this->ID);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, this->Filter_Min);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, this->Filter_Max);
    glBindTexture(GL_TEXTURE_2D, 0);
}

void Texture2D::SetWrap(unsigned int s, unsigned int t)
{
    this->Wrap_S = s;
    this->Wrap_T = t;
    glBindTexture(GL_TEXTURE_2D, this->ID);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, this->Wrap_S);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, this->Wrap_T);
    glBindTexture(GL_TEXTURE_2D, 0);
}
