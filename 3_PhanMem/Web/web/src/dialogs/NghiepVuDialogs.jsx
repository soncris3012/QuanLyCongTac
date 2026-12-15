import React, { useMemo, useState } from "react";
import { ModalDialog } from "../components/ModalDialog.jsx";
import ActionButton from "../components/ActionButton.jsx";
import {
  buildDonViOptions,
  congViecsCuaKeHoach,
  donViHienTaiCuaQuanNhan,
  findBaoCaoCaNhan,
  findBaoCaoTapThe,
  findCongViec,
  findDonVi,
  findHoSoById,
  findKeHoach,
  findViecNho,
  fmtDateTime,
  fmtShortDt,
  formatCheDoDanhGia,
  formatHanhDongDuyet,
  isCongViecDuocPhanCong,
  isCongViecVisible,
  kiemTraXungDot,
  layToTienDonVi,
  lichSuCuaHoSo,
  tenDonViDayDu,
  tenNguoiDungTaiKhoan,
  trangThaiHoSoCuaHoSo,
} from "../data/mockRepository.js";

export function PhanCongDonViModal({ state, initialCongViecId = 0, editPC = null, onSubmit, onClose }) {
  const validCvs = state.congViecs.filter((c) => isCongViecVisible(state, c) && isCongViecDuocPhanCong(state, c.maCongViec));
  const dvOpts = buildDonViOptions(state, { includeAll: false, onlyBattalionAndCompany: false, activeOnly: true });

  const [maCongViec, setMaCongViec] = useState(
    editPC?.maCongViec || (initialCongViecId && validCvs.some((c) => c.maCongViec === initialCongViecId) ? initialCongViecId : validCvs[0]?.maCongViec || 0)
  );
  const [maDonVi, setMaDonVi] = useState(editPC?.maDonVi || dvOpts[0]?.value || 1);
  const [vaiTro, setVaiTro] = useState(editPC?.vaiTro || "CHUTRI");
  const [maNguoiPhuTrach, setMaNguoiPhuTrach] = useState(editPC?.maNguoiPhuTrach || 0);
  const [noiDung, setNoiDung] = useState(editPC?.noiDungPhanViec || "");
  const [err, setErr] = useState("");

  const handleSave = async () => {
    const res = await onSubmit(
      Number(maCongViec),
      Number(maDonVi),
      vaiTro,
      noiDung,
      Number(maNguoiPhuTrach) || null
    );
    if (!res?.ok) setErr(res?.message || "Thao tác thất bại.");
  };

  return (
    <ModalDialog
      title={editPC ? "Sửa phân công đơn vị" : "Phân công đơn vị thực hiện"}
      onClose={onClose}
      footer={
        <>
          <ActionButton icon="/icons/assign.png" variant="primary" onClick={handleSave}>
            {editPC ? "Cập nhật phân công" : "Phân công"}
          </ActionButton>
          <ActionButton onClick={onClose}>Hủy bỏ</ActionButton>
        </>
      }
    >
      {err && <div className="warn-banner">{err}</div>}
      <div className="form-grid">
        <label className="form-label">Công việc (*):</label>
        <select className="qt-select" disabled={Boolean(editPC)} value={maCongViec} onChange={(e) => setMaCongViec(Number(e.target.value))}>
          {validCvs.map((c) => <option key={c.maCongViec} value={c.maCongViec}>{c.soCongViec} - {c.tenCongViec}</option>)}
        </select>
        <label className="form-label">Đơn vị nhận (*):</label>
        <select className="qt-select" disabled={Boolean(editPC)} value={maDonVi} onChange={(e) => setMaDonVi(Number(e.target.value))}>
          {dvOpts.map((o) => <option key={o.value} value={o.value}>{o.label}</option>)}
        </select>
        <label className="form-label">Vai trò (*):</label>
        <select className="qt-select" disabled={Boolean(editPC)} value={vaiTro} onChange={(e) => setVaiTro(e.target.value)}>
          <option value="CHUTRI">Chủ trì</option>
          <option value="PHOIHOP">Phối hợp</option>
        </select>
        <label className="form-label">Người phụ trách:</label>
        <select className="qt-select" value={maNguoiPhuTrach} onChange={(e) => setMaNguoiPhuTrach(Number(e.target.value))}>
          <option value={0}>-- Chưa chỉ định --</option>
          {state.quanNhans.slice(0, 60).map((q) => (
            <option key={q.maQuanNhan} value={q.maQuanNhan}>{q.soHieu} - {q.hoTen}</option>
          ))}
        </select>
        <label className="form-label">Nội dung phân việc (*):</label>
        <textarea className="qt-textarea" value={noiDung} onChange={(e) => setNoiDung(e.target.value)} />
      </div>
    </ModalDialog>
  );
}

