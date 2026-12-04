#include "SpriteTexture.h"

#include <cstdlib>
#include <iostream>
#include "stb_image.h"

SpriteTexture LoadSpriteTexture(const char* filePath,
                                unsigned char keyR,
                                unsigned char keyG,
                                unsigned char keyB,
                                int tolerance)
{
    SpriteTexture result;

    // Sprites are not flipped: row 0 of the image is the TOP of the sprite,
    // so v = 0 is the top edge (convenient for pixel/screen coordinates).
    stbi_set_flip_vertically_on_load(false);

    int width, height, channels;
    // Force 4 channels (RGBA) so BMPs of any bit depth end up in the same layout
    unsigned char* data = stbi_load(filePath, &width, &height, &channels, 4);
    if (!data)
    {
        std::cout << "Failed to load sprite texture '" << filePath << "' "
                  << stbi_failure_reason() << std::endl;
        return result;
    }

    // Colour key -> alpha
    const int pixelCount = width * height;
    for (int i = 0; i < pixelCount; ++i)
    {
        unsigned char* p = data + i * 4;

        bool isKey = std::abs(p[0] - keyR) <= tolerance &&
                     std::abs(p[1] - keyG) <= tolerance && 
                     std::abs(p[2] - keyB) <= tolerance;

        if (isKey)
        {
            // Alpha 0, and clear the colour too so no pink can leak in
            p[0] = p[1] = p[2] = 0;
            p[3] = 0;
        }
        else
        {
            p[3] = 255;
        }
    }

    glGenTextures(1, &result.id);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, result.id);

    // NEAREST + CLAMP: no blending between neighbouring pixels, so no pink
    // fringes at the sprite edges and no bleeding between frames of a sheet.
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA,
                 GL_UNSIGNED_BYTE, data);

    stbi_image_free(data);

    result.width = width;
    result.height = height;
    return result;
}

void DestroySpriteTexture(SpriteTexture& texture)
{
    if (texture.id)
    {
        glDeleteTextures(1, &texture.id);
        texture.id = 0;
    }
}
