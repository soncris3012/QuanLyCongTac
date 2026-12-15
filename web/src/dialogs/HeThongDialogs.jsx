import React, { useMemo, useState } from "react";
import { ModalDialog } from "../components/ModalDialog.jsx";
import ActionButton from "../components/ActionButton.jsx";
import { buildDonViOptions, donViHienTaiCuaQuanNhan, tenDonViDayDu } from "../data/mockRepository.js";
import {
  disconnectSql,
  getEffectiveApiBase,
  getSavedApiBase,
  initSqlDatabase,
  saveAndConnectSql,
  setSavedApiBase,
  testSqlConnection,
} from "../api/sqlClient.js";

export function DoiMatKhauModal({ onSubmit, onClose }) {
  const [oldPass, setOldPass] = useState("");
  const [newPass, setNewPass] = useState("");
  const [confirmPass, setConfirmPass] = useState("");
  const [err, setErr] = useState("");

  const handleSave = async () => {
    if (newPass !== confirmPass) {
      setErr("Mật khẩu mới và xác nhận mật khẩu không trùng nhau.");
      return;
    }
    const res = await onSubmit(oldPass, newPass);
    if (!res?.ok) setErr(res?.message || "Cập nhật mật khẩu thất bại.");
  };

  return (
    <ModalDialog
      title="Đổi mật khẩu tài khoản"
      onClose={onClose}
      footer={
        <>
          <ActionButton icon="/icons/check_green.png" variant="primary" onClick={handleSave}>Cập nhật</ActionButton>
          <ActionButton onClick={onClose}>Hủy bỏ</ActionButton>
        </>
      }
    >
      {err && <div className="warn-banner">{err}</div>}
      <div className="form-grid">
        <label className="form-label">Mật khẩu hiện tại (*):</label>
        <input type="password" className="qt-input" value={oldPass} onChange={(e) => setOldPass(e.target.value)} />
        <label className="form-label">Mật khẩu mới (*):</label>
        <input type="password" className="qt-input" value={newPass} onChange={(e) => setNewPass(e.target.value)} />
        <label className="form-label">Xác nhận mật khẩu (*):</label>
        <input type="password" className="qt-input" value={confirmPass} onChange={(e) => setConfirmPass(e.target.value)} />
      </div>
    </ModalDialog>
  );
}

export function GioiThieuModal({ onClose }) {
  return (
    <ModalDialog
      title="Giới thiệu phần mềm"
      onClose={onClose}
      footer={<ActionButton variant="primary" onClick={onClose}>Đóng</ActionButton>}
    >
      <div style={{ textAlign: "center", padding: "8px 0" }}>
        <img src="/logo.png" alt="MTA" style={{ width: 64, height: 64, objectFit: "contain", background: "transparent" }} />
        <h3 style={{ color: "#b81d24", margin: "10px 0 6px 0", fontSize: 15 }}>
          HỆ THỐNG QUẢN LÝ CÔNG TÁC<br />TIỂU ĐOÀN 1 - HỌC VIỆN KỸ THUẬT QUÂN SỰ
        </h3>
        <p style={{ margin: 0, color: "#374151", lineHeight: 1.5 }}>
          Phần mềm quản lý kế hoạch công tác, giao việc định kỳ và đột xuất, điều phối phân công đơn vị - cá nhân,
          trình duyệt hồ sơ, báo cáo và đánh giá kết quả thực hiện tại Tiểu đoàn 1, Học viện Kỹ thuật Quân sự.
        </p>
        <p style={{ margin: "10px 0 0 0", color: "#6b7280" }}>Phiên bản: 1.0.0 | Đơn vị sử dụng: Tiểu đoàn 1</p>
      </div>
    </ModalDialog>
  );
}

