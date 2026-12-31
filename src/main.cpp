#include <iostream>
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3/SDL_opengl.h>

#include "imgui.h"
#include "imgui_impl_sdl3.h"
#include "imgui_impl_opengl3.h"

static int fail(const char* e) {
    SDL_Log("%s: %s", "SDL_Init", SDL_GetError());
    SDL_Quit();
    return 1;
}

int main(int, char**) {
    if (!SDL_Init(SDL_INIT_VIDEO))
        fail("SDL_Init");

    /* setup */
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);
    SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 24); // needed for 3D

    SDL_Window *window = SDL_CreateWindow("ge", 1280, 720, SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE | SDL_WINDOW_HIGH_PIXEL_DENSITY);
    if (!window)
        fail("SDL_Window");

    SDL_GLContext gl = SDL_GL_CreateContext(window);
    if (!gl)
        return fail("SDL_GL_CreateContext");
    
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGui::StyleColorsDark();
    ImGui_ImplSDL3_InitForOpenGL(window, gl);
    ImGui_ImplOpenGL3_Init("#version 330 core");

    float clear_color[3] = {0.10f, 0.12f, 0.16f};
    Uint64 last_ticks = SDL_GetTicksNS();
    /* create the app window */
    bool running = true;
    while (running) {
        // 1. poll for input
        SDL_Event e;
        while (SDL_PollEvent(&e)) {
            ImGui_ImplSDL3_ProcessEvent(&e);
            if (e.type == SDL_EVENT_QUIT)
                running = false;
            if (e.type == SDL_EVENT_KEY_DOWN && !ImGui::GetIO().WantCaptureKeyboard) {
                if (e.key.key == SDLK_ESCAPE)
                    running = false;
            }
        }
        // 2. update frame
        const Uint64 now = SDL_GetTicksNS();
        const float dt = static_cast<float>(now - last_ticks) / 1.0e9f;
        last_ticks = now;
        //TODO: update dt

        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplSDL3_NewFrame();
        ImGui::NewFrame();

        ImGui::Begin("Debug");
        ImGui::Text("Frame: %.2f ms (%.0f FPS)", dt * 1000.0f, ImGui::GetIO().Framerate);
        ImGui::ColorEdit3("Background", clear_color);
        ImGui::End();

        ImGui::Render();
        // 3. draw world first, then the UI on top
        int width = 0, height = 0;
        SDL_GetWindowSizeInPixels(window, &width, &height);
        glViewport(0, 0, width, height);
        glClearColor(clear_color[0], clear_color[1], clear_color[2], 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        // draw the world (3D)
        
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
        SDL_GL_SwapWindow(window);
    }
    // destroy objects & quit
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplSDL3_Shutdown();
    ImGui::DestroyContext();
    SDL_GL_DestroyContext(gl);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}