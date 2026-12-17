#include "Graphics.h"
#include "Config.h"

#include <algorithm>
#include <cmath>
#include <sstream>

namespace {

    // Создание вершины для рисования линий.
    sf::Vertex makeVertex(float x, float y, sf::Color color) {
        return sf::Vertex(sf::Vector2f(x, y), color);
    }

    // Определение цвета точки координатной сетки.
    sf::Color gridColor(double u, double v) {
        const double du = std::abs(
            u - std::round(u / Config::GRID_SPACING)
            * Config::GRID_SPACING
        );

        const double dv = std::abs(
            v - std::round(v / Config::GRID_SPACING)
            * Config::GRID_SPACING
        );

        const bool majorU = std::abs(
            u - std::round(u / Config::MAJOR_GRID_SPACING)
            * Config::MAJOR_GRID_SPACING
        ) < Config::GRID_LINE_WIDTH * Config::MAJOR_LINE_MULTIPLIER;

        const bool majorV = std::abs(
            v - std::round(v / Config::MAJOR_GRID_SPACING)
            * Config::MAJOR_GRID_SPACING
        ) < Config::GRID_LINE_WIDTH * Config::MAJOR_LINE_MULTIPLIER;

        const bool isGridLine =
            du < Config::GRID_LINE_WIDTH ||
            dv < Config::GRID_LINE_WIDTH;

        if (majorU || majorV)
            return Config::GRID_MAJOR;

        if (isGridLine)
            return Config::GRID_MINOR;

        return Config::GRID_BACKGROUND;
    }

}

// ------------------------------------------------------------
// Конструктор
// ------------------------------------------------------------

OpticsGraphics::OpticsGraphics()
    : window(
        sf::VideoMode(
            Config::WINDOW_WIDTH,
            Config::WINDOW_HEIGHT
        ),
        "Optics: refraction in a glass plate"
    ),
    thickness(Config::INITIAL_THICKNESS),
    refractiveIndex(Config::INITIAL_REFRACTIVE_INDEX),
    cameraY(Config::INITIAL_CAMERA_Y),
    cameraDistance(Config::CAMERA_DISTANCE),
    objectDistance(Config::OBJECT_DISTANCE),
    selectedAngleDegrees(Config::INITIAL_ANGLE)
{
    window.setFramerateLimit(Config::FRAME_RATE);

    originalTexture.create(
        Config::IMAGE_WIDTH,
        Config::IMAGE_HEIGHT
    );

    refractedTexture.create(
        Config::IMAGE_WIDTH,
        Config::IMAGE_HEIGHT
    );

    tryLoadFont();
}

// ------------------------------------------------------------
// Загрузка шрифта
// ------------------------------------------------------------

void OpticsGraphics::tryLoadFont() {
    for (unsigned int i = 0; i < Config::FONT_PATH_COUNT; ++i) {
        if (font.loadFromFile(Config::FONT_PATHS[i])) {
            hasFont = true;
            return;
        }
    }

    hasFont = false;
}

// ------------------------------------------------------------
// Главный цикл программы
// ------------------------------------------------------------

void OpticsGraphics::run() {
    while (window.isOpen()) {
        processEvents();

        if (imagesDirty)
            updateImages();

        drawFrame();
    }
}

// ------------------------------------------------------------
// Обработка событий клавиатуры
// ------------------------------------------------------------

