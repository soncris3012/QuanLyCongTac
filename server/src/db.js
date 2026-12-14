import fs from "node:fs";
import path from "node:path";
import { fileURLToPath } from "node:url";
import sql from "mssql";

const __filename = fileURLToPath(import.meta.url);
const __dirname = path.dirname(__filename);
const SERVER_ROOT = path.resolve(__dirname, "..");
const REPO_ROOT = path.resolve(SERVER_ROOT, "..");
const IS_VERCEL = Boolean(process.env.VERCEL);
const CONFIG_PATH = IS_VERCEL ? "/tmp/qlycongtac_sqlconfig.json" : path.join(SERVER_ROOT, "sqlconfig.json");

function isLoopbackHost(host) {
  const h = String(host || "").trim().toLowerCase();
  return h === "127.0.0.1" || h === "localhost" || h === "::1" || h === "(local)";
}

let activePool = null;
let sqlEnabled = false;
let lastStatusMessage = "Chưa kết nối SQL Server (chế độ cục bộ).";

export function loadSqlConfig() {
  const cfg = {
    server: "127.0.0.1",
    port: 1433,
    database: "QLKeHoachCongTac",
    user: "sa",
    password: "",
    trustServerCertificate: true,
    autoConnect: true,
  };

  if (fs.existsSync(CONFIG_PATH)) {
    try {
      const raw = JSON.parse(fs.readFileSync(CONFIG_PATH, "utf8"));
      Object.assign(cfg, raw);
    } catch {
      // Keep default config if file is malformed
    }
  }

  if (process.env.MSSQL_HOST) cfg.server = process.env.MSSQL_HOST.trim();
  if (process.env.MSSQL_PORT) cfg.port = Number(process.env.MSSQL_PORT) || 1433;
  if (process.env.MSSQL_DATABASE) cfg.database = process.env.MSSQL_DATABASE.trim();
  if (process.env.MSSQL_USER) cfg.user = process.env.MSSQL_USER.trim();
  const envPass = process.env.MSSQL_SA_PASSWORD || process.env.MSSQL_PASSWORD || process.env.SQL_PASSWORD;
  if (envPass) cfg.password = envPass;
  if (process.env.MSSQL_TRUST_CERT === "false") cfg.trustServerCertificate = false;

  return cfg;
}

export function saveSqlConfig(cfg) {
  const toSave = {
    server: String(cfg.server || "127.0.0.1").trim(),
    port: Number(cfg.port) || 1433,
    database: String(cfg.database || "QLKeHoachCongTac").trim(),
    user: String(cfg.user || "sa").trim(),
    password: String(cfg.password ?? ""),
    trustServerCertificate: cfg.trustServerCertificate !== false,
    autoConnect: cfg.autoConnect !== false,
  };
  fs.writeFileSync(CONFIG_PATH, JSON.stringify(toSave, null, 2), "utf8");
  return toSave;
}

export function maskConfig(cfg) {
  return {
    server: cfg.server,
    port: cfg.port,
    database: cfg.database,
    user: cfg.user,
    hasPassword: Boolean(cfg.password),
    trustServerCertificate: cfg.trustServerCertificate,
    autoConnect: cfg.autoConnect,
    endpoint: `${cfg.server}:${cfg.port}/${cfg.database}`,
  };
}

export function buildMssqlConfig(cfg, { master = false, connectTimeout = 6000, requestTimeout = 30000 } = {}) {
  return {
    server: cfg.server || "127.0.0.1",
    port: Number(cfg.port) || 1433,
    database: master ? "master" : cfg.database || "QLKeHoachCongTac",
    user: cfg.user || "sa",
    password: cfg.password ?? "",
    connectionTimeout: connectTimeout,
    requestTimeout,
    options: {
      encrypt: false,
      trustServerCertificate: cfg.trustServerCertificate !== false,
      enableArithAbort: true,
      useUTC: true,
    },
    pool: {
      max: 10,
      min: 0,
      idleTimeoutMillis: 30000,
    },
  };
}