export function ViecNhoModal({ state, initialCongViecId = 0, initialDonViId = 0, onSubmit, onClose }) {
  const pcKeyInit = initialCongViecId && initialDonViId
    ? `${initialCongViecId}:${initialDonViId}`
    : state.phanCongDonVis[0]
      ? `${state.phanCongDonVis[0].maCongViec}:${state.phanCongDonVis[0].maDonVi}`
      : "";

  const [pcKey, setPcKey] = useState(pcKeyInit);
  const [maViecNhoCha, setMaViecNhoCha] = useState(0);
  const [tenViecNho, setTenViecNho] = useState("");
  const [batDau, setBatDau] = useState(`${state.systemDate}T08:00`);
  const [ketThuc, setKetThuc] = useState(`${state.systemDate}T10:00`);
  const [noiDung, setNoiDung] = useState("");
  const [err, setErr] = useState("");

  const [maCV, maDV] = pcKey ? pcKey.split(":").map(Number) : [0, 0];
  const parentCandidates = state.viecNhos.filter((v) => v.maCongViec === maCV && v.maDonVi === maDV);

  const handleSave = async () => {
    const res = await onSubmit({
      maCongViec: maCV,
      maDonVi: maDV,
      maViecNhoCha: Number(maViecNhoCha) || null,
      tenViecNho,
      batDau,
      ketThuc,
      noiDung,
    });
    if (!res?.ok) setErr(res?.message || "Thao tác thất bại.");
  };

  return (
    <ModalDialog
      title="Chia việc nhỏ từ phân công đơn vị"
      onClose={onClose}
      footer={
        <>
          <ActionButton icon="/icons/add.png" variant="primary" onClick={handleSave}>Tạo việc nhỏ</ActionButton>
          <ActionButton onClick={onClose}>Hủy bỏ</ActionButton>
        </>
      }
    >
      {err && <div className="warn-banner">{err}</div>}
      <div className="form-grid">
        <label className="form-label">Phân công đơn vị (*):</label>
        <select className="qt-select" value={pcKey} onChange={(e) => { setPcKey(e.target.value); setMaViecNhoCha(0); }}>
          {state.phanCongDonVis.map((p) => {
            const cv = findCongViec(state, p.maCongViec);
            return (
              <option key={`${p.maCongViec}:${p.maDonVi}`} value={`${p.maCongViec}:${p.maDonVi}`}>
                {cv?.soCongViec} - {tenDonViDayDu(state, p.maDonVi)} ({p.vaiTro})
              </option>
            );
          })}
        </select>
        <label className="form-label">Việc nhỏ cha:</label>
        <select className="qt-select" value={maViecNhoCha} onChange={(e) => setMaViecNhoCha(Number(e.target.value))}>
          <option value={0}>-- Không có (Việc nhỏ gốc) --</option>
          {parentCandidates.map((v) => <option key={v.maViecNho} value={v.maViecNho}>{v.tenViecNho}</option>)}
        </select>
        <label className="form-label">Tên việc nhỏ (*):</label>
        <input className="qt-input" value={tenViecNho} onChange={(e) => setTenViecNho(e.target.value)} />
        <label className="form-label">Bắt đầu (*):</label>
        <input type="datetime-local" className="qt-input" value={batDau} onChange={(e) => setBatDau(e.target.value)} />
        <label className="form-label">Kết thúc (*):</label>
        <input type="datetime-local" className="qt-input" value={ketThuc} onChange={(e) => setKetThuc(e.target.value)} />
        <label className="form-label">Nội dung (*):</label>
        <textarea className="qt-textarea" value={noiDung} onChange={(e) => setNoiDung(e.target.value)} />
      </div>
    </ModalDialog>
  );
}