void OpticsGraphics::processEvents() {
    sf::Event event{};

    while (window.pollEvent(event)) {

        if (event.type == sf::Event::Closed) {
            window.close();
        }

        if (event.type == sf::Event::KeyPressed) {

            switch (event.key.code) {

            case sf::Keyboard::Escape:
                window.close();
                break;

                // Изменение толщины стекла
            case sf::Keyboard::Up:
                thickness = std::min(
                    Config::MAX_THICKNESS,
                    thickness + Config::THICKNESS_STEP
                );
                imagesDirty = true;
                break;

            case sf::Keyboard::Down:
                thickness = std::max(
                    Config::MIN_THICKNESS,
                    thickness - Config::THICKNESS_STEP
                );
                imagesDirty = true;
                break;

                // Изменение показателя преломления
            case sf::Keyboard::Right:
                refractiveIndex = std::min(
                    Config::MAX_REFRACTIVE_INDEX,
                    refractiveIndex + Config::REFRACTIVE_INDEX_STEP
                );
                imagesDirty = true;
                break;

            case sf::Keyboard::Left:
                refractiveIndex = std::max(
                    Config::MIN_REFRACTIVE_INDEX,
                    refractiveIndex - Config::REFRACTIVE_INDEX_STEP
                );
                imagesDirty = true;
                break;

                // Перемещение камеры
            case sf::Keyboard::W:
                cameraY = std::min(
                    Config::MAX_CAMERA_Y,
                    cameraY + Config::CAMERA_STEP
                );
                imagesDirty = true;
                break;

            case sf::Keyboard::S:
                cameraY = std::max(
                    Config::MIN_CAMERA_Y,
                    cameraY - Config::CAMERA_STEP
                );
                imagesDirty = true;
                break;

                // Изменение угла луча
            case sf::Keyboard::A:
                selectedAngleDegrees = std::max(
                    Config::MIN_ANGLE,
                    selectedAngleDegrees - Config::ANGLE_STEP
                );
                break;

            case sf::Keyboard::D:
                selectedAngleDegrees = std::min(
                    Config::MAX_ANGLE,
                    selectedAngleDegrees + Config::ANGLE_STEP
                );
                break;

                // Сброс параметров
            case sf::Keyboard::R:
                thickness = Config::INITIAL_THICKNESS;
                refractiveIndex = Config::INITIAL_REFRACTIVE_INDEX;
                cameraY = Config::INITIAL_CAMERA_Y;
                selectedAngleDegrees = Config::INITIAL_ANGLE;
                imagesDirty = true;
                break;

            default:
                break;
            }
        }
    }
}

// ------------------------------------------------------------
// Построение изображений
// ------------------------------------------------------------

void OpticsGraphics::updateImages() {

    originalImage.create(
        Config::IMAGE_WIDTH,
        Config::IMAGE_HEIGHT,
        Config::WHITE
    );

    refractedImage.create(
        Config::IMAGE_WIDTH,
        Config::IMAGE_HEIGHT,
        Config::WHITE
    );

    for (unsigned int py = 0; py < Config::IMAGE_HEIGHT; ++py) {

        const double slope =
            (static_cast<double>(py) -
                Config::IMAGE_HEIGHT / Config::HALF)
            / Config::FOCAL_LENGTH;

        const double angle = std::atan(slope);

        for (unsigned int px = 0; px < Config::IMAGE_WIDTH; ++px) {

            const double u =
                (static_cast<double>(px) -
                    Config::IMAGE_WIDTH / Config::HALF)
                * Config::HORIZONTAL_SCALE;

            const RayResult ray = traceParallelPlate(
                cameraY,
                cameraDistance,
                thickness,
                objectDistance,
                angle,
                Config::AIR_REFRACTIVE_INDEX,
                refractiveIndex
            );

            const double noGlassY =
                cameraY +
                (cameraDistance + thickness + objectDistance) * slope;

            const double withGlassY =
                ray.success ? ray.yAtObject : noGlassY;

            originalImage.setPixel(
                px,
                py,
                gridColor(u, noGlassY)
            );

            refractedImage.setPixel(
                px,
                py,
                gridColor(u, withGlassY)
            );
        }
    }

    originalTexture.loadFromImage(originalImage);
    refractedTexture.loadFromImage(refractedImage);

    imagesDirty = false;
}

// ------------------------------------------------------------
// Отрисовка панели с изображением
// ------------------------------------------------------------

void OpticsGraphics::drawPanel(
    const sf::Texture& texture,
    float x,
    float y,
    const std::string& title
) {
    sf::RectangleShape background(
        sf::Vector2f(
            static_cast<float>(Config::IMAGE_WIDTH),
            static_cast<float>(Config::IMAGE_HEIGHT)
        )
    );

    background.setPosition(x, y);
    background.setFillColor(Config::WHITE);

    window.draw(background);

    sf::Sprite sprite(texture);
    sprite.setPosition(x, y);

    window.draw(sprite);

    sf::RectangleShape border(
        sf::Vector2f(
            static_cast<float>(Config::IMAGE_WIDTH),
            static_cast<float>(Config::IMAGE_HEIGHT)
        )
    );

    border.setPosition(x, y);
    border.setFillColor(sf::Color::Transparent);
    border.setOutlineThickness(Config::BORDER_THICKNESS);
    border.setOutlineColor(Config::PANEL_BORDER);

    window.draw(border);

    if (hasFont) {
        sf::Text text(
            title,
            font,
            Config::PANEL_TITLE_FONT_SIZE
        );

        text.setFillColor(Config::WHITE);

        text.setPosition(
            x + Config::PANEL_TITLE_OFFSET_X,
            y - Config::PANEL_TITLE_OFFSET_Y
        );

        window.draw(text);
    }
}

