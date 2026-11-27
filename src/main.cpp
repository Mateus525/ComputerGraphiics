#include <iostream>
#include <cmath>
#include <SDL3/SDL.h>
#include <glad/glad.h>
#include <glm/glm.hpp>

#include "Background.h"
#include "SpriteSheet.h"
#include "SpriteRenderer.h"
#include "Animation.h"
#include "Transform.h"

const int WINDOW_WIDTH = 960;
const int WINDOW_HEIGHT = 720;
const float PI = 3.14159265f;

void Shutdown(SDL_Window* window)
{
    SDL_DestroyWindow(window);
    SDL_Quit();
}

void Shutdown(SDL_GLContext& context, SDL_Window* window)
{
    SDL_GL_DestroyContext(context);
    SDL_DestroyWindow(window);
    SDL_Quit();
}

int main()
{
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        std::cout << "SDL_Init failed: " << SDL_GetError() << std::endl;
        return -1;
    }

    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_STENCIL_SIZE, 8);

    SDL_Window* window = SDL_CreateWindow("OpenGL", WINDOW_WIDTH, WINDOW_HEIGHT, SDL_WINDOW_OPENGL);
    if (window == nullptr) {
        std::cout << "Failed to create SDL Window: " << SDL_GetError() << std::endl;
        SDL_Quit();
        return -1;
    }

    SDL_GLContext context = SDL_GL_CreateContext(window);
    if (!context) {
        std::cout << "Failed to create OpenGL context: " << SDL_GetError() << std::endl;
        Shutdown(window);
        return -1;
    }

    if (!gladLoadGLLoader((GLADloadproc)SDL_GL_GetProcAddress)) {
        std::cout << "Failed to initialize GLAD" << std::endl;
        Shutdown(context, window);
        return -2;
    }

    // ---- Background ----
    Background background;
    if (!background.Init("assets/background.jpg"))
    {
        Shutdown(context, window);
        return -3;
    }
    background.AddLayer(0.02f, 2.0f, 0.5f);
    background.AddLayer(0.08f, 1.0f, 1.0f);

    // ---- Sprites (orthographic projection in pixels is set up inside Init) ----
    SpriteRenderer sprites;
    if (!sprites.Init(WINDOW_WIDTH, WINDOW_HEIGHT))
    {
        background.Shutdown();
        Shutdown(context, window);
        return -4;
    }

    // Each sheet: file, columns, rows.
    // CHANGE the file names, and check columns/rows against your images.
    SpriteSheet shipSheet, explosionSheet, creatureSheet, orbsSheet, enemySheet;

    bool loaded =
        shipSheet.Load("assets/ship.bmp", 7, 1) &&
        explosionSheet.Load("assets/explosion.bmp", 5, 2) &&
        creatureSheet.Load("assets/creature.bmp", 4, 4) &&
        orbsSheet.Load("assets/orbs.bmp", 8, 1) &&
        enemySheet.Load("assets/enemy.bmp", 4, 6);

    if (!loaded)
    {
        shipSheet.Destroy();
        explosionSheet.Destroy();
        creatureSheet.Destroy();
        orbsSheet.Destroy();
        enemySheet.Destroy();
        sprites.Shutdown();
        background.Shutdown();
        Shutdown(context, window);
        return -5;
    }

    // ---- Animations ----
    Animation shipAnim;      shipAnim.frameCount = shipSheet.FrameCount();            shipAnim.fps = 10.0f;
    Animation explosionAnim; explosionAnim.frameCount = explosionSheet.FrameCount();  explosionAnim.fps = 15.0f;
    explosionAnim.loop = false;
    Animation creatureAnim;  creatureAnim.frameCount = creatureSheet.FrameCount();    creatureAnim.fps = 12.0f;
    Animation orbsAnim;      orbsAnim.frameCount = orbsSheet.FrameCount();            orbsAnim.fps = 12.0f;
    Animation enemyAnim;     enemyAnim.frameCount = enemySheet.FrameCount();          enemyAnim.fps = 12.0f;

    // ---- Transforms: one per sprite (position = CENTER, in pixels) ----
    Transform ship;
    ship.size = glm::vec2(shipSheet.FrameWidth(), shipSheet.FrameHeight()) * 2.0f;

    Transform enemy;
    enemy.position = glm::vec2(200.0f, 120.0f);
    enemy.size = glm::vec2(enemySheet.FrameWidth(), enemySheet.FrameHeight()) * 2.0f;

    Transform creature;
    creature.position = glm::vec2(480.0f, 260.0f);
    creature.size = glm::vec2(creatureSheet.FrameWidth(), creatureSheet.FrameHeight()) * 2.0f;

    Transform explosion;
    explosion.position = glm::vec2(820.0f, 560.0f);
    explosion.size = glm::vec2(explosionSheet.FrameWidth(), explosionSheet.FrameHeight()) * 2.0f;

    Transform orb;   // reused for every projectile
    orb.size = glm::vec2(orbsSheet.FrameWidth(), orbsSheet.FrameHeight()) * 3.0f;

    Uint64 start = SDL_GetTicks();
    Uint64 last = start;

    SDL_Event windowEvent;
    bool running = true;

    while (running) {
        while (SDL_PollEvent(&windowEvent)) {
            if (windowEvent.type == SDL_EVENT_QUIT) {
                running = false;
            }
            if (windowEvent.type == SDL_EVENT_KEY_DOWN && windowEvent.key.key == SDLK_ESCAPE) {
                running = false;
            }
        }

        Uint64 now = SDL_GetTicks();
        float deltaTime = (now - last) / 1000.0f;
        float time = (now - start) / 1000.0f;
        last = now;

        // ---- Update ----
        shipAnim.Update(deltaTime);
        explosionAnim.Update(deltaTime);
        creatureAnim.Update(deltaTime);
        orbsAnim.Update(deltaTime);
        enemyAnim.Update(deltaTime);

        // Restart the explosion each time it finishes, with a new angle
        if (explosionAnim.Finished())
        {
            explosionAnim.Reset();
            explosion.rotation += 1.3f;
        }

        // Ship sways left and right near the bottom (pixel coordinates)
        ship.position = glm::vec2(WINDOW_WIDTH / 2.0f + std::sin(time) * 300.0f,
            WINDOW_HEIGHT - 70.0f);

        // Enemy tilts back and forth
        enemy.rotation = std::sin(time * 2.0f) * 0.4f;

        // Creature turns slowly all the time
        creature.rotation = time * 0.8f;

        // ---- Draw ----
        glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        background.Render(time);

        sprites.Begin();

        sprites.DrawFrame(shipSheet, shipAnim.CurrentFrame(), ship);
        sprites.DrawFrame(enemySheet, enemyAnim.CurrentFrame(), enemy);
        sprites.DrawFrame(creatureSheet, creatureAnim.CurrentFrame(), creature);
        sprites.DrawFrame(explosionSheet, explosionAnim.CurrentFrame(), explosion);

        // Enemy projectiles: a ring of orbs shot outwards from the creature.
        // Every orb SPINS around its own center (rotation) while it travels.
        const int   orbCount = 8;
        const float orbSpeed = 120.0f;                     // pixels per second
        const float distance = std::fmod(time * orbSpeed, 420.0f);

        for (int i = 0; i < orbCount; ++i)
        {
            float angle = i * (2.0f * PI / orbCount);
            glm::vec2 direction(std::cos(angle), std::sin(angle));

            orb.position = creature.position + direction * distance;
            orb.rotation = time * 8.0f + i;                // spin

            sprites.DrawFrame(orbsSheet, orbsAnim.CurrentFrame(), orb);
        }

        sprites.End();

        SDL_GL_SwapWindow(window);
    }

    // ---- Clean up (before destroying the GL context) ----
    shipSheet.Destroy();
    explosionSheet.Destroy();
    creatureSheet.Destroy();
    orbsSheet.Destroy();
    enemySheet.Destroy();
    sprites.Shutdown();
    background.Shutdown();

    Shutdown(context, window);
    return 0;
}