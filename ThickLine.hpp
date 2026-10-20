#pragma once
#include <SFML/Graphics.hpp>
#include <cmath>

class sfLine : public sf::Drawable
{
public:
    sfLine(const sf::Vector2f &point1, const sf::Vector2f &point2) : sfLine()
    {
        SetPoints(point1, point2);
    }
    sfLine() : color(sf::Color::White), thickness(2.f)
    {
        for (int i = 0; i < 4; ++i)
            vertices[i].color = color;
    }
    void SetPoints(const sf::Vector2f &point1, const sf::Vector2f &point2)
    {
        sf::Vector2f direction = point2 - point1;
        float length = std::sqrt(direction.x * direction.x + direction.y * direction.y);
        sf::Vector2f unitDirection = length > 0 ? direction / length : sf::Vector2f(1, 0);
        sf::Vector2f unitPerpendicular(-unitDirection.y, unitDirection.x);

        sf::Vector2f offset = (thickness / 2.f) * unitPerpendicular;

        vertices[0].position = point1 + offset;
        vertices[1].position = point2 + offset;
        vertices[2].position = point2 - offset;
        vertices[3].position = point1 - offset;
    }
    void draw(sf::RenderTarget &target, sf::RenderStates states) const override
    {
        target.draw(vertices, 4, sf::PrimitiveType::TriangleFan, states);
    }

private:
    sf::Vertex vertices[4];
    sf::Color color;
    float thickness;
};
