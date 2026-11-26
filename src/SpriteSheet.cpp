#include "SpriteSheet.h"

#include <iostream>

bool SpriteSheet::Load(const char* filePath, int columns, int rows, int tolerance)
{
    if (columns < 1 || rows < 1)
    {
        std::cout << "SpriteSheet '" << filePath << "': columns and rows must be >= 1" << std::endl;
        return false;
    }

    m_texture = LoadSpriteTexture(filePath, 255, 0, 255, tolerance);
    if (!m_texture.id)
        return false;

    m_columns = columns;
    m_rows = rows;

    if (m_texture.width % columns != 0 || m_texture.height % rows != 0)
    {
        std::cout << "Warning: sheet '" << filePath << "' (" << m_texture.width << "x"
            << m_texture.height << ") is not evenly divisible by " << columns
            << "x" << rows << " frames. Check the columns/rows values." << std::endl;
    }

    return true;
}

void SpriteSheet::Destroy()
{
    DestroySpriteTexture(m_texture);
}

UVRect SpriteSheet::GetFrameUV(int frame) const
{
    const int count = FrameCount();
    if (frame < 0) frame = 0;
    if (frame >= count) frame = count - 1;

    const int column = frame % m_columns;
    const int row = frame / m_columns;

    // Size of one frame in UV space
    const float frameU = 1.0f / m_columns;
    const float frameV = 1.0f / m_rows;

    // Shrink the rectangle by a tiny fraction of a texel on every side, so
    // floating point error never samples a pixel of the neighbouring frame.
    const float insetU = 0.01f / m_texture.width;
    const float insetV = 0.01f / m_texture.height;

    UVRect rect;
    rect.u = column * frameU + insetU;
    rect.v = row * frameV + insetV;
    rect.w = frameU - 2.0f * insetU;
    rect.h = frameV - 2.0f * insetV;
    return rect;
}