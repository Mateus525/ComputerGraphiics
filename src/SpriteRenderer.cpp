#include "SpriteRenderer.h"
#include "Utils.h"

#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

static const char* kSpriteVertexShader = R"glsl(
#version 330 core
in vec2 position;           // unit quad centered on the origin: -0.5 .. 0.5

out vec2 TexCoord;

uniform mat4 projection;    // orthographic: pixels -> clip space
uniform mat4 model;         // this sprite: translation * rotation * scale
uniform vec4 uvRect;        // u, v, width, height (0..1) of the frame in the sheet

void main()
{
    // -0.5..0.5  ->  0..1 inside the frame's UV rectangle
    // (y down in the ortho projection, so the top of the quad is v = 0)
    TexCoord = uvRect.xy + (position + 0.5) * uvRect.zw;

    gl_Position = projection * model * vec4(position, 0.0, 1.0);
}
)glsl";

static const char* kSpriteFragmentShader = R"glsl(
#version 330 core
in vec2 TexCoord;
out vec4 outColor;

uniform sampler2D spriteTexture;

void main()
{
    vec4 color = texture(spriteTexture, TexCoord);

    // Magenta pixels already have alpha 0 (converted when the texture was loaded)
    if (color.a < 0.01)
        discard;

    outColor = color;
}
)glsl";

bool SpriteRenderer::Init(int screenWidth, int screenHeight)
{
    // Orthographic projection in pixels: left, right, bottom, top.
    // Passing screenHeight as "bottom" and 0 as "top" makes y grow downwards,
    // so (0,0) is the top-left corner of the window.
    m_projection = glm::ortho(0.0f, (float)screenWidth,
        (float)screenHeight, 0.0f,
        -1.0f, 1.0f);

    // Unit quad centered on the origin, so rotation happens around the center
    float vertices[] = {
         0.5f, -0.5f,  // top right
         0.5f,  0.5f,  // bottom right
        -0.5f,  0.5f,  // bottom left
        -0.5f, -0.5f   // top left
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

    m_program = CreateShaderProgram(kSpriteVertexShader, kSpriteFragmentShader);
    if (!m_program)
    {
        Shutdown();
        return false;
    }
    glUseProgram(m_program);

    glUniform1i(glGetUniformLocation(m_program, "spriteTexture"), 0);
    m_projectionLoc = glGetUniformLocation(m_program, "projection");
    m_modelLoc = glGetUniformLocation(m_program, "model");
    m_uvRectLoc = glGetUniformLocation(m_program, "uvRect");

    // The projection does not change, so it is sent once
    glUniformMatrix4fv(m_projectionLoc, 1, GL_FALSE, glm::value_ptr(m_projection));

    GLint posAttrib = glGetAttribLocation(m_program, "position");
    glEnableVertexAttribArray(posAttrib);
    glVertexAttribPointer(posAttrib, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), (void*)0);

    glBindVertexArray(0);
    return true;
}

void SpriteRenderer::Begin()
{
    // Standard alpha blending: result = src * alpha + dst * (1 - alpha)
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
}

void SpriteRenderer::Draw(const SpriteTexture& texture, const Transform& transform)
{
    UVRect whole; // default: u=0, v=0, w=1, h=1
    DrawUV(texture.id, transform.GetModelMatrix(), whole);
}

void SpriteRenderer::DrawFrame(const SpriteSheet& sheet, int frame, const Transform& transform)
{
    UVRect uv = sheet.GetFrameUV(frame);
    DrawUV(sheet.GetTexture().id, transform.GetModelMatrix(), uv);
}

void SpriteRenderer::DrawUV(GLuint textureId, const glm::mat4& model, const UVRect& uv)
{
    if (!textureId)
        return;

    glUseProgram(m_program);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, textureId);

    // Each sprite sends its own model matrix
    glUniformMatrix4fv(m_modelLoc, 1, GL_FALSE, glm::value_ptr(model));
    glUniform4f(m_uvRectLoc, uv.u, uv.v, uv.w, uv.h);

    glBindVertexArray(m_vao);
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, nullptr);
    glBindVertexArray(0);
}

void SpriteRenderer::End()
{
    glDisable(GL_BLEND);
}

void SpriteRenderer::Shutdown()
{
    if (m_program) { glDeleteProgram(m_program); m_program = 0; }
    if (m_ebo) { glDeleteBuffers(1, &m_ebo); m_ebo = 0; }
    if (m_vbo) { glDeleteBuffers(1, &m_vbo); m_vbo = 0; }
    if (m_vao) { glDeleteVertexArrays(1, &m_vao); m_vao = 0; }
}