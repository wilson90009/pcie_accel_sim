#pragma once

#include <cstdint>

namespace sim {

enum class RegisterOffset : std::uint32_t {
    Control = 0x00,
    Status = 0x04,
    CommandAddrLo = 0x08,
    CommandAddrHi = 0x0C,
    InterruptStatus = 0x10,
    ErrorCode = 0x14,
    CommandsCompleted = 0x18,
    CommandsFailed = 0x1C,
};

constexpr std::uint32_t kControlStart = 1u << 0;

constexpr std::uint32_t kStatusIdle = 1u << 0;
constexpr std::uint32_t kStatusBusy = 1u << 1;
constexpr std::uint32_t kStatusDone = 1u << 2;
constexpr std::uint32_t kStatusError = 1u << 3;

constexpr std::uint32_t kInterruptComplete = 1u << 0;

enum class Opcode : std::uint32_t {
    VectorAdd = 1,
};

enum class ErrorCode : std::uint32_t {
    None = 0,
    InvalidCommandAddress = 1,
    InvalidOpcode = 2,
    InvalidMemoryRange = 3,
    TooManyElements = 4,
};

constexpr std::uint32_t kMaxElements = 1024;

} // namespace sim
