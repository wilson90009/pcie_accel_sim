# Register Map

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
