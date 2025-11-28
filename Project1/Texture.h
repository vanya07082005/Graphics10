#pragma once
#include "includer.h"
#include <string>

// ПЕРЕЧИСЛЕНИЕ ДЛЯ ОПРЕДЕЛЕНИЯ РЕЖИМА ФИЛЬТРАЦИИ
enum class TextureFilter {
    POINT,        // ТОЧЕЧНАЯ
    BILINEAR,     // БИЛИНЕЙНАЯ  
    TRILINEAR,    // ТРИЛИНЕЙНАЯ
    ANISOTROPIC   // АНИЗОТРОПНАЯ
};

// КЛАСС ДЛЯ РАБОТЫ С ТЕКСТУРОЙ
class Texture
{
public:
    Texture();
    ~Texture();

    // загрузка текстуры из внешнего файла
    void load(std::string filename);

    // применение текстуры (привязка к текстурному блоку и установка параметров)
    void apply(TextureFilter filter = TextureFilter::ANISOTROPIC);

    // отключение текстурирования для всех текстурных блоков
    static void disableAll();

private:
    // идентификатор (индекс) текстурного объекта
    GLuint texIndex;
};