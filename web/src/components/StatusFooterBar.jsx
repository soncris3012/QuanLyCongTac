import React from "react";

export default function StatusFooterBar({ accountName, personName, sqlStatus, onOpenSqlConfig }) {
  const endpoint = sqlStatus?.config?.endpoint || "127.0.0.1:1433/QLKeHoachCongTac";
  const sqlBadgeText = sqlStatus?.connected
    ? `SQL Server: ${endpoint}`
    : sqlStatus?.apiAvailable
      ? "Chế độ cục bộ (Cấu hình SQL...)"
      : "Chế độ cục bộ";

  return (
    <footer className="status-bar">
      <span style={{ display: "flex", alignItems: "center", gap: 14 }}>
        <span>© Học viện Kỹ thuật quân sự  |  Tiểu đoàn 1</span>
        {onOpenSqlConfig && (
          <button
            type="button"
            onClick={onOpenSqlConfig}
            style={{
              background: "transparent",
              border: "none",
              color: sqlStatus?.connected ? "#d1fae5" : "#fef3c7",
              fontWeight: 700,
              fontSize: "inherit",
              cursor: "pointer",
              padding: 0,
              textDecoration: "underline",
            }}
            title="Nhấp để cấu hình kết nối SQL Server"
          >
            |  {sqlBadgeText}
          </button>
        )}
      </span>
      <span>{accountName ? `Tài khoản: ${accountName} (${personName})` : ""}</span>
    </footer>
  );
}