export function HuongDanModal({ onClose }) {
  return (
    <ModalDialog
      title="Hướng dẫn quy trình nghiệp vụ"
      wide
      onClose={onClose}
      footer={<ActionButton variant="primary" onClick={onClose}>Đóng</ActionButton>}
    >
      <div style={{ lineHeight: 1.55, color: "#1f2937" }}>
        <h4 style={{ color: "#b81d24", marginTop: 0 }}>QUY TRÌNH NGHIỆP VỤ QUẢN LÝ CÔNG TÁC</h4>
        <ol style={{ paddingLeft: 18, margin: "6px 0" }}>
          <li><strong>Kế hoạch &amp; Lịch định kỳ:</strong> Lập kế hoạch, thêm công việc thuộc kế hoạch hoặc phát sinh đột xuất; quản lý mẫu công việc và sinh việc thường xuyên từ lịch định kỳ.</li>
          <li><strong>Trình &amp; Phê duyệt hồ sơ:</strong> Kế hoạch đã có công việc hoặc công việc đột xuất được trình lên cấp trên qua 4 bước (Tiếp nhận, Chuyển cấp trên trực tiếp, Phê duyệt, Từ chối). Sau khi trình, nội dung gốc được đóng băng.</li>
          <li><strong>Phân công đơn vị &amp; cá nhân:</strong> Công việc đã duyệt / thường xuyên phải giao đúng 1 đơn vị Chủ trì trước khi giao Phối hợp; kiểm tra xung đột lịch Cứng (chặn) và Mềm (cảnh báo xác nhận) khi giao quân nhân.</li>
          <li><strong>Báo cáo &amp; Đánh giá:</strong> Lưu đầy đủ lịch sử các lần báo cáo và đánh giá, không ghi đè bản ghi cũ. Báo cáo Không hoàn thành hoặc Vắng/Miễn phải nhập lý do; công việc Chất lượng hoàn thành phải chọn mức đánh giá.</li>
        </ol>
      </div>
    </ModalDialog>
  );
}

export function DonViModal({ state, editItem = null, onSubmit, onClose }) {
  const [kyHieu, setKyHieu] = useState(editItem?.kyHieu || "");
  const [tenDonVi, setTenDonVi] = useState(editItem?.tenDonVi || "");
  const [capDonVi, setCapDonVi] = useState(editItem?.capDonVi || "DAIDOI");
  const [maDonViCha, setMaDonViCha] = useState(editItem?.maDonViCha ?? 1);
  const [hoatDong, setHoatDong] = useState(editItem ? editItem.hoatDong : true);
  const [err, setErr] = useState("");

  const opts = buildDonViOptions(state, { includeAll: false, onlyBattalionAndCompany: false, activeOnly: false });

  const handleSave = async () => {
    const res = await onSubmit({
      ...(editItem || {}),
      kyHieu,
      tenDonVi,
      capDonVi,
      maDonViCha: Number(maDonViCha) || null,
      hoatDong,
    });
    if (!res?.ok) setErr(res?.message || "Thao tác thất bại.");
  };

  return (
    <ModalDialog
      title={editItem ? "Sửa thông tin đơn vị" : "Thêm đơn vị mới"}
      onClose={onClose}
      footer={
        <>
          <ActionButton icon="/icons/check_green.png" variant="primary" onClick={handleSave}>Lưu đơn vị</ActionButton>
          <ActionButton onClick={onClose}>Hủy bỏ</ActionButton>
        </>
      }
    >
      {err && <div className="warn-banner">{err}</div>}
      <div className="form-grid">
        <label className="form-label">Ký hiệu (*):</label>
        <input className="qt-input" value={kyHieu} onChange={(e) => setKyHieu(e.target.value)} />
        <label className="form-label">Tên đơn vị (*):</label>
        <input className="qt-input" value={tenDonVi} onChange={(e) => setTenDonVi(e.target.value)} />
        <label className="form-label">Cấp đơn vị (*):</label>
        <select className="qt-select" value={capDonVi} onChange={(e) => setCapDonVi(e.target.value)}>
          <option value="TIEUDOAN">Tiểu đoàn</option>
          <option value="DAIDOI">Đại đội</option>
          <option value="TRUNGDOI">Trung đội</option>
          <option value="LOPCN">Lớp chuyên ngành</option>
          <option value="TIEUDOI">Tiểu đội</option>
        </select>
        <label className="form-label">Đơn vị cha:</label>
        <select className="qt-select" value={maDonViCha || 0} onChange={(e) => setMaDonViCha(Number(e.target.value))}>
          <option value={0}>-- Không có --</option>
          {opts.map((o) => <option key={o.value} value={o.value}>{o.label}</option>)}
        </select>
        <label className="form-label">Trạng thái:</label>
        <label style={{ display: "flex", alignItems: "center", gap: 6 }}>
          <input type="checkbox" checked={hoatDong} onChange={(e) => setHoatDong(e.target.checked)} />
          <span>Đang hoạt động</span>
        </label>
      </div>
    </ModalDialog>
  );
}

