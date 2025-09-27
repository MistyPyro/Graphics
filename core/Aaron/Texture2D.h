
#pragma once
#include "../ew/external/glad.h"

class Texture2D {
public:
    // Constructor - loads texture from file
   
    Texture2D(const char* filePath, int filterMode, int wrapMode);

    // Destructor for OpenGL texture
    ~Texture2D();

    // Bind texture to a specific texture unit
    void Bind(unsigned int slot = 0);

    // Getters for texture properties
    unsigned int GetID() const { return m_id; }
    int GetWidth() const { return m_width; }
    int GetHeight() const { return m_height; }

private:
    unsigned int m_id;    // OpenGL texture handle
    int m_width;          // Texture width in pixels
    int m_height;         // Texture height in pixels
    int m_channels;       // Number of color channels
};