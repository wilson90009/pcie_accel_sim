#include <iostream>
#include <stdexcept>
#include <vector>

#include "accelerator_device.h"
#include "firmware_driver.h"
#include "pcie.h"
#include "registers.h"
#include "system_memory.h"

namespace {

void require(bool condition, const char* message) {
    if (!condition) {
        throw std::runtime_error(message);
    }
}

void print_vector(const char* name, const std::vector<std::uint32_t>& values) {
    std::cout << name << ": ";
    for (const auto value : values) {
        std::cout << value << ' ';
    }
    std::cout << '\n';
}

} // namespace

int main() {
    try {
        sim::SystemMemory memory(64 * 1024);
        sim::AcceleratorDevice device(memory);
        sim::pcie::PciEndpoint endpoint({0, 1, 0}, device);
        sim::pcie::RootComplex root_complex;
        root_complex.add_endpoint(&endpoint);
        root_complex.enumerate();

        sim::FirmwareDriver firmware(root_complex, endpoint, memory);

        const std::vector<std::uint32_t> a{1, 2, 3, 4, 5, 6, 7, 8};
        const std::vector<std::uint32_t> b{10, 20, 30, 40, 50, 60, 70, 80};
        std::vector<std::uint32_t> out;

        const auto ok = firmware.vector_add(a, b, out);
        require(ok, "vector_add command failed unexpectedly");
        require(out == std::vector<std::uint32_t>({11, 22, 33, 44, 55, 66, 77, 88}),
                "vector_add output mismatch");

        print_vector("src_a", a);
        print_vector("src_b", b);
        print_vector("dst", out);

        const auto bad_opcode_ok = firmware.submit_bad_opcode_for_test();
        require(!bad_opcode_ok, "bad opcode command should fail");
        require(device.read_mmio(static_cast<std::uint32_t>(sim::RegisterOffset::ErrorCode)) ==
                    static_cast<std::uint32_t>(sim::ErrorCode::InvalidOpcode),
                "bad opcode did not report InvalidOpcode");

        std::cout << "\nTelemetry\n";
        std::cout << "  commands_completed="
                  << device.read_mmio(static_cast<std::uint32_t>(sim::RegisterOffset::CommandsCompleted))
                  << '\n';
        std::cout << "  commands_failed="
                  << device.read_mmio(static_cast<std::uint32_t>(sim::RegisterOffset::CommandsFailed))
                  << '\n';
        std::cout << "  last_error="
                  << device.read_mmio(static_cast<std::uint32_t>(sim::RegisterOffset::ErrorCode))
                  << '\n';

        std::cout << "\nTrace\n";
        for (const auto& event : root_complex.trace()) {
            std::cout << "  - " << event << '\n';
        }
        for (const auto& event : device.trace()) {
            std::cout << "  - " << event << '\n';
        }

        std::cout << "\nPASS: simulator tests completed\n";
        return 0;
    } catch (const std::exception& error) {
        std::cerr << "FAIL: " << error.what() << '\n';
        return 1;
    }
}
