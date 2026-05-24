# PCIe And Register Map

The simulated device is exposed as a PCIe endpoint at bus `0`, device `1`,
function `0`.

## PCIe Config Space

| Offset | Name | Description |
| --- | --- | --- |
| `0x00` | Vendor/Device ID | Vendor `0x1AE0`, device `0x00A1`. |
| `0x04` | Command/Status | Bit 1 enables memory-space access. |
| `0x10` | BAR0 | Base address for device MMIO registers. |
| `0x2C` | Subsystem ID | Toy subsystem identifier. |

During enumeration, the root complex assigns BAR0 and enables memory-space
access before firmware can touch device registers.

## BAR0 Register Map

All offsets are relative to the simulated device BAR.

| Offset | Name | Access | Description |
| --- | --- | --- | --- |
| `0x00` | `CONTROL` | RW | Bit 0 starts command execution when written as 1. |
| `0x04` | `STATUS` | RO | Device state and completion flags. |
| `0x08` | `COMMAND_ADDR_LO` | RW | Low 32 bits of command descriptor address. |
| `0x0C` | `COMMAND_ADDR_HI` | RW | High 32 bits of command descriptor address. |
| `0x10` | `INTERRUPT_STATUS` | RW1C | Bit 0 indicates command completion interrupt. |
| `0x14` | `ERROR_CODE` | RO | Last device error code. |
| `0x18` | `COMMANDS_COMPLETED` | RO | Number of successful commands. |
| `0x1C` | `COMMANDS_FAILED` | RO | Number of failed commands. |

## Command Descriptor

```text
u32 opcode
u32 element_count
u64 src_a_addr
u64 src_b_addr
u64 dst_addr
```

Currently supported opcode:

| Opcode | Operation |
| --- | --- |
| `1` | Vector add |