export function QuanNhanModal({ state, onSubmit, onClose }) {
  const dvOpts = buildDonViOptions(state, { includeAll: false, onlyBattalionAndCompany: false, activeOnly: true });
  const [soHieu, setSoHieu] = useState(`HV-${state.quanNhans.length + 1}`);
  const [hoTen, setHoTen] = useState("");
  const [maCapBac, setMaCapBac] = useState(state.capBacs[0]?.maCapBac || 1);
  const [maChucVu, setMaChucVu] = useState(state.chucVus[0]?.maChucVu || 1);
  const [maDonViBanDau, setMaDonViBanDau] = useState(dvOpts[0]?.value || 1);
  const [tuLuc, setTuLuc] = useState(`${state.systemDate}T08:00`);
  const [err, setErr] = useState("");

  const handleSave = async () => {
    const res = await onSubmit({ soHieu, hoTen, maCapBac: Number(maCapBac), maChucVu: Number(maChucVu) }, Number(maDonViBanDau), tuLuc);
    if (!res?.ok) setErr(res?.message || "Thao tác thất bại.");
  };

  return (
    <ModalDialog
      title="Thêm quân nhân mới"
      onClose={onClose}
      footer={
        <>
          <ActionButton icon="/icons/add.png" variant="primary" onClick={handleSave}>Thêm quân nhân</ActionButton>
          <ActionButton onClick={onClose}>Hủy bỏ</ActionButton>
        </>
      }
    >
      {err && <div className="warn-banner">{err}</div>}
      <div className="form-grid">
        <label className="form-label">Số hiệu (*):</label>
        <input className="qt-input" value={soHieu} onChange={(e) => setSoHieu(e.target.value)} />
        <label className="form-label">Họ và tên (*):</label>
        <input className="qt-input" value={hoTen} onChange={(e) => setHoTen(e.target.value)} />
        <label className="form-label">Cấp bậc (*):</label>
        <select className="qt-select" value={maCapBac} onChange={(e) => setMaCapBac(Number(e.target.value))}>
          {state.capBacs.map((c) => <option key={c.maCapBac} value={c.maCapBac}>{c.tenCapBac}</option>)}
        </select>
        <label className="form-label">Chức vụ (*):</label>
        <select className="qt-select" value={maChucVu} onChange={(e) => setMaChucVu(Number(e.target.value))}>
          {state.chucVus.map((c) => <option key={c.maChucVu} value={c.maChucVu}>{c.tenChucVu}</option>)}
        </select>
        <label className="form-label">Đơn vị công tác (*):</label>
        <select className="qt-select" value={maDonViBanDau} onChange={(e) => setMaDonViBanDau(Number(e.target.value))}>
          {dvOpts.map((o) => <option key={o.value} value={o.value}>{o.label}</option>)}
        </select>
        <label className="form-label">Ngày bắt đầu (*):</label>
        <input type="datetime-local" className="qt-input" value={tuLuc} onChange={(e) => setTuLuc(e.target.value)} />
      </div>
    </ModalDialog>
  );
}

export function DieuChuyenModal({ state, qn, onSubmit, onClose }) {
  const dvOpts = buildDonViOptions(state, { includeAll: false, onlyBattalionAndCompany: false, activeOnly: true });
  const curDvId = donViHienTaiCuaQuanNhan(state, qn.maQuanNhan);
  const [maDonViMoi, setMaDonViMoi] = useState(dvOpts[0]?.value || 1);
  const [thoiDiem, setThoiDiem] = useState(`${state.systemDate}T08:00`);
  const [err, setErr] = useState("");

  const handleSave = async () => {
    const res = await onSubmit(qn.maQuanNhan, Number(maDonViMoi), thoiDiem);
    if (!res?.ok) setErr(res?.message || "Thao tác thất bại.");
  };

  return (
    <ModalDialog
      title="Điều chuyển đơn vị quân nhân"
      onClose={onClose}
      footer={
        <>
          <ActionButton icon="/icons/assign.png" variant="primary" onClick={handleSave}>Xác nhận điều chuyển</ActionButton>
          <ActionButton onClick={onClose}>Hủy bỏ</ActionButton>
        </>
      }
    >
      {err && <div className="warn-banner">{err}</div>}
      <div className="form-grid">
        <label className="form-label">Quân nhân:</label>
        <strong>{qn.soHieu} - {qn.hoTen}</strong>
        <label className="form-label">Đơn vị hiện tại:</label>
        <span>{tenDonViDayDu(state, curDvId)}</span>
        <label className="form-label">Đơn vị mới (*):</label>
        <select className="qt-select" value={maDonViMoi} onChange={(e) => setMaDonViMoi(Number(e.target.value))}>
          {dvOpts.map((o) => <option key={o.value} value={o.value}>{o.label}</option>)}
        </select>
        <label className="form-label">Thời điểm điều chuyển (*):</label>
        <input type="datetime-local" className="qt-input" value={thoiDiem} onChange={(e) => setThoiDiem(e.target.value)} />
      </div>
    </ModalDialog>
  );
}

