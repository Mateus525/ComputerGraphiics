#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

// Position, size and rotation of a sprite, in pixel coordinates.
//
//  - position: CENTER of the sprite, in pixels (origin top-left, y down)
//  - size:     width and height in pixels
//  - rotation: radians, around the sprite's center.
//              Because y points down, a positive angle turns CLOCKWISE.
struct Transform
{
    glm::vec2 position = glm::vec2(0.0f);
    glm::vec2 size     = glm::vec2(1.0f);
    float     rotation = 0.0f;

    // Model matrix = Translation * Rotation * Scale
    // (applied right to left: scale the unit quad, rotate it, then move it)
    glm::mat4 GetModelMatrix() const
    {
        glm::mat4 model(1.0f);
        model = glm::translate(model, glm::vec3(position, 0.0f));
        model = glm::rotate(model, rotation, glm::vec3(0.0f, 0.0f, 1.0f));
        model = glm::scale(model, glm::vec3(size, 1.0f));
        return model;
    }
};
