#pragma once

#include <cstdint>
#include <vector>

#include "accelerator_device.h"
#include "system_memory.h"

namespace sim {

class FirmwareDriver {
public:
    FirmwareDriver(AcceleratorDevice& device, SystemMemory& memory);

    bool vector_add(const std::vector<std::uint32_t>& a,
                    const std::vector<std::uint32_t>& b,
                    std::vector<std::uint32_t>& out);

    bool submit_bad_opcode_for_test();

private:
    bool wait_for_completion();
    std::uint64_t allocate(std::size_t byte_count);

    AcceleratorDevice& device_;
    SystemMemory& memory_;
    std::uint64_t next_alloc_ = 0x1000;
};

} // namespace sim
