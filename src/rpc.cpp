#include "dsrpc/rpc.h"

#ifdef _WIN32

#include <cstring>
#include <vector>

namespace {
    std::string EscapeJsonString(const std::string& input) {
        constexpr char hex[] = "0123456789abcdef";
        std::string out;
        out.reserve(input.size() + 2);
        out.push_back('"');
        for (const unsigned char c : input) {
            switch (c) {
                case '"':  out += "\\\""; break;
                case '\\': out += "\\\\"; break;
                case '\b': out += "\\b";  break;
                case '\f': out += "\\f";  break;
                case '\n': out += "\\n";  break;
                case '\r': out += "\\r";  break;
                case '\t': out += "\\t";  break;
                default:
                    if (c < 0x20) {
                        out += "\\u00";
                        out.push_back(hex[(c >> 4) & 0x0F]);
                        out.push_back(hex[c & 0x0F]);
                    } else {
                        out.push_back(static_cast<char>(c));
                    }
                    break;
            }
        }
        out.push_back('"');
        return out;
    }
}

void Discord::DiscordRPC::SendPacket(const uint32_t opcode, const std::string& payload) const {
    if (pipe == IPC_INVALID_HANDLE_VALUE) return;

    const uint32_t length = static_cast<uint32_t>(payload.length());
    std::vector<char> buffer(8 + length);
    std::memcpy(buffer.data(), &opcode, 4);
    std::memcpy(buffer.data() + 4, &length, 4);
    std::memcpy(buffer.data() + 8, payload.data(), length);
    DWORD bytesWritten = 0;
    WriteFile(pipe, buffer.data(), static_cast<DWORD>(buffer.size()), &bytesWritten, nullptr);
}

Discord::DiscordRPC::DiscordRPC(const std::string& client_id) {
    for (int i = 0; i < 10; ++i) {
        std::string pipe_name = R"(\\?\pipe\discord-ipc-)" + std::to_string(i);
        pipe = CreateFileA(pipe_name.c_str(), IPC_GENERIC_READ | IPC_GENERIC_WRITE, 0, nullptr, IPC_OPEN_EXISTING, 0, nullptr);
        if (pipe != IPC_INVALID_HANDLE_VALUE) {
            break;
        }
    }
    if (pipe == IPC_INVALID_HANDLE_VALUE) {
        return;
    }
    SendPacket(0, R"({"v":1,"client_id":)" + EscapeJsonString(client_id) + "}");
}

bool Discord::DiscordRPC::IsConnected() const {
    return pipe != IPC_INVALID_HANDLE_VALUE;
}

void Discord::DiscordRPC::SetActivity(const std::string& state, const std::string& details) const {
    const std::string payload =
        R"({"cmd":"SET_ACTIVITY","args":{"pid":)" + std::to_string(GetCurrentProcessId()) +
        R"(,"activity":{"state":)" + EscapeJsonString(state) +
        R"(,"details":)" + EscapeJsonString(details) +
        R"(}},"nonce":"1"})";
    SendPacket(1, payload);
}

void Discord::DiscordRPC::SetActivityEmpty() const {
    const std::string payload =
        R"({"cmd":"SET_ACTIVITY","args":{"pid":)" + std::to_string(GetCurrentProcessId()) +
        R"(,"activity":{}},"nonce":"1"})";
    SendPacket(1, payload);
}

Discord::DiscordRPC::~DiscordRPC() {
    if (pipe == IPC_INVALID_HANDLE_VALUE) return;
    CloseHandle(pipe);
}

#else

Discord::DiscordRPC::DiscordRPC(const std::string&) {}

bool Discord::DiscordRPC::IsConnected() const {
    return false;
}

void Discord::DiscordRPC::SetActivity(const std::string&, const std::string&) const {}

void Discord::DiscordRPC::SetActivityEmpty() const {}

Discord::DiscordRPC::~DiscordRPC() = default;

#endif