export function PhanCongCaNhanModal({ state, maViecNho, onSubmit, onAskConfirm, onClose }) {
  const vn = findViecNho(state, maViecNho);
  const [filter, setFilter] = useState("");
  const filteredQns = useMemo(() => {
    const k = filter.trim().toLowerCase();
    return state.quanNhans.filter((q) => {
      if (!q.hoatDong) return false;
      if (!k) return true;
      return q.soHieu.toLowerCase().includes(k) || q.hoTen.toLowerCase().includes(k);
    });
  }, [state, filter]);

  const [maQuanNhan, setMaQuanNhan] = useState(filteredQns[0]?.maQuanNhan || 1);
  const [err, setErr] = useState("");

  const activeQnId = Number(maQuanNhan) || filteredQns[0]?.maQuanNhan || 0;
  const xd = vn && activeQnId ? kiemTraXungDot(state, activeQnId, vn.batDau, vn.ketThuc, vn.maViecNho) : { mucDo: "KHONG_GHI_NHAN", chiTiet: "" };

  const handleSave = async () => {
    const res = await onSubmit(maViecNho, activeQnId, false);
    if (res?.ok) return;
    if (res?.requiresSoftConflictConfirm) {
      onAskConfirm("Xác nhận xung đột mềm", res.message, async () => {
        const retryRes = await onSubmit(maViecNho, activeQnId, true);
        if (!retryRes?.ok) setErr(retryRes?.message || "Thao tác thất bại.");
      });
    } else {
      setErr(res?.message || "Thao tác thất bại.");
    }
  };

  return (
    <ModalDialog
      title="Phân công cá nhân thực hiện việc nhỏ"
      onClose={onClose}
      footer={
        <>
          <ActionButton icon="/icons/assign.png" variant="primary" onClick={handleSave}>Giao việc</ActionButton>
          <ActionButton onClick={onClose}>Hủy bỏ</ActionButton>
        </>
      }
    >
      {err && <div className="warn-banner">{err}</div>}
      <div className="form-grid">
        <label className="form-label">Việc nhỏ:</label>
        <strong>{vn?.tenViecNho} ({fmtShortDt(vn?.batDau)} - {fmtShortDt(vn?.ketThuc)})</strong>
        <label className="form-label">Tìm quân nhân:</label>
        <input className="qt-input" placeholder="Tìm số hiệu hoặc họ tên..." value={filter} onChange={(e) => setFilter(e.target.value)} />
        <label className="form-label">Chọn quân nhân (*):</label>
        <select className="qt-select" value={activeQnId} onChange={(e) => { setMaQuanNhan(Number(e.target.value)); setErr(""); }}>
          {filteredQns.slice(0, 100).map((q) => (
            <option key={q.maQuanNhan} value={q.maQuanNhan}>
              {q.soHieu} - {q.hoTen} ({tenDonViDayDu(state, donViHienTaiCuaQuanNhan(state, q.maQuanNhan))})
            </option>
          ))}
        </select>
        <label className="form-label">Kiểm tra lịch bận:</label>
        <div
          style={{
            fontWeight: 700,
            color: xd.mucDo === "CUNG" ? "#b91c1c" : xd.mucDo === "MEM" ? "#b45309" : "#15803d",
          }}
        >
          {xd.mucDo === "CUNG"
            ? `BỊ CHẶN (Xung đột CỨNG): ${xd.chiTiet}`
            : xd.mucDo === "MEM"
              ? `Cảnh báo xung đột MỀM: ${xd.chiTiet}`
              : "Không ghi nhận xung đột lịch trong khung giờ này."}
        </div>
      </div>
    </ModalDialog>
  );
}

export function LichBanModal({ state, onSubmit, onClose }) {
  const [filter, setFilter] = useState("");
  const filteredQns = useMemo(() => {
    const k = filter.trim().toLowerCase();
    return state.quanNhans.filter((q) => q.hoatDong && (!k || q.soHieu.toLowerCase().includes(k) || q.hoTen.toLowerCase().includes(k)));
  }, [state, filter]);

  const [maQuanNhan, setMaQuanNhan] = useState(filteredQns[0]?.maQuanNhan || 1);
  const [loaiBan, setLoaiBan] = useState("CUNG");
  const [batDau, setBatDau] = useState(`${state.systemDate}T08:00`);
  const [ketThuc, setKetThuc] = useState(`${state.systemDate}T11:30`);
  const [lyDo, setLyDo] = useState("");
  const [err, setErr] = useState("");

  const activeQnId = Number(maQuanNhan) || filteredQns[0]?.maQuanNhan || 1;
  const handleSave = async () => {
    const res = await onSubmit({ maQuanNhan: activeQnId, loaiBan, batDau, ketThuc, lyDo });
    if (!res?.ok) setErr(res?.message || "Thao tác thất bại.");
  };

  return (
    <ModalDialog
      title="Thêm lịch bận quân nhân"
      onClose={onClose}
      footer={
        <>
          <ActionButton icon="/icons/clock_busy.png" variant="primary" onClick={handleSave}>Lưu lịch bận</ActionButton>
          <ActionButton onClick={onClose}>Hủy bỏ</ActionButton>
        </>
      }
    >
      {err && <div className="warn-banner">{err}</div>}
      <div className="form-grid">
        <label className="form-label">Tìm quân nhân:</label>
        <input className="qt-input" placeholder="Tìm số hiệu hoặc họ tên..." value={filter} onChange={(e) => setFilter(e.target.value)} />
        <label className="form-label">Quân nhân (*):</label>
        <select className="qt-select" value={activeQnId} onChange={(e) => setMaQuanNhan(Number(e.target.value))}>
          {filteredQns.slice(0, 100).map((q) => (
            <option key={q.maQuanNhan} value={q.maQuanNhan}>{q.soHieu} - {q.hoTen}</option>
          ))}
        </select>
        <label className="form-label">Loại lịch bận (*):</label>
        <select className="qt-select" value={loaiBan} onChange={(e) => setLoaiBan(e.target.value)}>
          <option value="CUNG">Bận cứng (Cấm giao việc)</option>
          <option value="MEM">Bận mềm (Cảnh báo xác nhận)</option>
        </select>
        <label className="form-label">Từ lúc (*):</label>
        <input type="datetime-local" className="qt-input" value={batDau} onChange={(e) => setBatDau(e.target.value)} />
        <label className="form-label">Đến lúc (*):</label>
        <input type="datetime-local" className="qt-input" value={ketThuc} onChange={(e) => setKetThuc(e.target.value)} />
        <label className="form-label">Lý do bận (*):</label>
        <textarea className="qt-textarea" value={lyDo} onChange={(e) => setLyDo(e.target.value)} />
      </div>
    </ModalDialog>
  );
}

