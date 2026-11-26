#include "Background.h"
#include "Utils.h"

#include <cmath>

static const char* kVertexShader = R"glsl(
#version 330 core
in vec2 position;
in vec2 texCoord;

out vec2 TexCoord;

void main()
{
    TexCoord = texCoord;
    gl_Position = vec4(position, 0.0, 1.0);
}
)glsl";

static const char* kFragmentShader = R"glsl(
#version 330 core
in vec2 TexCoord;
out vec4 outColor;

uniform sampler2D background;
uniform vec2  uvOffset;    // scroll amount
uniform float uvTiling;    // texture repeats
uniform float brightness;

void main()
{
    vec2 uv = TexCoord * uvTiling + uvOffset;   // GL_REPEAT wraps this
    outColor = vec4(texture(background, uv).rgb * brightness, 1.0);
}
)glsl";

bool Background::Init(const char* texturePath)
{
    // Fullscreen quad: position (x, y) + texture coords (u, v)
    float vertices[] = {
         1.0f,  1.0f, 1.0f, 1.0f,  // top right
         1.0f, -1.0f, 1.0f, 0.0f,  // bottom right
        -1.0f, -1.0f, 0.0f, 0.0f,  // bottom left
        -1.0f,  1.0f, 0.0f, 1.0f   // top left
    };
    unsigned int indices[] = { 0, 1, 3, 1, 2, 3 };

    glGenVertexArrays(1, &m_vao);
    glBindVertexArray(m_vao);

    glGenBuffers(1, &m_vbo);
    glBindBuffer(GL_ARRAY_BUFFER, m_vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    glGenBuffers(1, &m_ebo);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_ebo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

    m_texture = GenerateTexture(0, texturePath, true);
    if (!m_texture)
    {
        Shutdown();
        return false;
    }

    m_program = CreateShaderProgram(kVertexShader, kFragmentShader);
    if (!m_program)
    {
        Shutdown();
        return false;
    }
    glUseProgram(m_program);

    glUniform1i(glGetUniformLocation(m_program, "background"), 0);  // Texture unit 0
    m_offsetLoc = glGetUniformLocation(m_program, "uvOffset");
    m_tilingLoc = glGetUniformLocation(m_program, "uvTiling");
    m_brightnessLoc = glGetUniformLocation(m_program, "brightness");

    const GLsizei stride = 4 * sizeof(float);

    GLint posAttrib = glGetAttribLocation(m_program, "position");
    glEnableVertexAttribArray(posAttrib);
    glVertexAttribPointer(posAttrib, 2, GL_FLOAT, GL_FALSE, stride, (void*)0);

    GLint texAttrib = glGetAttribLocation(m_program, "texCoord");
    glEnableVertexAttribArray(texAttrib);
    glVertexAttribPointer(texAttrib, 2, GL_FLOAT, GL_FALSE, stride, (void*)(2 * sizeof(float)));

    glBindVertexArray(0);
    return true;
}

void Background::AddLayer(float speed, float tiling, float brightness)
{
    m_layers.push_back({ speed, tiling, brightness });
}

void Background::Render(float time)
{
    // Additive blending: black pixels add nothing, so layers stack
    glEnable(GL_BLEND);
    glBlendFunc(GL_ONE, GL_ONE);

    glUseProgram(m_program);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, m_texture);
    glBindVertexArray(m_vao);

    for (const BackgroundLayer& layer : m_layers)
    {
        // fmod keeps the value small so precision doesn't degrade over time.
        // Negative Y makes the stars move DOWN the screen (vertical shooter).
        float scrollY = -fmodf(time * layer.speed, 1.0f);

        glUniform2f(m_offsetLoc, 0.0f, scrollY);
        glUniform1f(m_tilingLoc, layer.tiling);
        glUniform1f(m_brightnessLoc, layer.brightness);
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, nullptr);
    }

    glBindVertexArray(0);

    // Restore state so the rest of the game isn't affected
    glDisable(GL_BLEND);
}

void Background::Shutdown()
{
    if (m_program) { glDeleteProgram(m_program); m_program = 0; }
    if (m_texture) { glDeleteTextures(1, &m_texture); m_texture = 0; }
    if (m_ebo) { glDeleteBuffers(1, &m_ebo); m_ebo = 0; }
    if (m_vbo) { glDeleteBuffers(1, &m_vbo); m_vbo = 0; }
    if (m_vao) { glDeleteVertexArrays(1, &m_vao); m_vao = 0; }
}