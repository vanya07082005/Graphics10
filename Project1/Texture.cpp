#include "Texture.h"
#include <IL/il.h>
#include <IL/ilu.h>
#include <iostream>

using namespace std;

Texture::Texture()
    : texIndex(0)
{
}

Texture::~Texture()
{
    if (texIndex != 0) {
        glDeleteTextures(1, &texIndex);
    }
}

void Texture::load(std::string filename)
{
    // Создаем изображение в DevIL
    ILuint imageId = ilGenImage();
    ilBindImage(imageId);

    // Загружаем изображение из файла
    wchar_t unicodeString[256];
    wsprintf(unicodeString, L"%S", filename.c_str());
    bool result = ilLoadImage(unicodeString);

    if (!result) {
        cerr << "Cannot load texture: " << filename << endl;
        ilDeleteImage(imageId);
        return;
    }

    // Получаем параметры изображения
    int width = ilGetInteger(IL_IMAGE_WIDTH);
    int height = ilGetInteger(IL_IMAGE_HEIGHT);
    int format = ilGetInteger(IL_IMAGE_FORMAT);
    ILenum type = ilGetInteger(IL_IMAGE_TYPE);

    cout << "Loaded texture: " << filename << " (" << width << "x" << height << ")" << endl;

    // Конвертируем изображение в RGBA формат если необходимо
    if (format != IL_RGBA) {
        ilConvertImage(IL_RGBA, IL_UNSIGNED_BYTE);
        format = IL_RGBA;
        type = IL_UNSIGNED_BYTE;
    }

    // Создаем текструный объект OpenGL
    glGenTextures(1, &texIndex);
    glBindTexture(GL_TEXTURE_2D, texIndex);

    // Устанавливаем параметры распаковки
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

    // Загружаем данные в текструный объект
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0,
        GL_RGBA, GL_UNSIGNED_BYTE, ilGetData());

    // Генерируем mipmaps
    glGenerateMipmap(GL_TEXTURE_2D);

    // Устанавливаем параметры текстуры по умолчанию
    apply(TextureFilter::ANISOTROPIC);

    // Освобождаем ресурсы DevIL
    ilDeleteImage(imageId);
}

void Texture::apply(TextureFilter filter)
{
    if (texIndex == 0) return;

    glBindTexture(GL_TEXTURE_2D, texIndex);

    // Устанавливаем режимы фильтрации
    switch (filter) {
    case TextureFilter::POINT:
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
        break;
    case TextureFilter::BILINEAR:
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        break;
    case TextureFilter::TRILINEAR:
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        break;
    case TextureFilter::ANISOTROPIC:
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        // Анизотропная фильтрация
        float maxAnisotropy;
        glGetFloatv(GL_MAX_TEXTURE_MAX_ANISOTROPY_EXT, &maxAnisotropy);
        glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MAX_ANISOTROPY_EXT, maxAnisotropy);
        break;
    }

    // Устанавливаем режим адресации
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
}

void Texture::disableAll()
{
    glDisable(GL_TEXTURE_2D);
}