export function HoSoNoiDungPanel({ state, maHoSo }) {
  const hs = findHoSoById(state, maHoSo);
  if (!hs) return <div style={{ padding: 10, color: "#6b7280" }}>Chưa chọn hồ sơ.</div>;
  const kh = hs.maKeHoach ? findKeHoach(state, hs.maKeHoach) : null;
  const cv = hs.maCongViec ? findCongViec(state, hs.maCongViec) : null;
  const tasks = kh ? congViecsCuaKeHoach(state, kh.maKeHoach) : [];
  const st = trangThaiHoSoCuaHoSo(state, maHoSo);

  return (
    <div style={{ display: "flex", flexDirection: "column", gap: 8, padding: "4px 2px" }}>
      <div className="info-banner" style={{ display: "grid", gridTemplateColumns: "1fr 1fr", gap: "3px 16px", margin: 0 }}>
        <div>
          <strong>Đối tượng:</strong>{" "}
          {kh ? `Kế hoạch ${kh.soKeHoach}` : cv ? `Công việc đột xuất ${cv.soCongViec}` : `HS-${maHoSo}`}
        </div>
        <div><strong>Trạng thái:</strong> {st.tenTrangThaiHienThi}</div>
        <div style={{ gridColumn: "1 / -1" }}>
          <strong>Tiêu đề:</strong> {kh ? kh.tenKeHoach : cv?.tenCongViec || ""}
        </div>
        <div>
          <strong>Đơn vị đề xuất:</strong>{" "}
          {kh ? tenDonViDayDu(state, kh.maDonViLap) : cv ? tenDonViDayDu(state, cv.maDonViQuanLy) : ""}
        </div>
        <div><strong>Người trình:</strong> {tenNguoiDungTaiKhoan(state, hs.maNguoiTrinh)}</div>
        <div>
          <strong>Thời gian thực hiện:</strong>{" "}
          {kh ? `${fmtDateTime(kh.batDau)} → ${fmtDateTime(kh.ketThuc)}` : cv ? `${fmtDateTime(cv.batDau)} → ${fmtDateTime(cv.ketThuc)}` : ""}
        </div>
        <div><strong>Thời điểm trình:</strong> {fmtDateTime(hs.trinhLuc)}</div>
      </div>

      <div>
        <div style={{ fontWeight: 700, color: "#1e4e79", marginBottom: 3 }}>
          {kh ? "Nội dung chi tiết kế hoạch:" : "Nội dung chi tiết công việc đột xuất:"}
        </div>
        <div
          style={{
            background: "#f8fafc",
            border: "1px solid #cbd5e1",
            borderRadius: 3,
            padding: "7px 10px",
            whiteSpace: "pre-wrap",
            lineHeight: 1.45,
          }}
        >
          {(kh ? kh.noiDung : cv?.noiDung)?.trim() || "(Chưa có nội dung chi tiết)"}
        </div>
      </div>

      {kh && (
        <div>
          <div style={{ fontWeight: 700, color: "#1e4e79", marginBottom: 3 }}>
            Các công việc triển khai trong kế hoạch ({tasks.length}):
          </div>
          {tasks.length === 0 ? (
            <div style={{ color: "#6b7280", fontStyle: "italic" }}>Chưa có công việc con.</div>
          ) : (
            <div style={{ maxHeight: 170, overflowY: "auto", border: "1px solid #cbd5e1" }}>
              <table className="qt-table">
                <thead>
                  <tr>
                    <th>Số CV</th>
                    <th>Tên công việc</th>
                    <th>Đơn vị QL</th>
                    <th>Thời gian</th>
                    <th>Chế độ</th>
                    <th>Nội dung</th>
                  </tr>
                </thead>
                <tbody>
                  {tasks.map((t) => (
                    <tr key={t.maCongViec}>
                      <td className="td-bold">{t.soCongViec}</td>
                      <td>{t.tenCongViec}</td>
                      <td>{tenDonViDayDu(state, t.maDonViQuanLy)}</td>
                      <td className="td-center">{fmtDateTime(t.batDau)} - {fmtDateTime(t.ketThuc)}</td>
                      <td className="td-center">{formatCheDoDanhGia(t.cheDoDanhGia)}</td>
                      <td>{t.noiDung}</td>
                    </tr>
                  ))}
                </tbody>
              </table>
            </div>
          )}
        </div>
      )}
    </div>
  );
}

