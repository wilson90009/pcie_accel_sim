const registers = {
  control: 0,
  status: 1,
  interrupt: 0,
  error: 0,
  completed: 0,
  failed: 0,
};

const trace = ["device reset: status=IDLE"];
const pcieTrace = [];

const pcie = {
  vendorId: 0x1ae0,
  deviceId: 0x00a1,
  command: 0,
  bar0: 0,
};

function enumeratePcie() {
  pcieTrace.push("pcie config read vendor/device: vendor=0x1ae0 device=0x00a1");
  pcie.bar0 = 0x80000000;
  pcieTrace.push("pcie config write BAR0=0x80000000");
  pcie.command |= 1 << 1;
  pcieTrace.push("pcie config write COMMAND.memory_space_enable=1");
}

function pcieMmioWrite32(offset, value, label) {
  if ((pcie.command & (1 << 1)) === 0) {
    throw new Error("PCIe memory space is disabled");
  }
  pcieTrace.push(`pcie mem write32 BAR0+0x${offset.toString(16)} ${label}=0x${value.toString(16)}`);
}

function runVectorAdd(a, b) {
  pcieMmioWrite32(0x08, 0x1000, "COMMAND_ADDR_LO");
  pcieMmioWrite32(0x0c, 0x0, "COMMAND_ADDR_HI");
  pcieMmioWrite32(0x00, 0x1, "CONTROL");
  trace.push("mmio write COMMAND_ADDR_LO=0x1000");
  trace.push("mmio write COMMAND_ADDR_HI=0x0");
  trace.push("mmio write CONTROL=0x1");
  trace.push("command start");

  registers.status = 2;
  const out = a.map((value, index) => value + b[index]);
  registers.status = 1 | 4;
  registers.interrupt = 1;
  registers.completed += 1;

  trace.push("command complete: interrupt raised");
  return out;
}

function runBadOpcode() {
  pcieMmioWrite32(0x00, 0x1, "CONTROL");
  trace.push("mmio write CONTROL=0x1");
  trace.push("command start");
  registers.status = 1 | 8;
  registers.interrupt = 1;
  registers.error = 2;
  registers.failed += 1;
  trace.push("command failed: unsupported opcode");
}

const a = [1, 2, 3, 4, 5, 6, 7, 8];
const b = [10, 20, 30, 40, 50, 60, 70, 80];
enumeratePcie();
const out = runVectorAdd(a, b);
runBadOpcode();

console.log(`src_a: ${a.join(" ")}`);
console.log(`src_b: ${b.join(" ")}`);
console.log(`dst: ${out.join(" ")}`);
console.log("");
console.log("Telemetry");
console.log(`  commands_completed=${registers.completed}`);
console.log(`  commands_failed=${registers.failed}`);
console.log(`  last_error=${registers.error}`);
console.log("");
console.log("PCIe Trace");
for (const event of pcieTrace) {
  console.log(`  - ${event}`);
}
console.log("");
console.log("Device Trace");
for (const event of trace) {
  console.log(`  - ${event}`);
}
console.log("");
console.log("PASS: reference simulator run completed");
