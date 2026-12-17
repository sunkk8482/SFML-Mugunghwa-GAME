#include "Game.h"

#include <exception>
#include <filesystem>
#include <iostream>
#ifdef _WIN32
#include <windows.h>
#include <vector>
#endif

namespace {
std::filesystem::path executableDirectory(const char* argument) {
#ifdef _WIN32
    std::vector<wchar_t> path(32768);
    const DWORD length = GetModuleFileNameW(nullptr, path.data(), static_cast<DWORD>(path.size()));
    if (length != 0 && length < path.size()) {
        return std::filesystem::path(std::wstring(path.data(), length)).parent_path();
    }
#endif
    return std::filesystem::absolute(argument).parent_path();
}
}

int main(int argc, char* argv[]) {
    try {
        const auto assets = argc > 1 ? std::filesystem::path(argv[1]) : executableDirectory(argv[0]) / "assets";
        Game game(assets.string());
        game.run();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
    return 0;
}