export function ChiTietHoSoModal({ state, maHoSo, isFinal, onSelectAction, onClose }) {
  const historyRows = lichSuCuaHoSo(state, maHoSo);
  return (
    <ModalDialog
      title={`Chi tiết nội dung hồ sơ #${maHoSo}`}
      wide
      onClose={onClose}
      footer={
        <>
          {!isFinal && onSelectAction && (
            <>
              <ActionButton icon="/icons/send.png" onClick={() => onSelectAction("TIEPNHAN")}>Tiếp nhận</ActionButton>
              <ActionButton icon="/icons/check_green.png" variant="primary" onClick={() => onSelectAction("DUYET")}>Phê duyệt</ActionButton>
              <ActionButton icon="/icons/delete.png" onClick={() => onSelectAction("TUCHOI")}>Từ chối</ActionButton>
            </>
          )}
          <ActionButton onClick={onClose}>Đóng</ActionButton>
        </>
      }
    >
      <div style={{ display: "flex", flexDirection: "column", gap: 10 }}>
        <HoSoNoiDungPanel state={state} maHoSo={maHoSo} />
        <div>
          <div style={{ fontWeight: 700, color: "#1e4e79", marginBottom: 4 }}>Lịch sử duyệt ({historyRows.length} bước):</div>
          <div style={{ maxHeight: 140, overflowY: "auto", border: "1px solid #cbd5e1" }}>
            <table className="qt-table">
              <thead>
                <tr>
                  <th>Bước</th>
                  <th>Đơn vị xử lý</th>
                  <th>Người xử lý</th>
                  <th>Hành động</th>
                  <th>Thời điểm</th>
                  <th>Ý kiến</th>
                </tr>
              </thead>
              <tbody>
                {historyRows.length === 0 ? (
                  <tr><td colSpan={6} className="empty-row">Chưa có bước xử lý nào.</td></tr>
                ) : (
                  historyRows.map((h) => (
                    <tr key={h.soBuoc}>
                      <td className="td-center">{h.soBuoc}</td>
                      <td>{tenDonViDayDu(state, h.maDonViXuLy)}</td>
                      <td>{tenNguoiDungTaiKhoan(state, h.maNguoiXuLy)}</td>
                      <td className="td-center">{formatHanhDongDuyet(h.hanhDong)}</td>
                      <td className="td-center">{fmtDateTime(h.thoiDiem)}</td>
                      <td>{h.yKien}</td>
                    </tr>
                  ))
                )}
              </tbody>
            </table>
          </div>
        </div>
      </div>
    </ModalDialog>
  );
}

export function XuLyHoSoModal({ state, maHoSo, initialAction = "TIEPNHAN", onSubmit, onClose }) {
  const st = trangThaiHoSoCuaHoSo(state, maHoSo);
  const isDecided = st.hanhDongCuoi === "DUYET" || st.hanhDongCuoi === "TUCHOI";
  const waitDvId = isDecided ? (st.maDonViXuLy || 1) : (st.maDonViDangCho || 1);
  const dvXuLy = findDonVi(state, waitDvId);
  const parentDv = dvXuLy?.maDonViCha ? findDonVi(state, dvXuLy.maDonViCha) : null;

  const defaultAction = isDecided
    ? (st.hanhDongCuoi === "DUYET" ? "TUCHOI" : "DUYET")
    : initialAction;
  const [hanhDong, setHanhDong] = useState(defaultAction);
  const [yKien, setYKien] = useState("");
  const [err, setErr] = useState("");

  const handleSave = async () => {
    const maDonViNhan = hanhDong === "CHUYEN" ? (parentDv?.maDonVi || null) : null;
    const res = await onSubmit(maHoSo, waitDvId, hanhDong, maDonViNhan, yKien);
    if (!res?.ok) setErr(res?.message || "Thao tác thất bại.");
  };

  return (
    <ModalDialog
      title={isDecided ? `Sửa quyết định hồ sơ #${maHoSo}` : `Xử lý / Phê duyệt hồ sơ #${maHoSo}`}
      wide
      onClose={onClose}
      footer={
        <>
          <ActionButton icon="/icons/send.png" variant="primary" onClick={handleSave}>Xác nhận xử lý</ActionButton>
          <ActionButton onClick={onClose}>Hủy bỏ</ActionButton>
        </>
      }
    >
      {err && <div className="warn-banner">{err}</div>}
      <HoSoNoiDungPanel state={state} maHoSo={maHoSo} />
      <hr style={{ border: "none", borderTop: "1px solid #d1d5db", margin: "10px 0" }} />
      <div className="form-grid">
        <label className="form-label">Đơn vị đang xử lý:</label>
        <strong>{tenDonViDayDu(state, waitDvId)}</strong>
        <label className="form-label">Hành động (*):</label>
        <select className="qt-select" value={hanhDong} onChange={(e) => setHanhDong(e.target.value)}>
          {!isDecided && <option value="TIEPNHAN">Tiếp nhận hồ sơ</option>}
          {!isDecided && <option value="CHUYEN">Chuyển cấp trên trực tiếp</option>}
          <option value="DUYET">Phê duyệt hồ sơ</option>
          <option value="TUCHOI">Từ chối hồ sơ</option>
        </select>
        <label className="form-label">Đơn vị nhận (khi chuyển):</label>
        <select className="qt-select" disabled={hanhDong !== "CHUYEN"}>
          {parentDv ? (
            <option value={parentDv.maDonVi}>{tenDonViDayDu(state, parentDv.maDonVi)}</option>
          ) : (
            <option value="">-- Không có đơn vị cha --</option>
          )}
        </select>
        <label className="form-label">Ý kiến xử lý:</label>
        <textarea className="qt-textarea" value={yKien} onChange={(e) => setYKien(e.target.value)} />
      </div>
    </ModalDialog>
  );
}

