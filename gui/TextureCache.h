#pragma once

#include <GL/gl.h>
#include <map>
#include <string>

class TextureCache {
public:
    TextureCache();

    GLuint getVarietyTexture(int varietyId);
    void setVarietyImagePath(int varietyId, const std::string& path);
    void cacheTexture(int varietyId, GLuint tex);
    GLuint loadTexture(const char* path);

    static bool pickImageFile(char* outBuf, size_t outSize);

private:
    std::map<int, GLuint> textures;
    std::map<int, std::string> imagePaths;
};
