#pragma once

#include <glad/glad.h>

struct SpriteTexture
{
    GLuint id = 0;
    int width = 0;
    int height = 0;
};

// Loads an image (BMP, PNG, JPG...) into an OpenGL texture and converts every
// pixel matching the colour key (default magenta 255,0,255) into a fully
// transparent pixel.
//
// 'tolerance' lets near-magenta pixels count as the key too (0 = exact match).
// Returns a SpriteTexture with id == 0 on failure.
SpriteTexture LoadSpriteTexture(const char* filePath,
                                unsigned char keyR = 255,
                                unsigned char keyG = 0,
                                unsigned char keyB = 255,
                                int tolerance = 0);

void DestroySpriteTexture(SpriteTexture& texture);
