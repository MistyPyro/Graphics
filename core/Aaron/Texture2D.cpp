#include <stdio.h>
#include <math.h>
#include "../ew/external/glad.h"
#include "../ew/ewMath/ewMath.h"
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <iostream>
#include "../Aaron/Shader.h"
#include "Texture2D.h"
#include "../ew/external/stb_image.h"

Texture2D::Texture2D(const char* filePath, int filterMode, int wrapMode)
    : m_id(0), m_width(0), m_height(0), m_channels(0) {

    // Generate OpenGL texture
    glGenTextures(1, &m_id);
    glBindTexture(GL_TEXTURE_2D, m_id);

    // Set texture wrapping parameters
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, wrapMode);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, wrapMode);

    // Set texture filtering parameters
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, filterMode);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, filterMode);

    // Load image data
    stbi_set_flip_vertically_on_load(true);
    unsigned char* data = stbi_load(filePath, &m_width, &m_height, &m_channels, 0);

    if (data) {
        GLenum format;
        if (m_channels == 1) format = GL_RED;
        else if (m_channels == 3) format = GL_RGB;
        else if (m_channels == 4) format = GL_RGBA;
        glTexImage2D(GL_TEXTURE_2D, 0, format, m_width, m_height, 0, format, GL_UNSIGNED_BYTE, data);
        // Upload texture data to GPU
        //glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, m_width, m_height, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);

        // Generate mipmaps for better quality at distance
        glGenerateMipmap(GL_TEXTURE_2D);

        std::cout << "Texture loaded successfully: " << filePath
            << " (" << m_width << "x" << m_height
            << ", " << m_channels << " channels)" << std::endl;
    }
    else {
        std::cout << "Failed to load texture: " << filePath << std::endl;
    }

    // Free image data
    stbi_image_free(data);

    // Unbind texture
    glBindTexture(GL_TEXTURE_2D, 0);



}


Texture2D::~Texture2D() {
    if (m_id != 0) {
        glDeleteTextures(1, &m_id);
    }
}

void Texture2D::Bind(unsigned int slot) {
    glActiveTexture(GL_TEXTURE0 + slot);
    glBindTexture(GL_TEXTURE_2D, m_id);
}
