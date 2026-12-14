import React, { useState } from "react";
import { findQuanNhan, donViHienTaiCuaQuanNhan, tenDonViDayDu } from "../data/mockRepository.js";

export default function LoginModal({ state, onLogin, onClose, allowCancel = true, sqlStatus, onOpenSqlConfig }) {
  const activeAccounts = state.taiKhoans.filter((tk) => !tk.khoa);
  const [selectedUser, setSelectedUser] = useState(activeAccounts[0]?.tenDangNhap || "tieudoan1");
  const [username, setUsername] = useState(activeAccounts[0]?.tenDangNhap || "tieudoan1");
  const [password, setPassword] = useState("123456");
  const [error, setError] = useState("");
  const [busy, setBusy] = useState(false);

  const handleQuickChange = (e) => {
    setSelectedUser(e.target.value);
    setUsername(e.target.value);
    setError("");
  };

  const handleSubmit = async (e) => {
    e.preventDefault();
    setBusy(true);
    setError("");
    const res = await onLogin(username, password);
    setBusy(false);
    if (!res?.ok) {
      setError(res?.message || "Đăng nhập thất bại.");
    }
  };

  return (
    <div className="modal-backdrop" role="dialog" aria-modal="true">
      <form className="login-window" onSubmit={handleSubmit}>
        <div className="login-strip">
          HỌC VIỆN KTQS - QUẢN LÝ CÔNG TÁC TIỂU ĐOÀN 1
        </div>
        <div className="login-area">
          <div className="login-card">
            <div className="login-heading">Đăng nhập</div>
            {error && <div className="warn-banner">{error}</div>}
            <div className="login-center">
              <img src="/icons/padlock.png" alt="Bảo mật" className="login-padlock" />
              <div className="login-input-box">
                <div className="form-grid" style={{ gridTemplateColumns: "155px 1fr" }}>
                  <label className="form-label">Chọn nhanh tài khoản:</label>
                  <select className="qt-select" value={selectedUser} onChange={handleQuickChange}>
                    {activeAccounts.map((tk) => {
                      const qn = findQuanNhan(state, tk.maQuanNhan);
                      const dvId = qn ? donViHienTaiCuaQuanNhan(state, qn.maQuanNhan) : 0;
                      return (
                        <option key={tk.maTaiKhoan} value={tk.tenDangNhap}>
                          {tk.tenDangNhap} - {qn?.hoTen} ({tenDonViDayDu(state, dvId)})
                        </option>
                      );
                    })}
                  </select>

                  <label className="form-label">Mã người dùng (*):</label>
                  <input
                    type="text"
                    className="qt-input login-user-input"
                    value={username}
                    onChange={(e) => setUsername(e.target.value)}
                  />

                  <label className="form-label">Mật khẩu (*):</label>
                  <input
                    type="password"
                    className="qt-input"
                    value={password}
                    onChange={(e) => setPassword(e.target.value)}
                  />

                  <span />
                  <div style={{ display: "flex", justifyContent: "space-between", alignItems: "center", gap: 6, marginTop: 4 }}>
                    {onOpenSqlConfig ? (
                      <button type="button" className="btn-action" onClick={onOpenSqlConfig}>
                        <img src="/icons/info.png" alt="" className="btn-icon" />
                        <span>Cấu hình SQL</span>
                      </button>
                    ) : <span />}
                    <div style={{ display: "flex", gap: 6 }}>
                      <button type="submit" className="btn-action" disabled={busy} style={{ flexDirection: "row-reverse" }}>
                        <img src="/icons/go.png" alt="" className="btn-icon" />
                        <span>{busy ? "Đang xử lý..." : "Đăng nhập"}</span>
                      </button>
                      {allowCancel && (
                        <button type="button" className="btn-action" onClick={onClose}>
                          Hủy bỏ
                        </button>
                      )}
                    </div>
                  </div>
                </div>
              </div>
            </div>
          </div>
          <div className="login-footer-line">
            {sqlStatus?.connected
              ? `Học viện KTQS  |  SQL Server: ${sqlStatus.config?.endpoint || "QLKeHoachCongTac"}`
              : "Học viện Kỹ thuật Quân sự - Tiểu đoàn 1 (Chế độ cục bộ)"}
          </div>
        </div>
      </form>
    </div>
  );
}