export function BaoCaoTapTheModal({ state, maCongViec, maDonVi, onSubmit, onClose }) {
  const cv = findCongViec(state, maCongViec);
  const [thucTeLuc, setThucTeLuc] = useState(`${state.systemDate}T17:00`);
  const [ketQua, setKetQua] = useState("HOAN_THANH");
  const [lyDo, setLyDo] = useState("");
  const [noiDung, setNoiDung] = useState("");
  const [err, setErr] = useState("");

  const handleSave = async () => {
    const res = await onSubmit(maCongViec, maDonVi, thucTeLuc, ketQua, lyDo, noiDung);
    if (!res?.ok) setErr(res?.message || "Thao tác thất bại.");
  };

  return (
    <ModalDialog
      title="Nộp báo cáo tập thể (Append-only)"
      onClose={onClose}
      footer={
        <>
          <ActionButton icon="/icons/report_group.png" variant="primary" onClick={handleSave}>Nộp báo cáo</ActionButton>
          <ActionButton onClick={onClose}>Hủy bỏ</ActionButton>
        </>
      }
    >
      {err && <div className="warn-banner">{err}</div>}
      <div className="form-grid">
        <label className="form-label">Thông tin:</label>
        <strong>{cv?.soCongViec} - {tenDonViDayDu(state, maDonVi)}</strong>
        <label className="form-label">Thời điểm thực tế (*):</label>
        <input type="datetime-local" className="qt-input" value={thucTeLuc} onChange={(e) => setThucTeLuc(e.target.value)} />
        <label className="form-label">Kết quả (*):</label>
        <select className="qt-select" value={ketQua} onChange={(e) => setKetQua(e.target.value)}>
          <option value="HOAN_THANH">Hoàn thành</option>
          <option value="DANG_LAM">Đang thực hiện</option>
          <option value="KHONG_HOAN_THANH">Không hoàn thành</option>
        </select>
        <label className="form-label">Lý do:</label>
        <textarea className="qt-textarea" placeholder="Bắt buộc nếu Không hoàn thành..." value={lyDo} onChange={(e) => setLyDo(e.target.value)} />
        <label className="form-label">Nội dung báo cáo:</label>
        <textarea className="qt-textarea" value={noiDung} onChange={(e) => setNoiDung(e.target.value)} />
      </div>
    </ModalDialog>
  );
}

export function ThamGiaThucTeModal({ state, maBaoCao, onSubmit, onClose }) {
  const [filter, setFilter] = useState("");
  const filteredQns = useMemo(() => {
    const k = filter.trim().toLowerCase();
    return state.quanNhans.filter((q) => q.hoatDong && (!k || q.soHieu.toLowerCase().includes(k) || q.hoTen.toLowerCase().includes(k)));
  }, [state, filter]);

  const [maQuanNhan, setMaQuanNhan] = useState(filteredQns[0]?.maQuanNhan || 1);
  const [trangThai, setTrangThai] = useState("COMAT");
  const [lyDo, setLyDo] = useState("");
  const [err, setErr] = useState("");

  const activeQnId = Number(maQuanNhan) || filteredQns[0]?.maQuanNhan || 1;
  const handleSave = async () => {
    const res = await onSubmit(maBaoCao, activeQnId, trangThai, lyDo);
    if (!res?.ok) setErr(res?.message || "Thao tác thất bại.");
  };

  return (
    <ModalDialog
      title={`Ghi nhận tham gia thực tế (Báo cáo #${maBaoCao})`}
      onClose={onClose}
      footer={
        <>
          <ActionButton icon="/icons/check_green.png" variant="primary" onClick={handleSave}>Ghi nhận</ActionButton>
          <ActionButton onClick={onClose}>Hủy bỏ</ActionButton>
        </>
      }
    >
      {err && <div className="warn-banner">{err}</div>}
      <div className="form-grid">
        <label className="form-label">Tìm quân nhân:</label>
        <input className="qt-input" placeholder="Tìm số hiệu hoặc họ tên..." value={filter} onChange={(e) => setFilter(e.target.value)} />
        <label className="form-label">Quân nhân (*):</label>
        <select className="qt-select" value={activeQnId} onChange={(e) => setMaQuanNhan(Number(e.target.value))}>
          {filteredQns.slice(0, 100).map((q) => <option key={q.maQuanNhan} value={q.maQuanNhan}>{q.soHieu} - {q.hoTen}</option>)}
        </select>
        <label className="form-label">Trạng thái (*):</label>
        <select className="qt-select" value={trangThai} onChange={(e) => setTrangThai(e.target.value)}>
          <option value="COMAT">Có mặt</option>
          <option value="VANG">Vắng</option>
          <option value="MIEN">Miễn</option>
        </select>
        <label className="form-label">Lý do:</label>
        <input className="qt-input" placeholder="Bắt buộc nếu Vắng hoặc Miễn..." value={lyDo} onChange={(e) => setLyDo(e.target.value)} />
      </div>
    </ModalDialog>
  );
}