export function DanhMucModal({ kind, onSubmit, onClose }) {
  const [ten, setTen] = useState("");
  const [err, setErr] = useState("");
  const label = kind === "CAPBAC" ? "Cấp bậc" : kind === "CHUCVU" ? "Chức vụ" : "Mức đánh giá";

  const handleSave = async () => {
    const res = await onSubmit(kind, ten);
    if (!res?.ok) setErr(res?.message || "Thao tác thất bại.");
  };

  return (
    <ModalDialog
      title={`Thêm ${label} mới`}
      onClose={onClose}
      footer={
        <>
          <ActionButton icon="/icons/add.png" variant="primary" onClick={handleSave}>Thêm mới</ActionButton>
          <ActionButton onClick={onClose}>Hủy bỏ</ActionButton>
        </>
      }
    >
      {err && <div className="warn-banner">{err}</div>}
      <div className="form-grid">
        <label className="form-label">Tên {label.toLowerCase()} (*):</label>
        <input className="qt-input" value={ten} onChange={(e) => setTen(e.target.value)} />
      </div>
    </ModalDialog>
  );
}

export function TaiKhoanModal({ state, onSubmit, onClose }) {
  const [filter, setFilter] = useState("");
  const available = useMemo(() => {
    const k = filter.trim().toLowerCase();
    return state.quanNhans.filter((q) => {
      if (!q.hoatDong) return false;
      if (state.taiKhoans.some((t) => t.maQuanNhan === q.maQuanNhan)) return false;
      if (!k) return true;
      return q.soHieu.toLowerCase().includes(k) || q.hoTen.toLowerCase().includes(k);
    });
  }, [state, filter]);

  const [maQuanNhan, setMaQuanNhan] = useState(available[0]?.maQuanNhan || 0);
  const [username, setUsername] = useState("");
  const [password, setPassword] = useState("123456");
  const [err, setErr] = useState("");

  const handleSave = async () => {
    const targetQn = Number(maQuanNhan) || available[0]?.maQuanNhan || 0;
    const res = await onSubmit(targetQn, username, password);
    if (!res?.ok) setErr(res?.message || "Thao tác thất bại.");
  };

  return (
    <ModalDialog
      title="Tạo tài khoản mới"
      onClose={onClose}
      footer={
        <>
          <ActionButton icon="/icons/add.png" variant="primary" onClick={handleSave}>Tạo tài khoản</ActionButton>
          <ActionButton onClick={onClose}>Hủy bỏ</ActionButton>
        </>
      }
    >
      {err && <div className="warn-banner">{err}</div>}
      <div className="form-grid">
        <label className="form-label">Tìm quân nhân:</label>
        <input className="qt-input" placeholder="Tìm số hiệu hoặc họ tên..." value={filter} onChange={(e) => setFilter(e.target.value)} />
        <label className="form-label">Quân nhân (*):</label>
        <select className="qt-select" value={maQuanNhan} onChange={(e) => setMaQuanNhan(Number(e.target.value))}>
          {available.slice(0, 60).map((q) => (
            <option key={q.maQuanNhan} value={q.maQuanNhan}>
              {q.soHieu} - {q.hoTen} ({tenDonViDayDu(state, donViHienTaiCuaQuanNhan(state, q.maQuanNhan))})
            </option>
          ))}
        </select>
        <label className="form-label">Tên đăng nhập (*):</label>
        <input className="qt-input" value={username} onChange={(e) => setUsername(e.target.value)} />
        <label className="form-label">Mật khẩu khởi tạo (*):</label>
        <input className="qt-input" value={password} onChange={(e) => setPassword(e.target.value)} />
      </div>
    </ModalDialog>
  );
}

