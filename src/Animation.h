#pragma once

// Picks which frame of a SpriteSheet to show, based on elapsed time.
// It does not draw anything: pass CurrentFrame() to SpriteRenderer::DrawFrame.
struct Animation
{
    int   firstFrame = 0;   // first frame index in the sheet
    int   frameCount = 1;   // how many frames the animation has
    float fps        = 10.0f;
    bool  loop       = true;

    float time = 0.0f;      // seconds since the animation started

    void Update(float deltaTime)
    {
        time += deltaTime;

        // Wrap the timer so it never grows without limit
        const float duration = Duration();
        if (loop && duration > 0.0f && time >= duration)
            time -= duration * (int)(time / duration);
    }

    void Reset() { time = 0.0f; }

    float Duration() const { return fps > 0.0f ? frameCount / fps : 0.0f; }

    // True once a non-looping animation has played all its frames
    bool Finished() const { return !loop && time >= Duration(); }

    int CurrentFrame() const
    {
        int step = (int)(time * fps);
        if (step >= frameCount) step = loop ? step % frameCount : frameCount - 1;
        return firstFrame + step;
    }
};
