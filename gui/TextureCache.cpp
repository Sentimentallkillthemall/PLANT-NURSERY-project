#define STB_IMAGE_IMPLEMENTATION
#include "TextureCache.h"
#include "stb_image.h"
#include <GL/gl.h>
#include <cstdio>
#include <windows.h>

TextureCache::TextureCache()
    : imagePaths({
          {1, "assets/monstera.jpg"},
          {2, "assets/ficus.jpg"},
          {3, "assets/sansevieria.jpg"},
          {4, "assets/zz-plant-gray-pot.jpg"},
          {5, "assets/orchid.jpg"},
          {6, "assets/pothos.jpg"}
      }) {}

bool TextureCache::pickImageFile(char* outBuf, size_t outSize) {
    OPENFILENAMEW ofn{};
    wchar_t fileName[MAX_PATH] = L"";
    wchar_t initialDir[MAX_PATH] = L"";
    wchar_t exePath[MAX_PATH] = L"";
    if (GetModuleFileNameW(nullptr, exePath, MAX_PATH) > 0) {
        std::wstring exe(exePath);
        size_t slash = exe.find_last_of(L"\\/");
        if (slash != std::wstring::npos) {
            std::wstring dir = exe.substr(0, slash);
            std::wstring candidate = dir + L"\\..\\Растения";
            if (GetFileAttributesW(candidate.c_str()) != INVALID_FILE_ATTRIBUTES) {
                wcscpy_s(initialDir, candidate.c_str());
            } else {
                candidate = dir + L"\\Растения";
                if (GetFileAttributesW(candidate.c_str()) != INVALID_FILE_ATTRIBUTES) {
                    wcscpy_s(initialDir, candidate.c_str());
                }
            }
        }
    }
    ofn.lStructSize = sizeof(ofn);
    ofn.hwndOwner = nullptr;
    ofn.lpstrFile = fileName;
    ofn.nMaxFile = MAX_PATH;
    ofn.lpstrInitialDir = initialDir[0] != L'\0' ? initialDir : nullptr;
    ofn.Flags = OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST | OFN_NOCHANGEDIR;
    ofn.lpstrFilter = L"Images (*.jpg;*.jpeg;*.png;*.bmp)\0*.jpg;*.jpeg;*.png;*.bmp\0All files (*.*)\0*.*\0";
    ofn.lpstrTitle = L"Выберите фото растения";
    if (!GetOpenFileNameW(&ofn)) return false;
    int len = WideCharToMultiByte(CP_UTF8, 0, fileName, -1, outBuf, (int)outSize - 1, nullptr, nullptr);
    if (len <= 0) return false;
    outBuf[outSize - 1] = '\0';
    return true;
}

GLuint TextureCache::loadTexture(const char* path) {
    int w;
    int h;
    int channels;
    unsigned char* data = nullptr;
#ifdef _WIN32
    int wlen = MultiByteToWideChar(CP_UTF8, 0, path, -1, nullptr, 0);
    if (wlen > 0) {
        std::wstring widePath((size_t)wlen, L'\0');
        MultiByteToWideChar(CP_UTF8, 0, path, -1, widePath.data(), wlen);
        FILE* f = _wfopen(widePath.c_str(), L"rb");
        if (f) {
            data = stbi_load_from_file(f, &w, &h, &channels, 4);
            std::fclose(f);
        }
    }
#endif
    if (!data) data = stbi_load(path, &w, &h, &channels, 4);
    if (!data) {
        std::fprintf(stderr, "LoadTexture failed: %s (%s)\n", path, stbi_failure_reason() ? stbi_failure_reason() : "?");
        return 0;
    }
    GLuint tex = 0;
    glGenTextures(1, &tex);
    glBindTexture(GL_TEXTURE_2D, tex);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
    stbi_image_free(data);
    return tex;
}

GLuint TextureCache::getVarietyTexture(int varietyId) {
    auto it = textures.find(varietyId);
    if (it != textures.end() && it->second != 0) return it->second;
    auto pit = imagePaths.find(varietyId);
    if (pit == imagePaths.end()) return 0;
    GLuint tex = loadTexture(pit->second.c_str());
    if (tex != 0) textures[varietyId] = tex;
    return tex;
}


void TextureCache::setVarietyImagePath(int varietyId, const std::string& path) {
    imagePaths[varietyId] = path;
}

void TextureCache::cacheTexture(int varietyId, GLuint tex) {
    if (tex != 0) textures[varietyId] = tex;
}

