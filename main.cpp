#include "Matrix.hpp"
#include "ThickLine.hpp"
#include "Vector.hpp"
#include <SFML/Graphics.hpp>
#include <cmath>

constexpr float PI = 3.14159265358979f;
constexpr float NEAR_Z = 0.5f;
constexpr float FAR_Z = 4.5f;
constexpr unsigned int WINDOW_SIZE = 600;

int main()
{
    sf::ContextSettings settings;
    settings.antiAliasingLevel = 8;
    sf::RenderWindow window(sf::VideoMode({WINDOW_SIZE, WINDOW_SIZE}), "Tesseract", sf::Style::Close,
                            sf::State::Windowed, settings);
    window.setVerticalSyncEnabled(true);
    sf::CircleShape shape(5.f);
    shape.setOrigin({5, 5});
    shape.setFillColor(sf::Color::White);

    Vector<float> points4D[16] = {
        {{-1, -1, -1, 1}},
        {{1, -1, -1, 1}},
        {{1, 1, -1, 1}},
        {{-1, 1, -1, 1}},
        {{-1, -1, 1, 1}},
        {{1, -1, 1, 1}},
        {{1, 1, 1, 1}},
        {{-1, 1, 1, 1}},

        {{-1, -1, -1, -1}},
        {{1, -1, -1, -1}},
        {{1, 1, -1, -1}},
        {{-1, 1, -1, -1}},
        {{-1, -1, 1, -1}},
        {{1, -1, 1, -1}},
        {{1, 1, 1, -1}},
        {{-1, 1, 1, -1}},
    };

    // The 32 edges of the tesseract: two cubes (w = 1 and w = -1) and the edges connecting them
    std::vector<std::pair<size_t, size_t>> edges;
    for (size_t cube = 0; cube < 16; cube += 8)
    {
        for (size_t i = 0; i < 4; i++)
        {
            edges.push_back({cube + i, cube + (i + 1) % 4});
            edges.push_back({cube + i + 4, cube + (i + 1) % 4 + 4});
            edges.push_back({cube + i, cube + i + 4});
        }
    }
    for (size_t i = 0; i < 8; i++)
    {
        edges.push_back({i, i + 8});
    }

    // 3D -> 2D perspective projection and a fixed camera rotation, these don't change between frames
    const float fov = 60.0f * (PI / 180.0f);
    const float aspectRatio = 1.0f;
    const Matrix<float> projection3D({
        {fov * aspectRatio, 0, 0, 0},
        {0, fov, 0, 0},
        {0, 0, (FAR_Z + NEAR_Z) / (FAR_Z - NEAR_Z), (2 * NEAR_Z * FAR_Z) / (FAR_Z - NEAR_Z)},
        {0, 0, 1, 0},
    });
    const float angle3D = -PI / 2.f;
    const Matrix<float> rotationX({
        {1, 0, 0, 0},
        {0, std::cos(angle3D), -std::sin(angle3D), 0},
        {0, std::sin(angle3D), std::cos(angle3D), 0},
        {0, 0, 0, 1},
    });
    const float scale = WINDOW_SIZE * 0.75f;
    const float center = WINDOW_SIZE / 2.f;

    sf::Vector2f projpoints[16];
    float angle = 0.f;
    bool paused = false;
    sf::Clock clock;
    sfLine line;
    while (window.isOpen())
    {
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
            {
                window.close();
            }
            else if (const auto *key = event->getIf<sf::Event::KeyPressed>())
            {
                if (key->code == sf::Keyboard::Key::Escape)
                {
                    window.close();
                }
                else if (key->code == sf::Keyboard::Key::Space)
                {
                    paused = !paused;
                }
            }
        }

        float dt = clock.restart().asSeconds();
        if (!paused)
        {
            angle -= dt;
        }

        const Matrix<float> rotationXY({
            {std::cos(angle), -std::sin(angle), 0, 0},
            {std::sin(angle), std::cos(angle), 0, 0},
            {0, 0, 1, 0},
            {0, 0, 0, 1},
        });
        const Matrix<float> rotationZW({
            {1, 0, 0, 0},
            {0, 1, 0, 0},
            {0, 0, std::cos(angle), -std::sin(angle)},
            {0, 0, std::sin(angle), std::cos(angle)},
        });

        for (size_t i = 0; i < 16; i++)
        {
            // Rotate in 4D and project to 3D (perspective along the w axis)
            Matrix<float> rotated = rotationXY * (rotationZW * Matrix<float>(points4D[i]));

            float distance = 2;
            float w = 1 / (distance - rotated[3][0]);

            Matrix<float> projection4D({
                {w, 0, 0, 0},
                {0, w, 0, 0},
                {0, 0, w, 0},
            });
            Vector<float> v = (projection4D * rotated).AsVector();

            // Rotate the camera and project to 2D
            v.Append(1);
            Matrix<float> point = rotationX * Matrix<float>(v);
            point[2][0] -= 5;

            Vector<float> projectedpoint = (projection3D * point).AsVector();
            projectedpoint /= projectedpoint[3];

            projpoints[i] = {projectedpoint[0] * scale + center, projectedpoint[1] * scale + center};
        }

        window.clear(sf::Color(100, 100, 100));
        for (auto &&[a, b] : edges)
        {
            line.SetPoints(projpoints[a], projpoints[b]);
            window.draw(line);
        }
        for (auto &&point : projpoints)
        {
            shape.setPosition(point);
            window.draw(shape);
        }
        window.display();
    }

    return EXIT_SUCCESS;
}
