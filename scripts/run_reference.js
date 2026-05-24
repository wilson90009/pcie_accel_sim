const registers = {
  control: 0,
  status: 1,
  interrupt: 0,
  error: 0,
  completed: 0,
  failed: 0,
};

const trace = ["device reset: status=IDLE"];

function runVectorAdd(a, b) {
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
console.log("Trace");
for (const event of trace) {
  console.log(`  - ${event}`);
}
console.log("");
console.log("PASS: reference simulator run completed");
