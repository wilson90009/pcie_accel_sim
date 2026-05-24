#pragma once

#include <cstddef>
#include <cstdint>
#include <vector>

#include "command_descriptor.h"

namespace sim {

class SystemMemory {
public:
    explicit SystemMemory(std::size_t size_bytes);

    std::size_t size() const;
    bool is_range_valid(std::uint64_t address, std::size_t byte_count) const;

    void write_u32(std::uint64_t address, std::uint32_t value);
    std::uint32_t read_u32(std::uint64_t address) const;

    void write_command(std::uint64_t address, const CommandDescriptor& command);
    CommandDescriptor read_command(std::uint64_t address) const;

private:
    void require_range(std::uint64_t address, std::size_t byte_count) const;

    std::vector<std::uint8_t> data_;
};

} // namespace sim
