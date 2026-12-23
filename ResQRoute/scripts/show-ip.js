// npm run ip  -> shows this PC's WiFi/LAN address (use it as SERVER_HOST in the ESP32 code)
const nets = Object.entries(require("node:os").networkInterfaces());
for (const [name, list] of nets)
  for (const i of list) if (i.family === "IPv4" && !i.internal) console.log(`${name}: ${i.address}`);