export function formatSqlError(err) {
  const num = err?.number || err?.originalError?.info?.number || err?.precedingErrors?.[0]?.number;
  const rawMsg = err?.originalError?.info?.message || err?.precedingErrors?.[0]?.message || err?.message || "Lỗi SQL Server.";
  if (num && num >= 50000) return rawMsg;
  if (num === 2627 || num === 2601) return `Dữ liệu bị trùng khóa duy nhất (${rawMsg}).`;
  if (num === 547) return `Vi phạm ràng buộc khóa ngoại hoặc giá trị hợp lệ (${rawMsg}).`;
  if (num === 18456) return "Sai tài khoản hoặc mật khẩu đăng nhập SQL Server.";
  if (num === 4060) return "Không mở được cơ sở dữ liệu đã cấu hình.";
  if (err?.code === "ESOCKET" || err?.code === "ECONNREFUSED" || num === 40) {
    return "Không kết nối được tới SQL Server (127.0.0.1:1433). Hãy kiểm tra Docker container sql22.";
  }
  return rawMsg;
}

export function getSqlErrorNumber(err) {
  return err?.number || err?.originalError?.info?.number || err?.precedingErrors?.[0]?.number || 0;
}

export async function testConnection(cfg) {
  if (IS_VERCEL && isLoopbackHost(cfg.server)) {
    return {
      serverReachable: false,
      hasDatabase: false,
      hasSchema: false,
      accountCount: 0,
      message: "Máy chủ Vercel trên Internet không truy cập được 127.0.0.1 trên máy bạn. Hãy chạy 'npm run server' (cổng 3001) trên máy hoặc nhập địa chỉ SQL Server công khai.",
    };
  }
  let masterPool = null;
  let dbPool = null;
  try {
    masterPool = await new sql.ConnectionPool(buildMssqlConfig(cfg, { master: true, connectTimeout: 4000 })).connect();
    const dbCheck = await masterPool.request()
      .input("db", sql.NVarChar(128), cfg.database)
      .query("SELECT DB_ID(@db) AS DbId");
    const hasDatabase = dbCheck.recordset[0]?.DbId != null;
    if (!hasDatabase) {
      return {
        serverReachable: true,
        hasDatabase: false,
        hasSchema: false,
        accountCount: 0,
        message: `Đã kết nối SQL Server ${cfg.server}:${cfg.port}, nhưng CSDL '${cfg.database}' chưa được khởi tạo.`,
      };
    }

    dbPool = await new sql.ConnectionPool(buildMssqlConfig(cfg, { master: false, connectTimeout: 4000 })).connect();
    const schemaCheck = await dbPool.request().query(
      "SELECT CASE WHEN OBJECT_ID('dbo.DonVi', 'U') IS NOT NULL AND OBJECT_ID('dbo.spTrinhHoSo', 'P') IS NOT NULL THEN 1 ELSE 0 END AS Ready"
    );
    const hasSchema = schemaCheck.recordset[0]?.Ready === 1;
    if (!hasSchema) {
      return {
        serverReachable: true,
        hasDatabase: true,
        hasSchema: false,
        accountCount: 0,
        message: `CSDL '${cfg.database}' đã tồn tại nhưng chưa có đầy đủ bảng/thủ tục nghiệp vụ.`,
      };
    }

    const countRes = await dbPool.request().query("SELECT COUNT(*) AS Cnt FROM dbo.TaiKhoan");
    const accountCount = countRes.recordset[0]?.Cnt || 0;
    return {
      serverReachable: true,
      hasDatabase: true,
      hasSchema: true,
      accountCount,
      message: accountCount > 0
        ? `Kết nối SQL Server thành công (${cfg.server}:${cfg.port}/${cfg.database}, ${accountCount} tài khoản).`
        : `Đã có lược đồ '${cfg.database}', cần nạp dữ liệu tài khoản mẫu (SeedWorkflow.sql).`,
    };
  } catch (err) {
    return {
      serverReachable: false,
      hasDatabase: false,
      hasSchema: false,
      accountCount: 0,
      message: formatSqlError(err),
    };
  } finally {
    await dbPool?.close().catch(() => {});
    await masterPool?.close().catch(() => {});
  }
}

function splitBatches(script) {
  return script
    .split(/^\s*GO(?:\s+\d+)?\s*(?:--.*)?$/gim)
    .map((b) => b.trim())
    .filter((b) => b.length > 0);
}

