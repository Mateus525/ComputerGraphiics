#pragma once

#include <vector>
#include <glad/glad.h>

struct BackgroundLayer
{
    float speed;       // UV units per second
    float tiling;      // how many times the texture repeats across the screen
    float brightness;  // dim far layers so they feel distant
};

class Background
{
public:
    // Loads the texture, builds the quad and shader. Returns false on failure.
    bool Init(const char* texturePath);

    // Adds a layer. Layers are drawn in the order they are added (back to front).
    void AddLayer(float speed, float tiling, float brightness);

    // Draws all layers. 'time' is the time in seconds since the program started.
    void Render(float time);

    // Releases all GPU resources.
    void Shutdown();

private:
    GLuint m_vao = 0;
    GLuint m_vbo = 0;
    GLuint m_ebo = 0;
    GLuint m_texture = 0;
    GLuint m_program = 0;

    GLint m_offsetLoc = -1;
    GLint m_tilingLoc = -1;
    GLint m_brightnessLoc = -1;

    std::vector<BackgroundLayer> m_layers;
};