export function CapQuyenModal({ state, tk, onSubmit, onClose }) {
  const dvOpts = buildDonViOptions(state, { includeAll: false, onlyBattalionAndCompany: false, activeOnly: true });
  const [maChucNang, setMaChucNang] = useState(state.chucNangs[0]?.maChucNang || "TRINH_HO_SO");
  const [maDonViPhamVi, setMaDonViPhamVi] = useState(dvOpts[0]?.value || 1);
  const [baoGomCapDuoi, setBaoGomCapDuoi] = useState(true);
  const [err, setErr] = useState("");

  const handleSave = async () => {
    const res = await onSubmit({ maTaiKhoan: tk.maTaiKhoan, maChucNang, maDonViPhamVi: Number(maDonViPhamVi), baoGomCapDuoi });
    if (!res?.ok) setErr(res?.message || "Thao tác thất bại.");
  };

  return (
    <ModalDialog
      title="Cấp quyền theo phạm vi đơn vị"
      onClose={onClose}
      footer={
        <>
          <ActionButton icon="/icons/shield_key.png" variant="primary" onClick={handleSave}>Cấp quyền</ActionButton>
          <ActionButton onClick={onClose}>Hủy bỏ</ActionButton>
        </>
      }
    >
      {err && <div className="warn-banner">{err}</div>}
      <div className="form-grid">
        <label className="form-label">Tài khoản:</label>
        <strong>{tk.tenDangNhap}</strong>
        <label className="form-label">Chức năng (*):</label>
        <select className="qt-select" value={maChucNang} onChange={(e) => setMaChucNang(e.target.value)}>
          {state.chucNangs.map((c) => <option key={c.maChucNang} value={c.maChucNang}>{c.maChucNang} - {c.tenChucNang}</option>)}
        </select>
        <label className="form-label">Đơn vị phạm vi (*):</label>
        <select className="qt-select" value={maDonViPhamVi} onChange={(e) => setMaDonViPhamVi(Number(e.target.value))}>
          {dvOpts.map((o) => <option key={o.value} value={o.value}>{o.label}</option>)}
        </select>
        <span />
        <label style={{ display: "flex", alignItems: "center", gap: 6 }}>
          <input type="checkbox" checked={baoGomCapDuoi} onChange={(e) => setBaoGomCapDuoi(e.target.checked)} />
          <span>Bao gồm các đơn vị cấp dưới</span>
        </label>
      </div>
    </ModalDialog>
  );
}

