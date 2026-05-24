#pragma once

#include <cstdint>

namespace sim {

struct CommandDescriptor {
    std::uint32_t opcode;
    std::uint32_t element_count;
    std::uint64_t src_a_addr;
    std::uint64_t src_b_addr;
    std::uint64_t dst_addr;
};

} // namespace sim
