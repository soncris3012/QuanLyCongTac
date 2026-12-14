import { createApp } from "./app.js";
import { getStatusSnapshot, tryAutoConnect } from "./db.js";

const PORT = Number(process.env.PORT) || 3001;
const app = createApp();

await tryAutoConnect();
app.listen(PORT, () => {
  const snap = getStatusSnapshot();
  console.log(`[QLYCONGTAC API] Listening on http://127.0.0.1:${PORT} | SQL=${snap.connected ? snap.config.endpoint : "offline"}`);
});
