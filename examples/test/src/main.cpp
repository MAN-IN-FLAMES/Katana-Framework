// Copyright (c) 2026 MAN IN FLAMES (https://github.com/MAN-IN-FLAMES)
// SPDX-License-Identifier: MIT NON-AI License

#ifndef _WIN32

int main() {
    return 0;
}

#else
    #include <Windows.h>

int WINAPI wWinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, PWSTR pCmdLine, int nCmdShow) {
    return 0;
}

#endif