export function NhanXetCaNhanModal({ state, maBaoCao, onSubmit, onClose }) {
  const tgs = state.thamGiaThucTes.filter((t) => t.maBaoCao === maBaoCao);
  const [maQuanNhan, setMaQuanNhan] = useState(tgs[0]?.maQuanNhan || 0);
  const [loai, setLoai] = useState("TICHCUC");
  const [noiDung, setNoiDung] = useState("");
  const [err, setErr] = useState("");

  const handleSave = async () => {
    const res = await onSubmit(maBaoCao, Number(maQuanNhan), loai, noiDung);
    if (!res?.ok) setErr(res?.message || "Thao tác thất bại.");
  };

  return (
    <ModalDialog
      title={`Nhận xét cá nhân (Báo cáo #${maBaoCao})`}
      onClose={onClose}
      footer={
        <>
          <ActionButton icon="/icons/check_green.png" variant="primary" onClick={handleSave}>Lưu nhận xét</ActionButton>
          <ActionButton onClick={onClose}>Hủy bỏ</ActionButton>
        </>
      }
    >
      {err && <div className="warn-banner">{err}</div>}
      <div className="form-grid">
        <label className="form-label">Quân nhân (*):</label>
        <select className="qt-select" value={maQuanNhan} onChange={(e) => setMaQuanNhan(Number(e.target.value))}>
          {tgs.map((t) => {
            const q = state.quanNhans.find((x) => x.maQuanNhan === t.maQuanNhan);
            return <option key={t.maQuanNhan} value={t.maQuanNhan}>{q?.soHieu} - {q?.hoTen}</option>;
          })}
        </select>
        <label className="form-label">Phân loại (*):</label>
        <select className="qt-select" value={loai} onChange={(e) => setLoai(e.target.value)}>
          <option value="TICHCUC">Tích cực</option>
          <option value="CANRUTKINHNGHIEM">Cần rút kinh nghiệm</option>
        </select>
        <label className="form-label">Nội dung nhận xét (*):</label>
        <textarea className="qt-textarea" value={noiDung} onChange={(e) => setNoiDung(e.target.value)} />
      </div>
    </ModalDialog>
  );
}

export function BaoCaoCaNhanModal({ state, maViecNho, maQuanNhan, onSubmit, onClose }) {
  const vn = findViecNho(state, maViecNho);
  const qn = state.quanNhans.find((q) => q.maQuanNhan === maQuanNhan);
  const [thucTeLuc, setThucTeLuc] = useState(`${state.systemDate}T17:00`);
  const [ketQua, setKetQua] = useState("HOAN_THANH");
  const [lyDo, setLyDo] = useState("");
  const [noiDung, setNoiDung] = useState("");
  const [err, setErr] = useState("");

  const handleSave = async () => {
    const res = await onSubmit(maViecNho, maQuanNhan, thucTeLuc, ketQua, lyDo, noiDung);
    if (!res?.ok) setErr(res?.message || "Thao tác thất bại.");
  };

  return (
    <ModalDialog
      title="Nộp báo cáo cá nhân (Append-only)"
      onClose={onClose}
      footer={
        <>
          <ActionButton icon="/icons/report_group.png" variant="primary" onClick={handleSave}>Nộp báo cáo</ActionButton>
          <ActionButton onClick={onClose}>Hủy bỏ</ActionButton>
        </>
      }
    >
      {err && <div className="warn-banner">{err}</div>}
      <div className="form-grid">
        <label className="form-label">Thông tin:</label>
        <strong>{vn?.tenViecNho} - {qn?.hoTen} ({qn?.soHieu})</strong>
        <label className="form-label">Thời điểm thực tế (*):</label>
        <input type="datetime-local" className="qt-input" value={thucTeLuc} onChange={(e) => setThucTeLuc(e.target.value)} />
        <label className="form-label">Kết quả (*):</label>
        <select className="qt-select" value={ketQua} onChange={(e) => setKetQua(e.target.value)}>
          <option value="HOAN_THANH">Hoàn thành</option>
          <option value="DANG_LAM">Đang thực hiện</option>
          <option value="KHONG_HOAN_THANH">Không hoàn thành</option>
        </select>
        <label className="form-label">Lý do:</label>
        <textarea className="qt-textarea" placeholder="Bắt buộc nếu Không hoàn thành..." value={lyDo} onChange={(e) => setLyDo(e.target.value)} />
        <label className="form-label">Nội dung báo cáo:</label>
        <textarea className="qt-textarea" value={noiDung} onChange={(e) => setNoiDung(e.target.value)} />
      </div>
    </ModalDialog>
  );
}

