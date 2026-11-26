#pragma once

#include <glad/glad.h>

GLuint CreateShaderProgram(const char* vertexShaderSource, const char* fragmentShaderSource);
GLuint GenerateTexture(GLuint textureSlot, const char* filePath, bool flip);
