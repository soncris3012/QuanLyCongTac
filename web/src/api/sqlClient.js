const API_BASE = import.meta.env.VITE_API_BASE || "";

async function requestJson(url, options = {}) {
  try {
    const res = await fetch(`${API_BASE}${url}`, {
      headers: { "Content-Type": "application/json", ...(options.headers || {}) },
      ...options,
    });
    const text = await res.text();
    let data = {};
    try {
      data = text ? JSON.parse(text) : {};
    } catch {
      return { apiAvailable: false, ok: false, message: "Phản hồi API không hợp lệ." };
    }
    return { apiAvailable: true, status: res.status, ...data };
  } catch {
    return {
      apiAvailable: false,
      connected: false,
      ok: false,
      message: "Không kết nối được tới máy chủ API cục bộ (cổng 3001).",
    };
  }
}

export async function fetchSqlStatus() {
  return requestJson("/api/sql/status");
}

export async function fetchSqlStore(currentTaiKhoanId = 1) {
  return requestJson(`/api/store?currentTaiKhoanId=${encodeURIComponent(currentTaiKhoanId)}`);
}

export async function testSqlConnection(config) {
  return requestJson("/api/sql/test", {
    method: "POST",
    body: JSON.stringify(config),
  });
}

export async function saveAndConnectSql(config) {
  return requestJson("/api/sql/config", {
    method: "POST",
    body: JSON.stringify(config),
  });
}

export async function initSqlDatabase(config) {
  return requestJson("/api/sql/init", {
    method: "POST",
    body: JSON.stringify(config),
  });
}

export async function disconnectSql() {
  return requestJson("/api/sql/disconnect", { method: "POST" });
}

export async function resetSqlDatabase() {
  return requestJson("/api/reset", { method: "POST" });
}

export async function runSqlAction(action, args, currentTaiKhoanId, systemDate) {
  return requestJson("/api/action", {
    method: "POST",
    body: JSON.stringify({ action, args, currentTaiKhoanId, systemDate }),
  });
}
