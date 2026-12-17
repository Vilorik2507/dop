#pragma once

#include <SFML/Graphics.hpp>

// Все настройки приложения находятся в одном месте.
struct Config {
    // Окно
    static constexpr unsigned int WINDOW_WIDTH = 1180;
    static constexpr unsigned int WINDOW_HEIGHT = 760;
    static constexpr unsigned int FRAME_RATE = 60;

    // Размеры изображений
    static constexpr unsigned int IMAGE_WIDTH = 500;
    static constexpr unsigned int IMAGE_HEIGHT = 350;

    // Начальные параметры физической модели
    static constexpr double INITIAL_THICKNESS = 0.8;
    static constexpr double INITIAL_REFRACTIVE_INDEX = 1.5;
    static constexpr double INITIAL_CAMERA_Y = 0.0;
    static constexpr double CAMERA_DISTANCE = 2.0;
    static constexpr double OBJECT_DISTANCE = 3.0;
    static constexpr double INITIAL_ANGLE = 30.0;
    static constexpr double AIR_REFRACTIVE_INDEX = 1.0;

    // Ограничения толщины стекла
    static constexpr double MIN_THICKNESS = 0.1;
    static constexpr double MAX_THICKNESS = 2.0;
    static constexpr double THICKNESS_STEP = 0.1;

    // Ограничения показателя преломления
    static constexpr double MIN_REFRACTIVE_INDEX = 1.0;
    static constexpr double MAX_REFRACTIVE_INDEX = 2.2;
    static constexpr double REFRACTIVE_INDEX_STEP = 0.05;

    // Перемещение камеры
    static constexpr double MIN_CAMERA_Y = -1.5;
    static constexpr double MAX_CAMERA_Y = 1.5;
    static constexpr double CAMERA_STEP = 0.1;

    // Угол луча
    static constexpr double MIN_ANGLE = -55.0;
    static constexpr double MAX_ANGLE = 55.0;
    static constexpr double ANGLE_STEP = 2.0;

    // Параметры построения изображений
    static constexpr double FOCAL_LENGTH = 250.0;
    static constexpr double HORIZONTAL_SCALE = 0.012;

    // Параметры координатной сетки
    static constexpr double GRID_SPACING = 0.25;
    static constexpr double GRID_LINE_WIDTH = 0.012;
    static constexpr double MAJOR_GRID_SPACING = 1.0;
    static constexpr double MAJOR_LINE_MULTIPLIER = 1.8;

    // Расположение панелей с изображениями
    static constexpr float LEFT_PANEL_X = 55.0f;
    static constexpr float RIGHT_PANEL_X = 625.0f;
    static constexpr float PANEL_Y = 65.0f;

    // Положение информационных надписей
    static constexpr float INFO_Y = 435.0f;
    static constexpr float HELP_Y = 738.0f;
    static constexpr float PANEL_TITLE_OFFSET_X = 8.0f;
    static constexpr float PANEL_TITLE_OFFSET_Y = 27.0f;

    // Размеры и оформление текста
    static constexpr unsigned int PANEL_TITLE_FONT_SIZE = 18;
    static constexpr unsigned int INFO_FONT_SIZE = 16;
    static constexpr unsigned int HELP_FONT_SIZE = 13;
    static constexpr unsigned int DIAGRAM_FONT_SIZE = 14;
    static constexpr unsigned int SMALL_FONT_SIZE = 12;

    // Координаты диаграммы лучей
    static constexpr float DIAGRAM_TOP = 470.0f;
    static constexpr float DIAGRAM_BOTTOM = 720.0f;
    static constexpr float CAMERA_X = 220.0f;
    static constexpr float FRONT_X = 440.0f;
    static constexpr float OBJECT_X = 1010.0f;
    static constexpr float DIAGRAM_CENTER_Y = 600.0f;

    // Масштаб диаграммы
    static constexpr float PLATE_SCALE = 110.0f;
    static constexpr float RAY_SCALE = 55.0f;
    static constexpr float MIN_PLATE_WIDTH = 5.0f;

    // Отступы диаграммы
    static constexpr float DIAGRAM_AXIS_LEFT = 65.0f;
    static constexpr float DIAGRAM_AXIS_RIGHT = 1090.0f;
    static constexpr float DIAGRAM_EDGE_OFFSET = 5.0f;
    static constexpr float LABEL_OFFSET = 8.0f;
    static constexpr float NORMAL_LABEL_OFFSET = 24.0f;
    static constexpr float CAMERA_LABEL_OFFSET = 25.0f;
    static constexpr float OBJECT_LABEL_OFFSET = 45.0f;

    // Размеры точек на диаграмме
    static constexpr float CAMERA_DOT_RADIUS = 6.0f;
    static constexpr float OBJECT_DOT_RADIUS = 5.0f;

    // Оформление линий
    static constexpr float BORDER_THICKNESS = 1.5f;
    static constexpr float PLATE_BORDER_THICKNESS = 1.0f;
    static constexpr float NORMAL_LINE_WIDTH = 1.0f;

    // Цвета
    inline static const sf::Color WINDOW_BACKGROUND{ 28, 32, 38 };

    inline static const sf::Color GRID_MAJOR{ 30, 75, 120 };
    inline static const sf::Color GRID_MINOR{ 95, 145, 185 };
    inline static const sf::Color GRID_BACKGROUND{ 242, 246, 250 };

    inline static const sf::Color PANEL_BORDER{ 45, 55, 65 };
    inline static const sf::Color PLATE_FILL{ 120, 190, 235, 65 };
    inline static const sf::Color PLATE_BORDER{ 70, 145, 195 };

    inline static const sf::Color AXIS{ 130, 130, 130 };
    inline static const sf::Color NORMAL{ 80, 80, 80 };

    inline static const sf::Color INCIDENT_RAY{ 225, 85, 55 };
    inline static const sf::Color GLASS_RAY{ 45, 145, 90 };
    inline static const sf::Color EXIT_RAY{ 40, 100, 210 };

    inline static const sf::Color CAMERA_DOT{ 35, 35, 35 };
    inline static const sf::Color DIAGRAM_TEXT{ 25, 30, 35 };
    inline static const sf::Color INFO_TEXT{ 235, 240, 245 };
    inline static const sf::Color HELP_TEXT{ 220, 225, 230 };
    inline static const sf::Color WHITE{ 255, 255, 255 };

    // Прочие математические константы
    static constexpr double PI = 3.14159265358979323846;
    static constexpr double DEGREES_IN_HALF_CIRCLE = 180.0;
    static constexpr double HALF = 2.0;

    // Пути к шрифтам
    inline static const char* FONT_PATHS[] = {
        "C:/Windows/Fonts/arial.ttf",
        "C:/Windows/Fonts/segoeui.ttf",
        "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf",
        "/System/Library/Fonts/Supplemental/Arial.ttf"
    };

    static constexpr unsigned int FONT_PATH_COUNT =
        sizeof(FONT_PATHS) / sizeof(FONT_PATHS[0]);

    // Точность вывода чисел
    static constexpr int ANGLE_PRECISION = 1;
    static constexpr int PARAMETER_PRECISION = 2;
};