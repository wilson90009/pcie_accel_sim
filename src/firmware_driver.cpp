#include "firmware_driver.h"

#include <iostream>

#include "command_descriptor.h"
#include "registers.h"

namespace sim {

FirmwareDriver::FirmwareDriver(pcie::RootComplex& root_complex,
                               pcie::PciEndpoint& endpoint,
                               SystemMemory& memory)
    : root_complex_(root_complex), endpoint_(endpoint), memory_(memory) {}

bool FirmwareDriver::vector_add(const std::vector<std::uint32_t>& a,
                                const std::vector<std::uint32_t>& b,
                                std::vector<std::uint32_t>& out) {
    if (a.size() != b.size()) {
        return false;
    }

    const auto byte_count = a.size() * sizeof(std::uint32_t);
    const auto src_a = allocate(byte_count);
    const auto src_b = allocate(byte_count);
    const auto dst = allocate(byte_count);
    const auto command_addr = allocate(sizeof(CommandDescriptor));

    for (std::size_t i = 0; i < a.size(); ++i) {
        const auto offset = static_cast<std::uint64_t>(i) * sizeof(std::uint32_t);
        memory_.write_u32(src_a + offset, a[i]);
        memory_.write_u32(src_b + offset, b[i]);
    }

    const CommandDescriptor command{
        static_cast<std::uint32_t>(Opcode::VectorAdd),
        static_cast<std::uint32_t>(a.size()),
        src_a,
        src_b,
        dst,
    };

    memory_.write_command(command_addr, command);
    write_bar0(static_cast<std::uint32_t>(RegisterOffset::CommandAddrLo),
               static_cast<std::uint32_t>(command_addr & 0xffffffffu));
    write_bar0(static_cast<std::uint32_t>(RegisterOffset::CommandAddrHi),
               static_cast<std::uint32_t>(command_addr >> 32));
    write_bar0(static_cast<std::uint32_t>(RegisterOffset::Control), kControlStart);

    if (!wait_for_completion()) {
        return false;
    }

    out.resize(a.size());
    for (std::size_t i = 0; i < out.size(); ++i) {
        const auto offset = static_cast<std::uint64_t>(i) * sizeof(std::uint32_t);
        out[i] = memory_.read_u32(dst + offset);
    }

    return true;
}

bool FirmwareDriver::submit_bad_opcode_for_test() {
    const auto command_addr = allocate(sizeof(CommandDescriptor));
    const CommandDescriptor command{
        0xdeadbeef,
        1,
        0,
        0,
        0,
    };

    memory_.write_command(command_addr, command);
    write_bar0(static_cast<std::uint32_t>(RegisterOffset::CommandAddrLo),
               static_cast<std::uint32_t>(command_addr & 0xffffffffu));
    write_bar0(static_cast<std::uint32_t>(RegisterOffset::CommandAddrHi),
               static_cast<std::uint32_t>(command_addr >> 32));
    write_bar0(static_cast<std::uint32_t>(RegisterOffset::Control), kControlStart);

    return wait_for_completion();
}

bool FirmwareDriver::wait_for_completion() {
    for (int attempt = 0; attempt < 100; ++attempt) {
        const auto interrupt = read_bar0(static_cast<std::uint32_t>(RegisterOffset::InterruptStatus));
        if ((interrupt & kInterruptComplete) != 0) {
            write_bar0(static_cast<std::uint32_t>(RegisterOffset::InterruptStatus), kInterruptComplete);
            const auto status = read_bar0(static_cast<std::uint32_t>(RegisterOffset::Status));
            return (status & kStatusError) == 0;
        }
    }

    std::cout << "firmware timeout waiting for device completion\n";
    return false;
}

void FirmwareDriver::write_bar0(std::uint32_t offset, std::uint32_t value) {
    root_complex_.mmio_write32(endpoint_.bar0_base() + offset, value);
}

std::uint32_t FirmwareDriver::read_bar0(std::uint32_t offset) const {
    return root_complex_.mmio_read32(endpoint_.bar0_base() + offset);
}

std::uint64_t FirmwareDriver::allocate(std::size_t byte_count) {
    const auto aligned = (byte_count + 7u) & ~static_cast<std::size_t>(7u);
    const auto address = next_alloc_;
    next_alloc_ += aligned;
    return address;
}

} // namespace sim