function rewriteDatabaseName(script, targetDb) {
  if (!targetDb || targetDb === "QLKeHoachCongTac") return script;
  const safeBracket = targetDb.replaceAll("]", "]]");
  const safeString = targetDb.replaceAll("'", "''");
  return script
    .replaceAll("[QLKeHoachCongTac]", `[${safeBracket}]`)
    .replaceAll("N'QLKeHoachCongTac'", `N'${safeString}'`);
}

export async function initializeDatabase(cfg) {
  const schemaPath = path.join(REPO_ROOT, "Database", "DB_QLYCONGTAC.sql");
  const seedPath = path.join(REPO_ROOT, "Database", "SeedWorkflow.sql");
  const targetDb = String(cfg.database || "QLKeHoachCongTac").trim();

  if (!fs.existsSync(schemaPath) || !fs.existsSync(seedPath)) {
    throw new Error("Không tìm thấy Database/DB_QLYCONGTAC.sql hoặc SeedWorkflow.sql.");
  }

  await disconnectPool();

  const schemaSql = rewriteDatabaseName(fs.readFileSync(schemaPath, "utf8"), targetDb);
  const seedSql = rewriteDatabaseName(fs.readFileSync(seedPath, "utf8"), targetDb);

  const masterPool = await new sql.ConnectionPool(
    buildMssqlConfig(cfg, { master: true, connectTimeout: 8000, requestTimeout: 120000 })
  ).connect();
  try {
    for (const batch of splitBatches(schemaSql)) {
      await masterPool.request().batch(batch);
    }
  } finally {
    await masterPool.close().catch(() => {});
  }

  const dbPool = await new sql.ConnectionPool(
    buildMssqlConfig(cfg, { master: false, connectTimeout: 8000, requestTimeout: 120000 })
  ).connect();
  try {
    for (const batch of splitBatches(seedSql)) {
      await dbPool.request().batch(batch);
    }
  } finally {
    await dbPool.close().catch(() => {});
  }

  return `Đã khởi tạo CSDL '${targetDb}' và nạp dữ liệu mẫu thành công.`;
}

export async function connectPool(cfgOverride = null, { autoInitIfMissing = false } = {}) {
  const cfg = cfgOverride || loadSqlConfig();
  const check = await testConnection(cfg);
  if (!check.serverReachable) {
    sqlEnabled = false;
    lastStatusMessage = check.message;
    throw new Error(check.message);
  }

  if (!check.hasDatabase || !check.hasSchema || check.accountCount === 0) {
    if (!autoInitIfMissing) {
      sqlEnabled = false;
      lastStatusMessage = check.message;
      throw new Error(check.message);
    }
    await initializeDatabase(cfg);
  }

  await disconnectPool();
  activePool = await new sql.ConnectionPool(buildMssqlConfig(cfg)).connect();
  sqlEnabled = true;
  lastStatusMessage = `SQL Server: ${cfg.server}:${cfg.port}/${cfg.database}`;
  return activePool;
}

export async function disconnectPool() {
  if (activePool) {
    const closing = activePool;
    activePool = null;
    await closing.close().catch(() => {});
  }
  sqlEnabled = false;
}

export function getActivePool() {
  return sqlEnabled && activePool?.connected ? activePool : null;
}

export function getStatusSnapshot() {
  const cfg = loadSqlConfig();
  return {
    connected: Boolean(getActivePool()),
    runtime: IS_VERCEL ? "vercel" : "local",
    message: lastStatusMessage,
    config: maskConfig(cfg),
  };
}

export async function tryAutoConnect() {
  const cfg = loadSqlConfig();
  if (!cfg.autoConnect || (IS_VERCEL && isLoopbackHost(cfg.server))) {
    lastStatusMessage = cfg.autoConnect
      ? "Cần cầu nối SQL cục bộ (http://127.0.0.1:3001) hoặc SQL Server công khai."
      : "Chế độ cục bộ (tắt tự động kết nối SQL).";
    return false;
  }
  try {
    await connectPool(cfg, { autoInitIfMissing: true });
    return true;
  } catch (err) {
    lastStatusMessage = err?.message || "Chưa kết nối SQL Server.";
    return false;
  }
}

export { sql };
