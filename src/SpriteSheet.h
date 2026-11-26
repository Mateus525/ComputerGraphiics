#pragma once

#include "SpriteTexture.h"

// A rectangle inside a texture, in normalized UV coordinates (0..1).
// (u, v) is the top-left corner, (w, h) the size.
struct UVRect
{
    float u = 0.0f;
    float v = 0.0f;
    float w = 1.0f;
    float h = 1.0f;
};

// One texture that contains a grid of equally sized frames.
// Frames are numbered row by row, left to right, starting at 0 in the
// top-left corner:
//
//   0  1  2  3
//   4  5  6  7
//   8  9 10 11
//
// No texture is created per frame: GetFrameUV() just computes where the
// requested frame sits inside the single sheet texture.
class SpriteSheet
{
public:
    // Loads the sheet (magenta -> transparent) and splits it in columns x rows.
    bool Load(const char* filePath, int columns, int rows, int tolerance = 0);
    void Destroy();

    // UV rectangle of a frame. Out-of-range indices are clamped.
    UVRect GetFrameUV(int frame) const;

    int FrameCount() const { return m_columns * m_rows; }
    int Columns() const { return m_columns; }
    int Rows() const { return m_rows; }
    int FrameWidth() const { return m_texture.width / m_columns; }   // pixels
    int FrameHeight() const { return m_texture.height / m_rows; }     // pixels

    const SpriteTexture& GetTexture() const { return m_texture; }

private:
    SpriteTexture m_texture;
    int m_columns = 1;
    int m_rows = 1;
};