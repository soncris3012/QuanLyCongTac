import "dotenv/config";
import express from "express";
import cors from "cors";
import {
  connectPool,
  disconnectPool,
  formatSqlError,
  getActivePool,
  getStatusSnapshot,
  initializeDatabase,
  loadSqlConfig,
  saveSqlConfig,
  testConnection,
  tryAutoConnect,
} from "./db.js";
import { loadFullStore } from "./storeLoader.js";
import { executeSqlAction } from "./actionsRouter.js";

const app = express();
const PORT = Number(process.env.PORT) || 3001;

app.use(cors());
app.use(express.json({ limit: "2mb" }));

app.get("/api/health", (_req, res) => {
  res.json({ ok: true, ...getStatusSnapshot() });
});

app.get("/api/sql/status", (_req, res) => {
  res.json(getStatusSnapshot());
});

app.post("/api/sql/test", async (req, res) => {
  const existing = loadSqlConfig();
  const body = req.body || {};
  const cfg = {
    ...existing,
    ...body,
    port: Number(body.port || existing.port) || 1433,
    password: body.password === undefined || body.password === "" ? existing.password : body.password,
  };
  const check = await testConnection(cfg);
  res.json(check);
});

app.post("/api/sql/config", async (req, res) => {
  try {
    const existing = loadSqlConfig();
    const body = req.body || {};
    const merged = saveSqlConfig({
      ...existing,
      ...body,
      port: Number(body.port || existing.port) || 1433,
      password: body.password === undefined || body.password === "" ? existing.password : body.password,
    });

    await connectPool(merged, { autoInitIfMissing: Boolean(body.autoInitIfMissing) });
    const pool = getActivePool();
    const state = pool ? await loadFullStore(pool, Number(body.currentTaiKhoanId) || 1) : null;
    res.json({ ok: true, ...getStatusSnapshot(), state });
  } catch (err) {
    res.json({ ok: false, message: formatSqlError(err), ...getStatusSnapshot() });
  }
});

app.post("/api/sql/init", async (req, res) => {
  try {
    const existing = loadSqlConfig();
    const body = req.body || {};
    const cfg = saveSqlConfig({
      ...existing,
      ...body,
      port: Number(body.port || existing.port) || 1433,
      password: body.password === undefined || body.password === "" ? existing.password : body.password,
    });

    const initMessage = await initializeDatabase(cfg);
    await connectPool(cfg, { autoInitIfMissing: false });
    const pool = getActivePool();
    const state = await loadFullStore(pool, 1);
    res.json({ ok: true, message: initMessage, ...getStatusSnapshot(), state });
  } catch (err) {
    res.json({ ok: false, message: formatSqlError(err), ...getStatusSnapshot() });
  }
});

app.post("/api/sql/disconnect", async (_req, res) => {
  const existing = loadSqlConfig();
  saveSqlConfig({ ...existing, autoConnect: false });
  await disconnectPool();
  res.json({ ok: true, ...getStatusSnapshot() });
});

app.get("/api/store", async (req, res) => {
  let pool = getActivePool();
  if (!pool) {
    await tryAutoConnect();
    pool = getActivePool();
  }
  if (!pool) {
    res.json({ connected: false, ...getStatusSnapshot(), state: null });
    return;
  }
  try {
    const tkId = Number(req.query.currentTaiKhoanId) || 1;
    const state = await loadFullStore(pool, tkId);
    res.json({ connected: true, ...getStatusSnapshot(), state });
  } catch (err) {
    res.json({ connected: false, message: formatSqlError(err), state: null });
  }
});

app.post("/api/reset", async (_req, res) => {
  const pool = getActivePool();
  if (!pool) {
    res.status(400).json({ ok: false, message: "Chưa kết nối SQL Server." });
    return;
  }
  try {
    const cfg = loadSqlConfig();
    const msg = await initializeDatabase(cfg);
    await connectPool(cfg, { autoInitIfMissing: false });
    const nextPool = getActivePool();
    const state = await loadFullStore(nextPool, 1);
    res.json({ ok: true, message: msg, state });
  } catch (err) {
    res.json({ ok: false, message: formatSqlError(err) });
  }
});

app.post("/api/action", async (req, res) => {
  const pool = getActivePool();
  if (!pool) {
    res.status(503).json({
      ok: false,
      requiresSoftConflictConfirm: false,
      message: "Backend chưa kết nối SQL Server.",
      createdId: 0,
    });
    return;
  }
  const { action, args = [], currentTaiKhoanId = 1, systemDate = "2026-12-10" } = req.body || {};
  const result = await executeSqlAction(pool, action, args, currentTaiKhoanId, systemDate);
  res.json(result);
});

await tryAutoConnect();
app.listen(PORT, () => {
  const snap = getStatusSnapshot();
  console.log(`[QLYCONGTAC API] Listening on http://127.0.0.1:${PORT} | SQL=${snap.connected ? snap.config.endpoint : "offline"}`);
});