export function DanhGiaModal({ state, isCollective, maBaoCaoId, onSubmit, onClose }) {
  const bcTT = isCollective ? findBaoCaoTapThe(state, maBaoCaoId) : null;
  const bcCN = !isCollective ? findBaoCaoCaNhan(state, maBaoCaoId) : null;
  const vnCN = bcCN ? findViecNho(state, bcCN.maViecNho) : null;
  const cv = bcTT ? findCongViec(state, bcTT.maCongViec) : vnCN ? findCongViec(state, vnCN.maCongViec) : null;
  const isChatLuong = cv?.cheDoDanhGia === "CHATLUONG";

  const candidateIds = new Set();
  if (bcTT && cv) {
    layToTienDonVi(state, bcTT.maDonVi).forEach((id) => candidateIds.add(id));
    layToTienDonVi(state, cv.maDonViQuanLy).forEach((id) => candidateIds.add(id));
  } else if (vnCN && cv) {
    layToTienDonVi(state, vnCN.maDonVi).forEach((id) => candidateIds.add(id));
    layToTienDonVi(state, cv.maDonViQuanLy).forEach((id) => candidateIds.add(id));
  }
  const evalUnits = Array.from(candidateIds);

  const [maDonViDanhGia, setMaDonViDanhGia] = useState(evalUnits[0] || 1);
  const [hoanThanh, setHoanThanh] = useState(true);
  const [maMuc, setMaMuc] = useState(state.mucDanhGias[0]?.maMuc || 1);
  const [lyDo, setLyDo] = useState("");
  const [nhanXet, setNhanXet] = useState("");
  const [err, setErr] = useState("");

  const handleSave = async () => {
    const res = await onSubmit(
      maBaoCaoId,
      Number(maDonViDanhGia),
      hoanThanh,
      hoanThanh && isChatLuong ? Number(maMuc) : null,
      hoanThanh ? "" : lyDo,
      nhanXet
    );
    if (!res?.ok) setErr(res?.message || "Thao tác thất bại.");
  };

  return (
    <ModalDialog
      title={isCollective ? "Đánh giá kết quả tập thể" : "Đánh giá kết quả cá nhân"}
      onClose={onClose}
      footer={
        <>
          <ActionButton icon="/icons/star_eval.png" variant="primary" onClick={handleSave}>Lưu đánh giá</ActionButton>
          <ActionButton onClick={onClose}>Hủy bỏ</ActionButton>
        </>
      }
    >
      {err && <div className="warn-banner">{err}</div>}
      <div className="form-grid">
        <label className="form-label">Đối tượng:</label>
        <strong>{cv?.soCongViec} - {cv?.tenCongViec} ({isChatLuong ? "Chất lượng" : "Xác nhận"})</strong>
        <label className="form-label">Đơn vị đánh giá (*):</label>
        <select className="qt-select" value={maDonViDanhGia} onChange={(e) => setMaDonViDanhGia(Number(e.target.value))}>
          {evalUnits.map((id) => <option key={id} value={id}>{tenDonViDayDu(state, id)}</option>)}
        </select>
        <label className="form-label">Kết quả (*):</label>
        <select className="qt-select" value={hoanThanh ? "1" : "0"} onChange={(e) => setHoanThanh(e.target.value === "1")}>
          <option value="1">Hoàn thành</option>
          <option value="0">Không hoàn thành</option>
        </select>
        <label className="form-label">Mức chất lượng:</label>
        <select className="qt-select" disabled={!hoanThanh || !isChatLuong} value={maMuc} onChange={(e) => setMaMuc(Number(e.target.value))}>
          {state.mucDanhGias.map((m) => <option key={m.maMuc} value={m.maMuc}>{m.tenMuc}</option>)}
        </select>
        <label className="form-label">Lý do không hoàn thành:</label>
        <textarea className="qt-textarea" disabled={hoanThanh} placeholder="Bắt buộc nếu Không hoàn thành..." value={lyDo} onChange={(e) => setLyDo(e.target.value)} />
        <label className="form-label">Nhận xét:</label>
        <textarea className="qt-textarea" value={nhanXet} onChange={(e) => setNhanXet(e.target.value)} />
      </div>
    </ModalDialog>
  );
}
