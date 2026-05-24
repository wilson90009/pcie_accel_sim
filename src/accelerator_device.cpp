#include "accelerator_device.h"

#include <sstream>

#include "command_descriptor.h"

namespace sim {

AcceleratorDevice::AcceleratorDevice(SystemMemory& memory) : memory_(memory) {
    add_trace("device reset: status=IDLE");
}

void AcceleratorDevice::write_mmio(std::uint32_t offset, std::uint32_t value) {
    switch (static_cast<RegisterOffset>(offset)) {
    case RegisterOffset::Control:
        control_ = value;
        add_trace("mmio write CONTROL=0x" + std::to_string(value));
        if ((value & kControlStart) != 0) {
            start_command();
        }
        break;
    case RegisterOffset::CommandAddrLo:
        command_addr_lo_ = value;
        break;
    case RegisterOffset::CommandAddrHi:
        command_addr_hi_ = value;
        break;
    case RegisterOffset::InterruptStatus:
        interrupt_status_ &= ~value;
        break;
    default:
        add_trace("ignored write to read-only or unknown register");
        break;
    }
}

std::uint32_t AcceleratorDevice::read_mmio(std::uint32_t offset) const {
    switch (static_cast<RegisterOffset>(offset)) {
    case RegisterOffset::Control:
        return control_;
    case RegisterOffset::Status:
        return status_;
    case RegisterOffset::CommandAddrLo:
        return command_addr_lo_;
    case RegisterOffset::CommandAddrHi:
        return command_addr_hi_;
    case RegisterOffset::InterruptStatus:
        return interrupt_status_;
    case RegisterOffset::ErrorCode:
        return static_cast<std::uint32_t>(error_code_);
    case RegisterOffset::CommandsCompleted:
        return commands_completed_;
    case RegisterOffset::CommandsFailed:
        return commands_failed_;
    default:
        return 0;
    }
}

const std::vector<std::string>& AcceleratorDevice::trace() const {
    return trace_;
}

void AcceleratorDevice::start_command() {
    status_ = kStatusBusy;
    error_code_ = ErrorCode::None;
    add_trace("command start");

    const auto address = command_address();
    if (!memory_.is_range_valid(address, sizeof(CommandDescriptor))) {
        fail(ErrorCode::InvalidCommandAddress, "command descriptor address is invalid");
        return;
    }

    const auto command = memory_.read_command(address);
    if (command.opcode != static_cast<std::uint32_t>(Opcode::VectorAdd)) {
        fail(ErrorCode::InvalidOpcode, "unsupported opcode");
        return;
    }

    if (command.element_count > kMaxElements) {
        fail(ErrorCode::TooManyElements, "element count exceeds device limit");
        return;
    }

    execute_vector_add(command);
}

void AcceleratorDevice::execute_vector_add(const CommandDescriptor& command) {
    const std::size_t byte_count = static_cast<std::size_t>(command.element_count) * sizeof(std::uint32_t);
    if (!memory_.is_range_valid(command.src_a_addr, byte_count) ||
        !memory_.is_range_valid(command.src_b_addr, byte_count) ||
        !memory_.is_range_valid(command.dst_addr, byte_count)) {
        fail(ErrorCode::InvalidMemoryRange, "vector buffer address is invalid");
        return;
    }

    for (std::uint32_t i = 0; i < command.element_count; ++i) {
        const auto offset = static_cast<std::uint64_t>(i) * sizeof(std::uint32_t);
        const auto a = memory_.read_u32(command.src_a_addr + offset);
        const auto b = memory_.read_u32(command.src_b_addr + offset);
        memory_.write_u32(command.dst_addr + offset, a + b);
    }

    set_done();
}

void AcceleratorDevice::fail(ErrorCode error, const std::string& reason) {
    status_ = kStatusIdle | kStatusError;
    error_code_ = error;
    interrupt_status_ |= kInterruptComplete;
    ++commands_failed_;
    add_trace("command failed: " + reason);
}

void AcceleratorDevice::set_done() {
    status_ = kStatusIdle | kStatusDone;
    interrupt_status_ |= kInterruptComplete;
    ++commands_completed_;
    add_trace("command complete: interrupt raised");
}

std::uint64_t AcceleratorDevice::command_address() const {
    return (static_cast<std::uint64_t>(command_addr_hi_) << 32) | command_addr_lo_;
}

void AcceleratorDevice::add_trace(const std::string& message) {
    trace_.push_back(message);
}

} // namespace sim
