#pragma once
#include <windows.h>
#include <iostream>

namespace commands {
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