export function SaoLuuModal({ state, onSubmit, onClose }) {
  const [loai, setLoai] = useState("FULL");
  const [batDau, setBatDau] = useState(`${state.systemDate}T22:00`);
  const [ketThuc, setKetThuc] = useState(`${state.systemDate}T22:08`);
  const [thanhCong, setThanhCong] = useState(true);
  const [viTriTep, setViTriTep] = useState("D:/Backup/QLKeHoachCongTac_20261210_FULL.bak");
  const [maKiemTra, setMaKiemTra] = useState("SHA256:9F2C48A17D0B");
  const [err, setErr] = useState("");

  const handleSave = async () => {
    const res = await onSubmit(loai, batDau, ketThuc, thanhCong, viTriTep, maKiemTra);
    if (!res?.ok) setErr(res?.message || "Thao tác thất bại.");
  };

  return (
    <ModalDialog
      title="Ghi nhận lịch sử sao lưu / phục hồi"
      onClose={onClose}
      footer={
        <>
          <ActionButton icon="/icons/backup.png" variant="primary" onClick={handleSave}>Ghi nhận</ActionButton>
          <ActionButton onClick={onClose}>Hủy bỏ</ActionButton>
        </>
      }
    >
      {err && <div className="warn-banner">{err}</div>}
      <div className="form-grid">
        <label className="form-label">Loại tác vụ (*):</label>
        <select className="qt-select" value={loai} onChange={(e) => setLoai(e.target.value)}>
          <option value="FULL">FULL - Sao lưu toàn bộ</option>
          <option value="DIFF">DIFF - Sao lưu khác biệt</option>
          <option value="LOG">LOG - Sao lưu nhật ký giao dịch</option>
          <option value="RESTORE">RESTORE - Phục hồi dữ liệu</option>
        </select>
        <label className="form-label">Bắt đầu (*):</label>
        <input type="datetime-local" className="qt-input" value={batDau} onChange={(e) => setBatDau(e.target.value)} />
        <label className="form-label">Kết thúc (*):</label>
        <input type="datetime-local" className="qt-input" value={ketThuc} onChange={(e) => setKetThuc(e.target.value)} />
        <label className="form-label">Trạng thái:</label>
        <label style={{ display: "flex", alignItems: "center", gap: 6 }}>
          <input type="checkbox" checked={thanhCong} onChange={(e) => setThanhCong(e.target.checked)} />
          <span>Thực hiện thành công</span>
        </label>
        <label className="form-label">Vị trí tệp (*):</label>
        <input className="qt-input" value={viTriTep} onChange={(e) => setViTriTep(e.target.value)} />
        <label className="form-label">Mã kiểm tra:</label>
        <input className="qt-input" value={maKiemTra} onChange={(e) => setMaKiemTra(e.target.value)} />
      </div>
    </ModalDialog>
  );
}

