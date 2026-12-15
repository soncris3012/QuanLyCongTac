import "dotenv/config";
import express from "express";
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

export function createApp() {
  const app = express();

  app.use((req, res, next) => {
    const origin = req.headers.origin;
    res.setHeader("Access-Control-Allow-Origin", origin || "*");
    res.setHeader("Access-Control-Allow-Methods", "GET,POST,OPTIONS");
    res.setHeader("Access-Control-Allow-Headers", "Content-Type, Access-Control-Request-Private-Network");
    if (req.headers["access-control-request-private-network"] === "true") {
      res.setHeader("Access-Control-Allow-Private-Network", "true");
    }
    if (req.method === "OPTIONS") {
      res.status(204).end();
      return;
    }
    next();
  });

  app.use(express.json({ limit: "2mb" }));

  const mergeIncomingConfig = (body = {}) => {
    const existing = loadSqlConfig();
    return {
      ...existing,
      server: body.server ?? existing.server,
      port: Number(body.port || existing.port) || 1433,
      database: body.database ?? existing.database,
      user: body.user ?? existing.user,
      password: body.password === undefined || body.password === "" ? existing.password : body.password,
      trustServerCertificate: body.trustServerCertificate ?? existing.trustServerCertificate,
      autoConnect: body.autoConnect ?? existing.autoConnect,
    };
  };

  app.get("/api/health", (_req, res) => {
    res.json({ ok: true, ...getStatusSnapshot() });
  });

  app.get("/api/sql/status", (_req, res) => {
    res.json(getStatusSnapshot());
  });

  app.post("/api/sql/test", async (req, res) => {
    const cfg = mergeIncomingConfig(req.body);
    const check = await testConnection(cfg);
    res.json(check);
  });

  app.post("/api/sql/config", async (req, res) => {
    try {
      const merged = saveSqlConfig(mergeIncomingConfig(req.body));
      await connectPool(merged, { autoInitIfMissing: Boolean(req.body?.autoInitIfMissing) });
      const pool = getActivePool();
      const state = pool ? await loadFullStore(pool, Number(req.body?.currentTaiKhoanId) || 1) : null;
      res.json({ ok: true, ...getStatusSnapshot(), state });
    } catch (err) {
      res.json({ ok: false, message: formatSqlError(err), ...getStatusSnapshot() });
    }
  });

  app.post("/api/sql/init", async (req, res) => {
    try {
      const cfg = saveSqlConfig(mergeIncomingConfig(req.body));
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

  return app;
}
