#pragma once

#include <glad/glad.h>
#include <glm/glm.hpp>
#include "SpriteTexture.h"
#include "SpriteSheet.h"
#include "Transform.h"

// 2D sprite drawer working in PIXEL coordinates.
// An orthographic projection maps the screen to (0,0) top-left ..
// (width,height) bottom-right, with y growing downwards.
class SpriteRenderer
{
public:
    bool Init(int screenWidth, int screenHeight);
    void Shutdown();

    // Enables alpha blending. Call once before drawing sprites.
    void Begin();

    // Draws a whole texture using the transform's model matrix.
    void Draw(const SpriteTexture& texture, const Transform& transform);

    // Draws ONE frame of a sprite sheet (selected through UV coordinates)
    // using the transform's model matrix.
    void DrawFrame(const SpriteSheet& sheet, int frame, const Transform& transform);

    // Disables blending again.
    void End();

private:
    void DrawUV(GLuint textureId, const glm::mat4& model, const UVRect& uv);

    GLuint m_vao = 0;
    GLuint m_vbo = 0;
    GLuint m_ebo = 0;
    GLuint m_program = 0;

    GLint m_projectionLoc = -1;
    GLint m_modelLoc = -1;
    GLint m_uvRectLoc = -1;

    glm::mat4 m_projection = glm::mat4(1.0f);
};