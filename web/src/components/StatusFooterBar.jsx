import React from "react";

export default function StatusFooterBar({ accountName, personName }) {
  return (
    <footer className="status-bar">
      <span>© Học viện Kỹ thuật quân sự  |  Tiểu đoàn 1</span>
      <span>{accountName ? `Tài khoản: ${accountName} (${personName})` : ""}</span>
    </footer>
  );
}