export function SqlConfigModal({ sqlStatus, currentTaiKhoanId, onConnectedState, onUseLocal, onClose }) {
  const initial = sqlStatus?.config || {};
  const [apiBase, setApiBase] = useState(getSavedApiBase() || sqlStatus?.apiBase || getEffectiveApiBase() || "");
  const [server, setServer] = useState(initial.server || "127.0.0.1");
  const [port, setPort] = useState(String(initial.port || 1433));
  const [database, setDatabase] = useState(initial.database || "QLKeHoachCongTac");
  const [user, setUser] = useState(initial.user || "sa");
  const [password, setPassword] = useState("");
  const [autoConnect, setAutoConnect] = useState(initial.autoConnect !== false);
  const [statusMsg, setStatusMsg] = useState(sqlStatus?.message || "Sẵn sàng kiểm tra kết nối SQL Server.");
  const [statusKind, setStatusKind] = useState(sqlStatus?.connected ? "info" : "warn");
  const [busy, setBusy] = useState(false);

  const normalizedApiBase = () => apiBase.trim().replace(/\/+$/, "");

  const buildCfg = () => ({
    server: server.trim(),
    port: Number(port) || 1433,
    database: database.trim(),
    user: user.trim(),
    password,
    trustServerCertificate: true,
    autoConnect,
    currentTaiKhoanId,
  });

  const handleTest = async () => {
    setBusy(true);
    setStatusKind("info");
    setStatusMsg("Đang kiểm tra kết nối SQL Server...");
    const overrideBase = normalizedApiBase() ? normalizedApiBase() : null;
    const check = await testSqlConnection(buildCfg(), overrideBase);
    setBusy(false);
    if (!check.apiAvailable) {
      setStatusKind("warn");
      setStatusMsg(check.message);
      return;
    }
    if (check.apiBase && !normalizedApiBase()) setApiBase(check.apiBase);
    setStatusKind(check.serverReachable && check.hasSchema && check.accountCount > 0 ? "info" : "warn");
    setStatusMsg(check.message);
  };

  const handleInitDb = async () => {
    setBusy(true);
    setStatusKind("info");
    setStatusMsg("Đang khởi tạo CSDL DB_QLYCONGTAC.sql & SeedWorkflow.sql...");
    const overrideBase = normalizedApiBase() ? normalizedApiBase() : null;
    const res = await initSqlDatabase(buildCfg(), overrideBase);
    setBusy(false);
    if (!res.ok) {
      setStatusKind("warn");
      setStatusMsg(res.message || "Không thể khởi tạo CSDL.");
      return;
    }
    setSavedApiBase(normalizedApiBase());
    onConnectedState(res.state, res);
    onClose();
  };

  const handleSaveConnect = async () => {
    setBusy(true);
    setStatusKind("info");
    setStatusMsg("Đang kiểm tra và kết nối tới SQL Server...");
    const overrideBase = normalizedApiBase() ? normalizedApiBase() : null;
    const cfg = buildCfg();
    const check = await testSqlConnection(cfg, overrideBase);
    if (!check.apiAvailable || !check.serverReachable) {
      setBusy(false);
      setStatusKind("warn");
      setStatusMsg(check.message || "Không thể kết nối tới SQL Server.");
      return;
    }
    const res = await saveAndConnectSql({
      ...cfg,
      autoInitIfMissing: !check.hasDatabase || !check.hasSchema || check.accountCount === 0,
    }, overrideBase);
    setBusy(false);
    if (!res.ok) {
      setStatusKind("warn");
      setStatusMsg(res.message || "Kết nối SQL Server thất bại.");
      return;
    }
    setSavedApiBase(normalizedApiBase());
    onConnectedState(res.state, res);
    onClose();
  };

  const handleUseLocal = async () => {
    setBusy(true);
    const overrideBase = normalizedApiBase() ? normalizedApiBase() : null;
    const res = await disconnectSql(overrideBase);
    setBusy(false);
    onUseLocal(res);
    onClose();
  };

  return (
    <ModalDialog
      title="Cấu hình kết nối Microsoft SQL Server"
      wide
      onClose={onClose}
      footer={
        <>
          <ActionButton icon="/icons/info.png" disabled={busy} onClick={handleTest}>Kiểm tra</ActionButton>
          <ActionButton icon="/icons/generate.png" disabled={busy} onClick={handleInitDb}>Nạp CSDL &amp; Seed</ActionButton>
          <ActionButton disabled={busy} onClick={handleUseLocal}>Dùng cục bộ</ActionButton>
          <ActionButton icon="/icons/check_green.png" variant="primary" disabled={busy} onClick={handleSaveConnect}>
            {busy ? "Đang xử lý..." : "Lưu & Kết nối"}
          </ActionButton>
          <ActionButton disabled={busy} onClick={onClose}>Đóng</ActionButton>
        </>
      }
    >
      <div className={statusKind === "warn" ? "warn-banner" : "info-banner"}>{statusMsg}</div>
      <div className="form-grid">
        <label className="form-label">Cầu nối SQL API:</label>
        <div style={{ display: "flex", gap: 6 }}>
          <input
            className="qt-input"
            style={{ flex: 1 }}
            value={apiBase}
            placeholder="Tự động (cùng máy chủ hoặc http://127.0.0.1:3001)"
            onChange={(e) => setApiBase(e.target.value)}
          />
          <button
            type="button"
            className="btn-action"
            onClick={() => setApiBase("http://127.0.0.1:3001")}
            title="Dùng API SQL cục bộ trên cổng 3001 (dùng khi mở bản Vercel kết nối Docker sql22)"
          >
            :3001
          </button>
        </div>
        <label className="form-label">Máy chủ SQL / IP (*):</label>
        <div style={{ display: "flex", gap: 8 }}>
          <input className="qt-input" style={{ flex: 1 }} value={server} onChange={(e) => setServer(e.target.value)} />
          <label className="form-label" style={{ width: 44 }}>Cổng:</label>
          <input className="qt-input" style={{ width: 82 }} value={port} onChange={(e) => setPort(e.target.value)} />
        </div>
        <label className="form-label">Tên cơ sở dữ liệu (*):</label>
        <input className="qt-input" value={database} onChange={(e) => setDatabase(e.target.value)} />
        <label className="form-label">Tài khoản SQL (*):</label>
        <input className="qt-input" value={user} onChange={(e) => setUser(e.target.value)} />
        <label className="form-label">Mật khẩu SQL:</label>
        <input
          type="password"
          className="qt-input"
          value={password}
          placeholder={initial.hasPassword ? "(Để trống nếu giữ mật khẩu đã lưu)" : "Nhập mật khẩu tài khoản SQL..."}
          onChange={(e) => setPassword(e.target.value)}
        />
        <span />
        <label style={{ display: "flex", alignItems: "center", gap: 6 }}>
          <input type="checkbox" checked={autoConnect} onChange={(e) => setAutoConnect(e.target.checked)} />
          <span>Tự động kết nối SQL Server khi mở hệ thống</span>
        </label>
      </div>
    </ModalDialog>
  );
}
