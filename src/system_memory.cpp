#include "system_memory.h"

#include <cstring>
#include <stdexcept>

namespace sim {

SystemMemory::SystemMemory(std::size_t size_bytes) : data_(size_bytes, 0) {}

std::size_t SystemMemory::size() const {
    return data_.size();
}

bool SystemMemory::is_range_valid(std::uint64_t address, std::size_t byte_count) const {
    return address <= data_.size() && byte_count <= data_.size() - static_cast<std::size_t>(address);
}

void SystemMemory::write_u32(std::uint64_t address, std::uint32_t value) {
    require_range(address, sizeof(value));
    std::memcpy(data_.data() + address, &value, sizeof(value));
}

std::uint32_t SystemMemory::read_u32(std::uint64_t address) const {
    require_range(address, sizeof(std::uint32_t));
    std::uint32_t value = 0;
    std::memcpy(&value, data_.data() + address, sizeof(value));
    return value;
}

void SystemMemory::write_command(std::uint64_t address, const CommandDescriptor& command) {
    require_range(address, sizeof(command));
    std::memcpy(data_.data() + address, &command, sizeof(command));
}

CommandDescriptor SystemMemory::read_command(std::uint64_t address) const {
    require_range(address, sizeof(CommandDescriptor));
    CommandDescriptor command{};
    std::memcpy(&command, data_.data() + address, sizeof(command));
    return command;
}

void SystemMemory::require_range(std::uint64_t address, std::size_t byte_count) const {
    if (!is_range_valid(address, byte_count)) {
        throw std::out_of_range("system memory access is out of range");
    }
}

} // namespace sim