// ------------------------------------------------------------
// Диаграмма хода лучей
// ------------------------------------------------------------

void OpticsGraphics::drawRayDiagram() {

    const float top = Config::DIAGRAM_TOP;
    const float bottom = Config::DIAGRAM_BOTTOM;

    const float xCamera = Config::CAMERA_X;
    const float xFront = Config::FRONT_X;

    const float xBack =
        xFront + static_cast<float>(
            thickness * Config::PLATE_SCALE
            );

    const float xObject = Config::OBJECT_X;
    const float centerY = Config::DIAGRAM_CENTER_Y;

    const double angle =
        selectedAngleDegrees * Config::PI
        / Config::DEGREES_IN_HALF_CIRCLE;

    const RayResult ray = traceParallelPlate(
        cameraY,
        cameraDistance,
        thickness,
        objectDistance,
        angle,
        Config::AIR_REFRACTIVE_INDEX,
        refractiveIndex
    );

    // Стеклянная пластина
    sf::RectangleShape plate(
        sf::Vector2f(
            std::max(
                Config::MIN_PLATE_WIDTH,
                xBack - xFront
            ),
            bottom - top
        )
    );

    plate.setPosition(xFront, top);
    plate.setFillColor(Config::PLATE_FILL);
    plate.setOutlineThickness(Config::PLATE_BORDER_THICKNESS);
    plate.setOutlineColor(Config::PLATE_BORDER);

    window.draw(plate);

    // Главная оптическая ось
    sf::Vertex axis[] = {
        makeVertex(
            Config::DIAGRAM_AXIS_LEFT,
            centerY,
            Config::AXIS
        ),
        makeVertex(
            Config::DIAGRAM_AXIS_RIGHT,
            centerY,
            Config::AXIS
        )
    };

    window.draw(axis, 2, sf::Lines);

    // Нормали к поверхностям пластины
    sf::Vertex normals[] = {
        makeVertex(
            xFront,
            top + Config::DIAGRAM_EDGE_OFFSET,
            Config::NORMAL
        ),
        makeVertex(
            xFront,
            bottom - Config::DIAGRAM_EDGE_OFFSET,
            Config::NORMAL
        ),
        makeVertex(
            xBack,
            top + Config::DIAGRAM_EDGE_OFFSET,
            Config::NORMAL
        ),
        makeVertex(
            xBack,
            bottom - Config::DIAGRAM_EDGE_OFFSET,
            Config::NORMAL
        )
    };

    window.draw(normals, 4, sf::Lines);

    // Координаты прохождения луча
    const float startY =
        centerY - static_cast<float>(
            (cameraY + cameraDistance * std::tan(angle))
            * Config::RAY_SCALE
            );

    const float frontY =
        ray.success
        ? centerY - static_cast<float>(
            ray.yAtFront * Config::RAY_SCALE
            )
        : startY;

    const float backY =
        ray.success
        ? centerY - static_cast<float>(
            ray.yAtBack * Config::RAY_SCALE
            )
        : centerY;

    const float endY =
        ray.success
        ? centerY - static_cast<float>(
            ray.yAtObject * Config::RAY_SCALE
            )
        : centerY;

    // Участки луча
    sf::Vertex segments[] = {
        makeVertex(xCamera, startY, Config::INCIDENT_RAY),
        makeVertex(xFront, frontY, Config::INCIDENT_RAY),

        makeVertex(xFront, frontY, Config::GLASS_RAY),
        makeVertex(xBack, backY, Config::GLASS_RAY),

        makeVertex(xBack, backY, Config::EXIT_RAY),
        makeVertex(xObject, endY, Config::EXIT_RAY)
    };

    window.draw(segments, 6, sf::Lines);

    // Камера
    sf::CircleShape cameraDot(
        Config::CAMERA_DOT_RADIUS
    );

    cameraDot.setOrigin(
        Config::CAMERA_DOT_RADIUS,
        Config::CAMERA_DOT_RADIUS
    );

    cameraDot.setPosition(xCamera, startY);
    cameraDot.setFillColor(Config::CAMERA_DOT);

    window.draw(cameraDot);

    // Объект
    sf::CircleShape objectDot(
        Config::OBJECT_DOT_RADIUS
    );

    objectDot.setOrigin(
        Config::OBJECT_DOT_RADIUS,
        Config::OBJECT_DOT_RADIUS
    );

    objectDot.setPosition(xObject, endY);
    objectDot.setFillColor(Config::EXIT_RAY);

    window.draw(objectDot);

    // Подписи
    if (hasFont) {

        auto label = [&](const std::string& value,
            float x,
            float y,
            unsigned int size = Config::DIAGRAM_FONT_SIZE) {

                sf::Text text(value, font, size);

                text.setFillColor(Config::DIAGRAM_TEXT);
                text.setPosition(x, y);

                window.draw(text);
            };

        label(
            "Camera",
            xCamera - Config::CAMERA_LABEL_OFFSET,
            top - Config::DIAGRAM_EDGE_OFFSET
        );

        label(
            "Air",
            Config::CAMERA_X + Config::LABEL_OFFSET * 5,
            top + Config::LABEL_OFFSET
        );

        label(
            "Glass",
            xFront + Config::LABEL_OFFSET,
            top + Config::LABEL_OFFSET
        );

        label(
            "Object / grid",
            xObject - Config::OBJECT_LABEL_OFFSET,
            top - Config::DIAGRAM_EDGE_OFFSET
        );

        label(
            "Normal",
            xFront - Config::NORMAL_LABEL_OFFSET - Config::LABEL_OFFSET,
            bottom - Config::NORMAL_LABEL_OFFSET,
            Config::SMALL_FONT_SIZE
        );

        label(
            "Normal",
            xBack + Config::LABEL_OFFSET,
            bottom - Config::NORMAL_LABEL_OFFSET,
            Config::SMALL_FONT_SIZE
        );

        // Значения углов
        if (ray.success) {

            std::ostringstream out;

            out.setf(std::ios::fixed);
            out.precision(Config::ANGLE_PRECISION);

            out << "theta1 = " << selectedAngleDegrees
                << " deg   theta2 = "
                << ray.glassAngle *
                Config::DEGREES_IN_HALF_CIRCLE / Config::PI
                << " deg   theta3 = "
                << ray.exitAngle *
                Config::DEGREES_IN_HALF_CIRCLE / Config::PI
                << " deg";

            label(
                out.str(),
                Config::RIGHT_PANEL_X - Config::LABEL_OFFSET * 15,
                bottom - Config::NORMAL_LABEL_OFFSET,
                Config::DIAGRAM_FONT_SIZE
            );
        }
    }
}

