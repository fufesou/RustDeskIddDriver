#pragma once
#include <windows.h>
#include <filesystem>
#include <iostream>
#include <system_error>

namespace commands {
inline void PrintProfilePath(const std::filesystem::path& path) {
    const HANDLE output = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode{};
    if (GetConsoleMode(output, &mode)) {
        const auto line = L"Display profile: " + path.native() + L"\r\n";
        std::cout.flush();
        DWORD written{};
        if (!WriteConsoleW(output, line.data(), static_cast<DWORD>(line.size()), &written, nullptr))
            throw std::system_error(GetLastError(), std::system_category(), "Write display profile path");
        if (written != line.size()) throw std::runtime_error("Incomplete display profile path output");
    } else {
        const auto utf8 = path.u8string();
        std::cout << "Display profile: " << reinterpret_cast<const char*>(utf8.c_str()) << '\n';
    }
}

struct IoBuffer {
    void* data;
    DWORD bytes;
};

struct DriverRequest {
    DWORD code;
    IoBuffer input;
    const wchar_t* adapterId = nullptr;
    IoBuffer sdrInput{};

    template<class Submit> DWORD Send(Submit submit) const {
        const DWORD error = submit(input);
        if (error != ERROR_NOT_SUPPORTED || !sdrInput.bytes) return error;
        std::cerr << "hdr=auto: HDR profile request returned Win32 " << error << ". Retrying in SDR.\n";
        return submit(sdrInput);
    }
};

DWORD Control(const DriverRequest& request, IoBuffer output = {});
UINT Index(const wchar_t* text);
void GpuCommand(int argc, wchar_t** argv, const wchar_t* adapter);
void OutputCommand(int argc, wchar_t** argv, const wchar_t* adapter);
} // namespace commands
