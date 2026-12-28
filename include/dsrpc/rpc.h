#pragma once

#include <cstdint>
#include <string>

namespace Discord {
#ifdef _WIN32
    #ifdef __cplusplus
    extern "C" {
    #endif

    typedef void* HANDLE;
    typedef unsigned long DWORD;
    typedef int BOOL;

    #define IPC_INVALID_HANDLE_VALUE ((HANDLE)(intptr_t)-1)
    #define IPC_GENERIC_READ  0x80000000L
    #define IPC_GENERIC_WRITE 0x40000000L
    #define IPC_OPEN_EXISTING 3

    HANDLE __stdcall CreateFileA(
        const char* lpFileName,
        DWORD dwDesiredAccess,
        DWORD dwShareMode,
        void* lpSecurityAttributes,
        DWORD dwCreationDisposition,
        DWORD dwFlagsAndAttributes,
        HANDLE hTemplateFile
    );
    BOOL __stdcall WriteFile(
        HANDLE hFile,
        const void* lpBuffer,
        DWORD nNumberOfBytesToWrite,
        DWORD* lpNumberOfBytesWritten,
        void* lpOverlapped
    );
    BOOL __stdcall CloseHandle(HANDLE hObject);
    DWORD __stdcall GetCurrentProcessId();

    #ifdef __cplusplus
    }
    #endif
#endif

    class DiscordRPC {
#ifdef _WIN32
        HANDLE pipe = IPC_INVALID_HANDLE_VALUE;
        void SendPacket(uint32_t opcode, const std::string& payload) const;
#endif
    public:
        explicit DiscordRPC(const std::string& client_id);
        [[nodiscard]] bool IsConnected() const;
        void SetActivity(const std::string& state, const std::string& details) const;
        void SetActivityEmpty() const;
        ~DiscordRPC();
    };
}