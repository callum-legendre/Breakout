#include "vector2.h"
#include <cmath>

Vector2::Vector2(float xPos, float yPos)
{
    x = xPos;
    y = yPos;
}

bool Vector2::operator==(const Vector2& rvalue) const
{
    if (x == rvalue.x && y == rvalue.y){
        return true;
    }
    else {
        return false;
    }
}

void Vector2::Normalise()
{
    const float magnitude = CalculateMagntude();

    if (magnitude != 0){
        x = x / magnitude;
        y = y / magnitude;
    }
    else {
        x = 0;
        y = 0;
    }
}

float Vector2::CalculateMagntude() const
{
    return std::sqrt(x * x + y * y);
}

float Dot(Vector2 vec1, Vector2 vec2)
{
    return (vec1.x * vec2.x) + (vec1.y * vec2.y);
}

Vector2 Distance(Vector2 vec1, Vector2 vec2)
{
    return Vector2(vec1.x - vec2.x, vec1.y - vec2.y);
}
