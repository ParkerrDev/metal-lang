// Invoke the pinned module directly, independent of the translator.
const fs = require("node:fs");
const mod = new WebAssembly.Module(fs.readFileSync(process.argv[2]));
const input = fs.readFileSync(0);
for (let at = 0; at < input.length;) {
  const lang = input[at];
  const n = input.readUInt32LE(at+1);
  at += 5;
  const char = (p, size) => Buffer.from(memory.buffer, p, size).toString("utf8");
  const {memory, highlight} = new WebAssembly.Instance(mod, {env: {
    is_id_start: (p, size) => /^\p{ID_Start}/u.test(char(p, size)),
    is_id_continue: (p, size) => /^[\p{ID_Continue}\u200c\u200d]/u.test(char(p, size)),
  }}).exports;
  const mem = Buffer.from(memory.buffer);
  mem[0] = lang;
  mem[1] = 3;
  mem.writeUInt32LE(n, 2);
  input.copy(mem, 65536, at, at+n);
  at += n;
  highlight();
  const out = Buffer.from(memory.buffer);
  const start = out.readUInt32LE(6);
  process.stdout.write(out.subarray(10, 14));
  process.stdout.write(out.subarray(start, start + out.readUInt32LE(10)));
}
