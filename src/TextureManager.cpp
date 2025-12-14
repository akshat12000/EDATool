#include "TextureManager.h"
#include <iostream>
#include <GL/glew.h>

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

TextureManager::TextureManager() {
}

TextureManager::~TextureManager() {
    // Delete all textures
    for (auto& pair : m_textures) {
        glDeleteTextures(1, &pair.second);
    }
}

bool TextureManager::loadTexture(const std::string& name, const std::string& filepath) {
    // Load image
    int width, height, channels;
    unsigned char* data = stbi_load(filepath.c_str(), &width, &height, &channels, 4); // Force RGBA
    
    if (!data) {
        std::cerr << "Failed to load texture: " << filepath << std::endl;
        std::cerr << "STB Error: " << stbi_failure_reason() << std::endl;
        return false;
    }
    
    std::cout << "Loaded texture: " << name << " (" << width << "x" << height << ")" << std::endl;
    
    // Create OpenGL texture
    unsigned int textureID = createTexture(data, width, height);
    
    // Store texture info
    m_textures[name] = textureID;
    m_dimensions[name] = std::make_pair(width, height);
    
    // Free image data
    stbi_image_free(data);
    
    return true;
}

unsigned int TextureManager::getTexture(const std::string& name) {
    auto it = m_textures.find(name);
    if (it != m_textures.end()) {
        return it->second;
    }
    return 0;
}

void TextureManager::getTextureDimensions(const std::string& name, int& width, int& height) {
    auto it = m_dimensions.find(name);
    if (it != m_dimensions.end()) {
        width = it->second.first;
        height = it->second.second;
    } else {
        width = 0;
        height = 0;
    }
}

bool TextureManager::hasTexture(const std::string& name) {
    return m_textures.find(name) != m_textures.end();
}

unsigned int TextureManager::createTexture(unsigned char* data, int width, int height) {
    GLuint textureID;
    glGenTextures(1, &textureID);
    glBindTexture(GL_TEXTURE_2D, textureID);
    
    // Set texture parameters
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    
    // Upload texture data
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
    
    return textureID;
}
