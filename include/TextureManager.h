#ifndef TEXTURE_MANAGER_H
#define TEXTURE_MANAGER_H

#include <string>
#include <map>

class TextureManager {
public:
    TextureManager();
    ~TextureManager();
    
    // Load a texture from file
    bool loadTexture(const std::string& name, const std::string& filepath);
    
    // Get texture ID
    unsigned int getTexture(const std::string& name);
    
    // Get texture dimensions
    void getTextureDimensions(const std::string& name, int& width, int& height);
    
    // Check if texture exists
    bool hasTexture(const std::string& name);
    
private:
    std::map<std::string, unsigned int> m_textures;
    std::map<std::string, std::pair<int, int>> m_dimensions; // width, height
    
    // Helper to create OpenGL texture from image data
    unsigned int createTexture(unsigned char* data, int width, int height);
};

#endif // TEXTURE_MANAGER_H
