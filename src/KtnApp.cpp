// Copyright (c) 2026 MAN IN FLAMES (https://github.com/MAN-IN-FLAMES)
// SPDX-License-Identifier: MIT NON-AI License

#include <katana/KtnApp.hpp>

#include <SDL3/SDL.h>

using namespace Katana;

struct KtnApp::Impl {
    // nothing so far
};

KtnApp::KtnApp()
    : m_pImpl(std::make_unique<Impl>()) {}

KtnApp::~KtnApp() {}
