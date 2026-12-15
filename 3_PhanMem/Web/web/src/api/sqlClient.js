const API_BASE_STORAGE_KEY = "qlycongtac_api_base_v1";
const ENV_API_BASE = (import.meta.env.VITE_API_BASE || "").replace(/\/+$/, "");

let resolvedAutoBase = null;

export function getSavedApiBase() {
  try {
    const saved = localStorage.getItem(API_BASE_STORAGE_KEY);
    if (saved != null) return saved.trim().replace(/\/+$/, "");
  } catch {
    // ignore storage errors
  }
  return ENV_API_BASE;
}

export function setSavedApiBase(base) {
  const normalized = String(base || "").trim().replace(/\/+$/, "");
  resolvedAutoBase = normalized || null;
  try {
    if (normalized) localStorage.setItem(API_BASE_STORAGE_KEY, normalized);
    else localStorage.removeItem(API_BASE_STORAGE_KEY);
  } catch {
    // ignore storage errors
  }
  return normalized;
}

export function getEffectiveApiBase() {
  const saved = getSavedApiBase();
  if (saved) return saved;
  return resolvedAutoBase ?? "";
}

async function rawFetchJson(baseUrl, path, options = {}, timeoutMs = 8000) {
  const controller = new AbortController();
  const timer = setTimeout(() => controller.abort(), timeoutMs);
  try {
    const res = await fetch(`${baseUrl}${path}`, {
      headers: { "Content-Type": "application/json", ...(options.headers || {}) },
      signal: controller.signal,
      ...options,
    });
    const ct = res.headers.get("content-type") || "";
    if (!ct.toLowerCase().includes("application/json")) {
      return { apiAvailable: false, ok: false, status: res.status, message: "Phản hồi không phải JSON API." };
    }
    const data = await res.json();
    return { apiAvailable: true, status: res.status, ...data };
  } catch {
    return {
      apiAvailable: false,
      connected: false,
      ok: false,
      message: baseUrl
        ? `Không kết nối được tới API (${baseUrl}).`
        : "Không kết nối được tới máy chủ API cục bộ (cổng 3001).",
    };
  } finally {
    clearTimeout(timer);
  }
}

export async function probeBestApiBase(force = false) {
  const explicit = getSavedApiBase();
  if (explicit) {
    resolvedAutoBase = explicit;
    return explicit;
  }
  if (!force && resolvedAutoBase !== null) {
    return resolvedAutoBase;
  }

  const sameOrigin = await rawFetchJson("", "/api/health", {}, 1500);
  if (sameOrigin.apiAvailable && sameOrigin.runtime !== "vercel") {
    resolvedAutoBase = "";
    return "";
  }
  if (sameOrigin.apiAvailable && sameOrigin.connected) {
    resolvedAutoBase = "";
    return "";
  }

  for (const candidate of ["http://127.0.0.1:3001", "http://localhost:3001"]) {
    const probe = await rawFetchJson(candidate, "/api/health", {}, 1200);
    if (probe.apiAvailable) {
      resolvedAutoBase = candidate;
      return candidate;
    }
  }

  resolvedAutoBase = sameOrigin.apiAvailable ? "" : "";
  return resolvedAutoBase;
}

async function requestJson(url, options = {}, overrideBase = null) {
  const base = overrideBase !== null ? String(overrideBase).trim().replace(/\/+$/, "") : await probeBestApiBase();
  const res = await rawFetchJson(base, url, options, options.timeoutMs || 15000);
  return { ...res, apiBase: base };
}

export async function fetchSqlStatus(forceProbe = false) {
  const base = await probeBestApiBase(forceProbe);
  const res = await rawFetchJson(base, "/api/sql/status", {}, 3000);
  return { ...res, apiBase: base };
}

export async function fetchSqlStore(currentTaiKhoanId = 1, forceProbe = false) {
  const base = await probeBestApiBase(forceProbe);
  const res = await rawFetchJson(base, `/api/store?currentTaiKhoanId=${encodeURIComponent(currentTaiKhoanId)}`, {}, 8000);
  return { ...res, apiBase: base };
}

export async function testSqlConnection(config, overrideBase = null) {
  return requestJson("/api/sql/test", {
    method: "POST",
    body: JSON.stringify(config),
    timeoutMs: 10000,
  }, overrideBase);
}

export async function saveAndConnectSql(config, overrideBase = null) {
  return requestJson("/api/sql/config", {
    method: "POST",
    body: JSON.stringify(config),
    timeoutMs: 60000,
  }, overrideBase);
}

export async function initSqlDatabase(config, overrideBase = null) {
  return requestJson("/api/sql/init", {
    method: "POST",
    body: JSON.stringify(config),
    timeoutMs: 120000,
  }, overrideBase);
}

export async function disconnectSql(overrideBase = null) {
  return requestJson("/api/sql/disconnect", { method: "POST" }, overrideBase);
}

export async function resetSqlDatabase(overrideBase = null) {
  return requestJson("/api/reset", { method: "POST", timeoutMs: 120000 }, overrideBase);
}

export async function runSqlAction(action, args, currentTaiKhoanId, systemDate) {
  return requestJson("/api/action", {
    method: "POST",
    body: JSON.stringify({ action, args, currentTaiKhoanId, systemDate }),
    timeoutMs: 30000,
  });
}
