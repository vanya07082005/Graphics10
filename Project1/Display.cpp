#include "Display.h"
#include "Data.h"
#include <string>
#include <sstream>

// вывод горизонтальной плоскости с текстурой
void drawPlane()
{
    // выбираем активный текстурный блок
    glActiveTexture(GL_TEXTURE0);
    // разрешаем текстурирование в выбранном текстурном блоке
    glEnable(GL_TEXTURE_2D);
    // привязываем текстуру к ранее выбранному текстурному блоку
    planeTexture.apply();
    // указываем режим наложения текстуры (GL_MODULATE)
    glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
    // выводим плоскость
    planeGraphicObject.draw();
    // отключаем текстурирование (чтобы все остальные объекты выводились без текстур)
    Texture::disableAll();
}


void updateWindowTitleWithFPS()
{
    static long long lastTime = 0;
    static int frames = 0;
    static double freq = 0.0;

    LARGE_INTEGER q;
    LARGE_INTEGER f;
    QueryPerformanceCounter(&q);
    QueryPerformanceFrequency(&f);
    double t = double(q.QuadPart) / double(f.QuadPart);

    if (freq == 0.0) {
        lastTime = q.QuadPart;
        freq = double(f.QuadPart);
    }

    frames++;
    // пересчитываем каждую секунду
    if (q.QuadPart - lastTime >= f.QuadPart) {
        double seconds = double(q.QuadPart - lastTime) / double(f.QuadPart);
        int fps = int(frames / seconds + 0.5);
        std::ostringstream ss;
        ss << "Labirint - FPS: " << fps;
        glutSetWindowTitle(ss.str().c_str());
        frames = 0;
        lastTime = q.QuadPart;
    }
}

void reshape(int w, int h)
{
    // установить новую область просмотра, равную всей области окна
    glViewport(0, 0, (GLsizei)w, (GLsizei)h);

    // установить матрицу проекции с правильным аспектом
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(25.0, (float)w / h, 0.2, 70.0);
}

void display(void)
{
    glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LIGHTING);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    camera.apply();

    light.apply(GL_LIGHT0);

    // Выводим плоскость основания с текстурой
    drawPlane();

    // Выводим все игровые объекты
    for (int y = 0; y < 21; ++y) {
        for (int x = 0; x < 21; ++x) {
            if (mapObjects[y][x] != nullptr) {
                mapObjects[y][x]->draw();
            }
        }
    }

    // Выводим игрока (если не погиб)
    if (player != nullptr) {
        player->draw();
    }

    // Выводим монстров
    for (auto& monster : monsters) {
        if (monster != nullptr) {
            monster->draw();
        }
    }

    // ВЫВОДИМ БОМБУ (если есть)
    if (bomb != nullptr) {
        bomb->draw();
    }

    glutSwapBuffers();
    updateWindowTitleWithFPS();
}