#pragma once

#include <cstdint>
#include <string>
#include <vector>

#include "registers.h"
#include "system_memory.h"

namespace sim {

class AcceleratorDevice {
public:
    explicit AcceleratorDevice(SystemMemory& memory);

    void write_mmio(std::uint32_t offset, std::uint32_t value);
    std::uint32_t read_mmio(std::uint32_t offset) const;

    const std::vector<std::string>& trace() const;

private:
    void start_command();
    void execute_vector_add(const CommandDescriptor& command);
    void fail(ErrorCode error, const std::string& reason);
    void set_done();
    std::uint64_t command_address() const;
    void add_trace(const std::string& message);

    SystemMemory& memory_;
    std::uint32_t control_ = 0;
    std::uint32_t status_ = kStatusIdle;
    std::uint32_t command_addr_lo_ = 0;
    std::uint32_t command_addr_hi_ = 0;
    std::uint32_t interrupt_status_ = 0;
    ErrorCode error_code_ = ErrorCode::None;
    std::uint32_t commands_completed_ = 0;
    std::uint32_t commands_failed_ = 0;
    std::vector<std::string> trace_;
};

} // namespace sim