// ------------------------------------------------------------
// Отрисовка всего кадра
// ------------------------------------------------------------

void OpticsGraphics::drawFrame() {

    window.clear(Config::WINDOW_BACKGROUND);

    // Исходное изображение
    drawPanel(
        originalTexture,
        Config::LEFT_PANEL_X,
        Config::PANEL_Y,
        "Original image (without glass)"
    );

    // Изображение через стекло
    drawPanel(
        refractedTexture,
        Config::RIGHT_PANEL_X,
        Config::PANEL_Y,
        "Image seen through glass"
    );

    // Диаграмма лучей
    drawRayDiagram();

    if (hasFont) {

        // Текущие параметры
        std::ostringstream info;

        info.setf(std::ios::fixed);
        info.precision(Config::PARAMETER_PRECISION);

        info << "Thickness: " << thickness
            << " m   n(glass): " << refractiveIndex
            << "   camera Y: " << cameraY
            << " m   ray angle: " << selectedAngleDegrees
            << " deg";

        sf::Text line(
            info.str(),
            font,
            Config::INFO_FONT_SIZE
        );

        line.setFillColor(Config::INFO_TEXT);

        line.setPosition(
            Config::LEFT_PANEL_X,
            Config::INFO_Y
        );

        window.draw(line);

        // Подсказки по управлению
        sf::Text help(
            "UP/DOWN: thickness   LEFT/RIGHT: refractive index   "
            "W/S: move camera   A/D: ray angle   R: reset   ESC: exit",
            font,
            Config::HELP_FONT_SIZE
        );

        help.setFillColor(Config::HELP_TEXT);

        help.setPosition(
            Config::LEFT_PANEL_X,
            Config::HELP_Y
        );

        window.draw(help);
    }

    window.display();
}