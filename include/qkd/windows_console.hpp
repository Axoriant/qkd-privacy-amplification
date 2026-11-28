#pragma once

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <iostream>
#include <string>
#include <vector>

namespace qkd::cli {
// Both applications use UTF-8 internally, including redirected text and paths.
inline int run_windows(int argc, wchar_t** argv, int (*run)(int, char**)) {
    std::vector<std::string> utf8(argc);
    std::vector<char*> args(argc + 1, nullptr);
    for (int i = 0; i < argc; ++i) {
        int size = WideCharToMultiByte(CP_UTF8, 0, argv[i], -1, nullptr, 0, nullptr, nullptr);
        if (!size) return 1;
        utf8[i].resize(size);
        if (!WideCharToMultiByte(CP_UTF8, 0, argv[i], -1, utf8[i].data(), size, nullptr, nullptr))
            return 1;
        args[i] = utf8[i].data();
    }
    const UINT input_cp = GetConsoleCP();
    const UINT output_cp = GetConsoleOutputCP();
    if (input_cp) SetConsoleCP(CP_UTF8);
    if (output_cp) SetConsoleOutputCP(CP_UTF8);
    const int status = run(argc, args.data());
    std::cout.flush();
    std::cerr.flush();
    if (output_cp) SetConsoleOutputCP(output_cp);
    if (input_cp) SetConsoleCP(input_cp);
    return status;
}
}
#endif
