// Works on Windows/Mac/Linux:  node scripts/test-button-press.js [serverUrl] [ambulanceNumber]
// Pretends to be the ESP32 button. Needs Node 18+.
const server = process.argv[2] || "http://localhost:5000";
const amb = process.argv[3] || "AMB-DEMO-01";
(async () => {
  const p = await fetch(server + "/api/device/press", {
    method: "POST", headers: { "Content-Type": "application/json" },
    body: JSON.stringify({ ambulanceNumber: amb })
  });
  console.log("press  ->", p.status, await p.text());
  const s = await fetch(server + "/api/device/status?ambulanceNumber=" + encodeURIComponent(amb));
  console.log("status ->", s.status, JSON.stringify(await s.text()));
})().catch((e) => console.error("FAILED:", e.message));
