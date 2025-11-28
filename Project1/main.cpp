#include "includer.h"
#include "GraphicObject.h"
#include "Data.h"
#include "Display.h"
#include "Simulation.h"
#include <IL/il.h>
#include <IL/ilu.h>
#include <IL/ilut.h>

using namespace glm;
using namespace std;




void main(int argc, char** argv)
{
	setlocale(LC_ALL, "ru");
	ilInit();
	iluInit();
	ilutInit();
	std::cout << "DevIL initialized successfully!" << std::endl;
	// Проверка версии библиотеки
	std::cout << "DevIL version: " << ilGetInteger(IL_VERSION_NUM) << std::endl;

	glutInit(&argc, argv);

	glutInitDisplayMode(GLUT_RGBA | GLUT_DOUBLE | GLUT_DEPTH | GLUT_MULTISAMPLE);

	glutInitWindowSize(800, 600);
	glutCreateWindow("Labirint");
	// инициализация GLEW
	GLenum err = glewInit();
	if (GLEW_OK != err)
	{
		printf("Error: %s\n", glewGetErrorString(err));
	}
	printf("Status: Using GLEW %s\n", glewGetString(GLEW_VERSION));
	// проверка поддержки расширения для работы с буфером VBO
	if (GLEW_ARB_vertex_buffer_object) {
		printf("VBO is supported");
	};

	// базовая инициализация данных
	initData();

	// регистрация callback-ов
	glutDisplayFunc(display);
	glutReshapeFunc(reshape);
	//// симуляция — вызывается максимально часто
	glutIdleFunc(simulation);


	// основной цикл обработки сообщений ОС
	glutMainLoop();

	
};


