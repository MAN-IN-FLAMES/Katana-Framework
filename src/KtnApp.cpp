// Copyright (c) 2026 MAN IN FLAMES (https://github.com/MAN-IN-FLAMES)
// SPDX-License-Identifier: MIT NON-AI License

#include <Katana/KtnApp.hpp>

#include <SDL3/SDL.h>

#include <glad/glad.h>

using namespace Katana;

struct KtnApp::Impl {
    bool init() {
        SDL_Init(SDL_INIT_VIDEO);

        SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
        SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
        SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);

        return true;
    }

    void shutdown() {
        SDL_Quit();
    }
};

KtnApp::KtnApp()
    : m_pImpl(std::make_unique<Impl>()) {}

KtnApp::~KtnApp() {
    shutdown();
}

bool KtnApp::init() {
    return m_pImpl->init();
}

void KtnApp::shutdown() {}