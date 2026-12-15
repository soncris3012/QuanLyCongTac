import React, { useState } from "react";
import { ModalDialog } from "../components/ModalDialog.jsx";
import ActionButton from "../components/ActionButton.jsx";
import {
  buildDonViOptions,
  congViecsCuaKeHoach,
  findCongViec,
  findKeHoach,
  fmtDateTime,
  formatCheDoDanhGia,
  isDonViVisible,
  isKeHoachFrozen,
  isKeHoachVisible,
  isTopCommander,
  layToTienDonVi,
  nextSoCongViec,
  nextSoKeHoach,
  tenDonViDayDu,
  tenNguoiDungTaiKhoan,
  trangThaiHoSoCuaKeHoach,
} from "../data/mockRepository.js";

export function KeHoachModal({ state, editItem = null, onSubmit, onClose }) {
  const dvOpts = buildDonViOptions(state, { includeAll: false, onlyBattalionAndCompany: true, activeOnly: true });
  const existingTk = editItem ? state.trienKhais.find((t) => t.maKeHoach === editItem.maKeHoach) : null;

  const [soKeHoach, setSoKeHoach] = useState(editItem?.soKeHoach || nextSoKeHoach(state));
  const [tenKeHoach, setTenKeHoach] = useState(editItem?.tenKeHoach || "");
  const [maDonViLap, setMaDonViLap] = useState(editItem?.maDonViLap || dvOpts[0]?.value || 1);
  const [trienKhaiKey, setTrienKhaiKey] = useState(
    existingTk ? `${existingTk.maCongViecGoc}:${existingTk.maDonViNhan}` : ""
  );
  const [batDau, setBatDau] = useState(editItem?.batDau || `${state.systemDate}T07:00`);
  const [ketThuc, setKetThuc] = useState(editItem?.ketThuc || `${state.systemDate}T17:00`);
  const [noiDung, setNoiDung] = useState(editItem?.noiDung || "");
  const [err, setErr] = useState("");

  const handleSave = async () => {
    let tkPair = null;
    if (trienKhaiKey) {
      const [cvId, dvId] = trienKhaiKey.split(":").map(Number);
      tkPair = { maCongViecGoc: cvId, maDonViNhan: dvId };
    }
    const res = await onSubmit(
      {
        ...(editItem || {}),
        soKeHoach,
        tenKeHoach,
        maDonViLap: Number(maDonViLap),
        batDau,
        ketThuc,
        noiDung,
      },
      tkPair
    );
    if (!res?.ok) setErr(res?.message || "Lưu kế hoạch thất bại.");
  };

  return (
    <ModalDialog
      title={editItem ? "Chỉnh sửa kế hoạch công tác" : "Lập kế hoạch công tác mới"}
      onClose={onClose}
      footer={
        <>
          <ActionButton icon="/icons/check_green.png" variant="primary" onClick={handleSave}>Lưu kế hoạch</ActionButton>
          <ActionButton onClick={onClose}>Hủy bỏ</ActionButton>
        </>
      }
    >
      {err && <div className="warn-banner">{err}</div>}
      <div className="form-grid">
        <label className="form-label">Số kế hoạch (*):</label>
        <input className="qt-input" value={soKeHoach} onChange={(e) => setSoKeHoach(e.target.value)} />
        <label className="form-label">Tên kế hoạch (*):</label>
        <input className="qt-input" value={tenKeHoach} onChange={(e) => setTenKeHoach(e.target.value)} />
        <label className="form-label">Đơn vị lập (*):</label>
        <select className="qt-select" value={maDonViLap} onChange={(e) => setMaDonViLap(Number(e.target.value))}>
          {dvOpts.map((o) => <option key={o.value} value={o.value}>{o.label}</option>)}
        </select>
        <label className="form-label">Triển khai từ công việc:</label>
        <select className="qt-select" value={trienKhaiKey} onChange={(e) => setTrienKhaiKey(e.target.value)}>
          <option value="">-- Không (Kế hoạch độc lập) --</option>
          {state.phanCongDonVis.filter((pc) => isDonViVisible(state, pc.maDonVi)).map((pc) => {
            const cv = findCongViec(state, pc.maCongViec);
            return (
              <option key={`${pc.maCongViec}:${pc.maDonVi}`} value={`${pc.maCongViec}:${pc.maDonVi}`}>
                {cv?.soCongViec} - {cv?.tenCongViec} ({tenDonViDayDu(state, pc.maDonVi)})
              </option>
            );
          })}
        </select>
        <label className="form-label">Thời gian bắt đầu (*):</label>
        <input type="datetime-local" className="qt-input" value={batDau} onChange={(e) => setBatDau(e.target.value)} />
        <label className="form-label">Thời gian kết thúc (*):</label>
        <input type="datetime-local" className="qt-input" value={ketThuc} onChange={(e) => setKetThuc(e.target.value)} />
        <label className="form-label">Nội dung kế hoạch:</label>
        <textarea className="qt-textarea" value={noiDung} onChange={(e) => setNoiDung(e.target.value)} />
      </div>
    </ModalDialog>
  );
}

export function CongViecModal({ state, editItem = null, onSubmit, onClose }) {
  const dvOpts = buildDonViOptions(state, { includeAll: false, onlyBattalionAndCompany: false, activeOnly: true });
  const unfrozenPlans = state.keHoachs.filter(
    (k) => isKeHoachVisible(state, k) && (!isKeHoachFrozen(state, k.maKeHoach) || isTopCommander(state) || editItem?.maKeHoach === k.maKeHoach)
  );

  const [soCongViec, setSoCongViec] = useState(editItem?.soCongViec || nextSoCongViec(state));
  const [tenCongViec, setTenCongViec] = useState(editItem?.tenCongViec || "");
  const [loai, setLoai] = useState(editItem?.loai || "KEHOACH");
  const [maKeHoach, setMaKeHoach] = useState(editItem?.maKeHoach || unfrozenPlans[0]?.maKeHoach || "");
  const [maDonViQuanLy, setMaDonViQuanLy] = useState(editItem?.maDonViQuanLy || dvOpts[0]?.value || 1);
  const [cheDoDanhGia, setCheDoDanhGia] = useState(editItem?.cheDoDanhGia || "CHATLUONG");
  const [batDau, setBatDau] = useState(editItem?.batDau || `${state.systemDate}T08:00`);
  const [ketThuc, setKetThuc] = useState(editItem?.ketThuc || `${state.systemDate}T11:30`);
  const [noiDung, setNoiDung] = useState(editItem?.noiDung || "");
  const [err, setErr] = useState("");

  const handleSave = async () => {
    const res = await onSubmit({
      ...(editItem || {}),
      soCongViec,
      tenCongViec,
      loai,
      maKeHoach: loai === "KEHOACH" ? Number(maKeHoach) || null : null,
      maDonViQuanLy: Number(maDonViQuanLy),
      cheDoDanhGia,
      batDau,
      ketThuc,
      noiDung,
    });
    if (!res?.ok) setErr(res?.message || "Lưu công việc thất bại.");
  };

  return (
    <ModalDialog
      title={editItem ? "Chỉnh sửa công việc" : "Thêm công việc mới"}
      onClose={onClose}
      footer={
        <>
          <ActionButton icon="/icons/add.png" variant="primary" onClick={handleSave}>
            {editItem ? "Lưu cập nhật" : "Thêm công việc"}
          </ActionButton>
          <ActionButton onClick={onClose}>Hủy bỏ</ActionButton>
        </>
      }
    >
      {err && <div className="warn-banner">{err}</div>}
      <div className="form-grid">
        <label className="form-label">Số công việc (*):</label>
        <input className="qt-input" value={soCongViec} onChange={(e) => setSoCongViec(e.target.value)} />
        <label className="form-label">Tên công việc (*):</label>
        <input className="qt-input" value={tenCongViec} onChange={(e) => setTenCongViec(e.target.value)} />
        <label className="form-label">Loại công việc (*):</label>
        <select className="qt-select" value={loai} disabled={Boolean(editItem)} onChange={(e) => setLoai(e.target.value)}>
          <option value="KEHOACH">Theo kế hoạch</option>
          <option value="DOTXUAT">Đột xuất (trình hồ sơ độc lập)</option>
          {editItem?.loai === "THUONGXUYEN" && <option value="THUONGXUYEN">Thường xuyên</option>}
        </select>
        <label className="form-label">Thuộc kế hoạch:</label>
        <select
          className="qt-select"
          disabled={loai !== "KEHOACH"}
          value={maKeHoach}
          onChange={(e) => setMaKeHoach(Number(e.target.value))}
        >
          {unfrozenPlans.map((k) => (
            <option key={k.maKeHoach} value={k.maKeHoach}>{k.soKeHoach} - {k.tenKeHoach}</option>
          ))}
        </select>
        <label className="form-label">Đơn vị quản lý (*):</label>
        <select className="qt-select" value={maDonViQuanLy} onChange={(e) => setMaDonViQuanLy(Number(e.target.value))}>
          {dvOpts.map((o) => <option key={o.value} value={o.value}>{o.label}</option>)}
        </select>
        <label className="form-label">Chế độ đánh giá (*):</label>
        <select className="qt-select" value={cheDoDanhGia} onChange={(e) => setCheDoDanhGia(e.target.value)}>
          <option value="XACNHAN">Xác nhận</option>
          <option value="CHATLUONG">Chất lượng</option>
        </select>
        <label className="form-label">Bắt đầu (*):</label>
        <input type="datetime-local" className="qt-input" value={batDau} onChange={(e) => setBatDau(e.target.value)} />
        <label className="form-label">Kết thúc (*):</label>
        <input type="datetime-local" className="qt-input" value={ketThuc} onChange={(e) => setKetThuc(e.target.value)} />
        <label className="form-label">Nội dung công việc:</label>
        <textarea className="qt-textarea" value={noiDung} onChange={(e) => setNoiDung(e.target.value)} />
      </div>
    </ModalDialog>
  );
}

export function MauCongViecModal({ editItem = null, onSubmit, onClose }) {
  const [tenMau, setTenMau] = useState(editItem?.tenMau || "");
  const [noiDungMau, setNoiDungMau] = useState(editItem?.noiDungMau || "");
  const [cheDoDanhGia, setCheDoDanhGia] = useState(editItem?.cheDoDanhGia || "XACNHAN");
  const [err, setErr] = useState("");

  const handleSave = async () => {
    const res = await onSubmit({ ...(editItem || {}), tenMau, noiDungMau, cheDoDanhGia });
    if (!res?.ok) setErr(res?.message || "Lưu mẫu công việc thất bại.");
  };

  return (
    <ModalDialog
      title={editItem ? "Sửa mẫu công việc" : "Thêm mẫu công việc mới"}
      onClose={onClose}
      footer={
        <>
          <ActionButton icon="/icons/add.png" variant="primary" onClick={handleSave}>
            {editItem ? "Cập nhật mẫu" : "Thêm mẫu"}
          </ActionButton>
          <ActionButton onClick={onClose}>Hủy bỏ</ActionButton>
        </>
      }
    >
      {err && <div className="warn-banner">{err}</div>}
      <div className="form-grid">
        <label className="form-label">Tên mẫu (*):</label>
        <input className="qt-input" value={tenMau} onChange={(e) => setTenMau(e.target.value)} />
        <label className="form-label">Nội dung mẫu (*):</label>
        <textarea className="qt-textarea" value={noiDungMau} onChange={(e) => setNoiDungMau(e.target.value)} />
        <label className="form-label">Chế độ đánh giá (*):</label>
        <div className="radio-group">
          <label className="radio-label">
            <input type="radio" checked={cheDoDanhGia === "XACNHAN"} onChange={() => setCheDoDanhGia("XACNHAN")} /> Xác nhận
          </label>
          <label className="radio-label">
            <input type="radio" checked={cheDoDanhGia === "CHATLUONG"} onChange={() => setCheDoDanhGia("CHATLUONG")} /> Chất lượng
          </label>
        </div>
      </div>
    </ModalDialog>
  );
}

export function LichDinhKyModal({ state, editItem = null, onSubmit, onClose }) {
  const dvOpts = buildDonViOptions(state, { includeAll: false, onlyBattalionAndCompany: false, activeOnly: true });
  const [maMau, setMaMau] = useState(editItem?.maMau || state.mauCongViecs[0]?.maMau || 1);
  const [maDonVi, setMaDonVi] = useState(editItem?.maDonVi || dvOpts[0]?.value || 1);
  const [thuTrongTuan, setThuTrongTuan] = useState(editItem?.thuTrongTuan || 1);
  const [gioBatDau, setGioBatDau] = useState(editItem?.gioBatDau || "19:00");
  const [gioKetThuc, setGioKetThuc] = useState(editItem?.gioKetThuc || "20:30");
  const [tuNgay, setTuNgay] = useState(editItem?.tuNgay || "2026-12-01");
  const [useDenNgay, setUseDenNgay] = useState(editItem ? Boolean(editItem.denNgay) : true);
  const [denNgay, setDenNgay] = useState(editItem?.denNgay || "2026-12-31");
  const [hoatDong, setHoatDong] = useState(editItem ? editItem.hoatDong : true);
  const [err, setErr] = useState("");

  const handleSave = async () => {
    const res = await onSubmit({
      ...(editItem || {}),
      maMau: Number(maMau),
      maDonVi: Number(maDonVi),
      thuTrongTuan: Number(thuTrongTuan),
      gioBatDau,
      gioKetThuc,
      tuNgay,
      denNgay: useDenNgay ? denNgay : null,
      hoatDong,
    });
    if (!res?.ok) setErr(res?.message || "Lưu lịch định kỳ thất bại.");
  };

  return (
    <ModalDialog
      title={editItem ? "Chỉnh sửa lịch định kỳ" : "Thêm lịch định kỳ"}
      onClose={onClose}
      footer={
        <>
          <ActionButton icon="/icons/add.png" variant="primary" onClick={handleSave}>
            {editItem ? "Lưu lịch" : "Thêm lịch"}
          </ActionButton>
          <ActionButton onClick={onClose}>Hủy bỏ</ActionButton>
        </>
      }
    >
      {err && <div className="warn-banner">{err}</div>}
      <div className="form-grid">
        <label className="form-label">Mẫu công việc (*):</label>
        <select className="qt-select" value={maMau} onChange={(e) => setMaMau(Number(e.target.value))}>
          {state.mauCongViecs.map((m) => <option key={m.maMau} value={m.maMau}>{m.tenMau}</option>)}
        </select>
        <label className="form-label">Đơn vị áp dụng (*):</label>
        <select className="qt-select" value={maDonVi} onChange={(e) => setMaDonVi(Number(e.target.value))}>
          {dvOpts.map((o) => <option key={o.value} value={o.value}>{o.label}</option>)}
        </select>
        <label className="form-label">Thứ trong tuần (*):</label>
        <select className="qt-select" value={thuTrongTuan} onChange={(e) => setThuTrongTuan(Number(e.target.value))}>
          <option value={1}>Thứ Hai</option>
          <option value={2}>Thứ Ba</option>
          <option value={3}>Thứ Tư</option>
          <option value={4}>Thứ Năm</option>
          <option value={5}>Thứ Sáu</option>
          <option value={6}>Thứ Bảy</option>
          <option value={7}>Chủ Nhật</option>
        </select>
        <label className="form-label">Giờ bắt đầu (*):</label>
        <input type="time" className="qt-input" value={gioBatDau} onChange={(e) => setGioBatDau(e.target.value)} />
        <label className="form-label">Giờ kết thúc (*):</label>
        <input type="time" className="qt-input" value={gioKetThuc} onChange={(e) => setGioKetThuc(e.target.value)} />
        <label className="form-label">Áp dụng từ ngày (*):</label>
        <input type="date" className="qt-input" value={tuNgay} onChange={(e) => setTuNgay(e.target.value)} />
        <label className="form-label">Ngày kết thúc:</label>
        <div style={{ display: "flex", gap: 6, alignItems: "center" }}>
          <input type="checkbox" checked={useDenNgay} onChange={(e) => setUseDenNgay(e.target.checked)} />
          <input type="date" className="qt-input" disabled={!useDenNgay} value={denNgay} onChange={(e) => setDenNgay(e.target.value)} style={{ flex: 1 }} />
        </div>
        <label className="form-label">Trạng thái:</label>
        <label style={{ display: "flex", alignItems: "center", gap: 6 }}>
          <input type="checkbox" checked={hoatDong} onChange={(e) => setHoatDong(e.target.checked)} />
          <span>Đang hoạt động</span>
        </label>
      </div>
    </ModalDialog>
  );
}

export function SinhLichModal({ state, onSubmit, onClose }) {
  const dvOpts = buildDonViOptions(state, { includeAll: false, onlyBattalionAndCompany: false, activeOnly: true });
  const [tuNgay, setTuNgay] = useState("2026-12-07");
  const [denNgay, setDenNgay] = useState("2026-12-13");
  const [maDonVi, setMaDonVi] = useState(0);
  const [tuDongGiao, setTuDongGiao] = useState(true);
  const [err, setErr] = useState("");

  const handleSave = async () => {
    const res = await onSubmit(tuNgay, denNgay, Number(maDonVi) || null, tuDongGiao);
    if (!res?.ok) setErr(res?.message || "Sinh công việc thất bại.");
  };

  return (
    <ModalDialog
      title="Sinh công việc từ lịch định kỳ"
      onClose={onClose}
      footer={
        <>
          <ActionButton icon="/icons/generate.png" variant="primary" onClick={handleSave}>Sinh công việc</ActionButton>
          <ActionButton onClick={onClose}>Hủy bỏ</ActionButton>
        </>
      }
    >
      {err && <div className="warn-banner">{err}</div>}
      <div className="form-grid">
        <label className="form-label">Từ ngày (*):</label>
        <input type="date" className="qt-input" value={tuNgay} onChange={(e) => setTuNgay(e.target.value)} />
        <label className="form-label">Đến ngày (*):</label>
        <input type="date" className="qt-input" value={denNgay} onChange={(e) => setDenNgay(e.target.value)} />
        <label className="form-label">Đơn vị áp dụng:</label>
        <select className="qt-select" value={maDonVi} onChange={(e) => setMaDonVi(Number(e.target.value))}>
          <option value={0}>-- Tất cả đơn vị có quyền --</option>
          {dvOpts.map((o) => <option key={o.value} value={o.value}>{o.label}</option>)}
        </select>
        <span />
        <label style={{ display: "flex", alignItems: "center", gap: 6 }}>
          <input type="checkbox" checked={tuDongGiao} onChange={(e) => setTuDongGiao(e.target.checked)} />
          <span>Tự động giao đơn vị chủ trì thực hiện</span>
        </label>
      </div>
    </ModalDialog>
  );
}

export function TrinhHoSoModal({ state, maKeHoach = null, maCongViec = null, onSubmit, onClose }) {
  const kh = maKeHoach ? findKeHoach(state, maKeHoach) : null;
  const cv = maCongViec ? findCongViec(state, maCongViec) : null;
  const sourceDvId = kh ? kh.maDonViLap : cv ? cv.maDonViQuanLy : 1;
  const ancestors = layToTienDonVi(state, sourceDvId);
  const [maDonViNhanDau, setMaDonViNhanDau] = useState(ancestors[0] || 1);
  const [err, setErr] = useState("");

  const handleSave = async () => {
    const res = await onSubmit(maKeHoach, maCongViec, Number(maDonViNhanDau));
    if (!res?.ok) setErr(res?.message || "Trình hồ sơ thất bại.");
  };

  return (
    <ModalDialog
      title="Trình hồ sơ đề xuất phê duyệt"
      onClose={onClose}
      footer={
        <>
          <ActionButton icon="/icons/send.png" variant="primary" onClick={handleSave}>Gửi trình hồ sơ</ActionButton>
          <ActionButton onClick={onClose}>Hủy bỏ</ActionButton>
        </>
      }
    >
      {err && <div className="warn-banner">{err}</div>}
      <div className="form-grid">
        <label className="form-label">Đối tượng trình:</label>
        <strong>{kh ? `Kế hoạch ${kh.soKeHoach} - ${kh.tenKeHoach}` : `Công việc đột xuất ${cv?.soCongViec} - ${cv?.tenCongViec}`}</strong>
        <label className="form-label">Đơn vị nhận đầu (*):</label>
        <select className="qt-select" value={maDonViNhanDau} onChange={(e) => setMaDonViNhanDau(Number(e.target.value))}>
          {ancestors.map((id) => (
            <option key={id} value={id}>{tenDonViDayDu(state, id)}</option>
          ))}
        </select>
      </div>
    </ModalDialog>
  );
}

export function ChiTietKeHoachModal({ state, kh, hoSo = null, canProcess = false, onTrinh, onXuLy, onClose }) {
  if (!kh) return null;
  const st = trangThaiHoSoCuaKeHoach(state, kh.maKeHoach);
  const frozen = isKeHoachFrozen(state, kh.maKeHoach);
  const tasks = congViecsCuaKeHoach(state, kh.maKeHoach);

  return (
    <ModalDialog
      title={`Chi tiết kế hoạch: ${kh.soKeHoach}`}
      wide
      onClose={onClose}
      footer={
        <>
          {!frozen && !isTopCommander(state) && onTrinh && (
            <ActionButton icon="/icons/send.png" variant="primary" onClick={() => onTrinh(kh.maKeHoach)}>
              Trình hồ sơ phê duyệt
            </ActionButton>
          )}
          {canProcess && hoSo && onXuLy && (
            <ActionButton icon="/icons/check_green.png" variant="primary" onClick={() => onXuLy(hoSo.maHoSo)}>
              Phê duyệt / Xử lý
            </ActionButton>
          )}
          <ActionButton onClick={onClose}>Đóng</ActionButton>
        </>
      }
    >
      <div style={{ display: "flex", flexDirection: "column", gap: 10 }}>
        <div className="info-banner" style={{ display: "grid", gridTemplateColumns: "1fr 1fr", gap: "4px 16px" }}>
          <div><strong>Số kế hoạch:</strong> {kh.soKeHoach}</div>
          <div><strong>Trạng thái hồ sơ:</strong> {st.tenTrangThaiHienThi}</div>
          <div style={{ gridColumn: "1 / -1" }}><strong>Tên kế hoạch:</strong> {kh.tenKeHoach}</div>
          <div><strong>Đơn vị lập:</strong> {tenDonViDayDu(state, kh.maDonViLap)}</div>
          <div><strong>Người lập:</strong> {tenNguoiDungTaiKhoan(state, kh.maNguoiLap)}</div>
          <div><strong>Thời gian:</strong> {fmtDateTime(kh.batDau)} → {fmtDateTime(kh.ketThuc)}</div>
          <div><strong>Ngày lập:</strong> {fmtDateTime(kh.nhapLuc)}</div>
        </div>

        <div>
          <div style={{ fontWeight: 700, color: "#1e4e79", marginBottom: 4 }}>Nội dung chi tiết kế hoạch:</div>
          <div
            style={{
              background: "#f8fafc",
              border: "1px solid #cbd5e1",
              borderRadius: 3,
              padding: "8px 10px",
              whiteSpace: "pre-wrap",
              lineHeight: 1.5,
              minHeight: 54,
            }}
          >
            {kh.noiDung?.trim() || "(Chưa có mô tả nội dung chi tiết)"}
          </div>
        </div>

        <div>
          <div style={{ fontWeight: 700, color: "#1e4e79", marginBottom: 4 }}>
            Danh sách công việc thuộc kế hoạch ({tasks.length}):
          </div>
          {tasks.length === 0 ? (
            <div style={{ color: "#6b7280", fontStyle: "italic", padding: "6px 0" }}>
              Kế hoạch này chưa có công việc con nào.
            </div>
          ) : (
            <div style={{ maxHeight: 220, overflowY: "auto", border: "1px solid #cbd5e1" }}>
              <table className="qt-table">
                <thead>
                  <tr>
                    <th>Số CV</th>
                    <th>Tên công việc</th>
                    <th>Đơn vị QL</th>
                    <th>Thời gian</th>
                    <th>Chế độ</th>
                    <th>Nội dung công việc</th>
                  </tr>
                </thead>
                <tbody>
                  {tasks.map((cv) => (
                    <tr key={cv.maCongViec}>
                      <td className="td-bold">{cv.soCongViec}</td>
                      <td>{cv.tenCongViec}</td>
                      <td>{tenDonViDayDu(state, cv.maDonViQuanLy)}</td>
                      <td className="td-center">{fmtDateTime(cv.batDau)}<br />{fmtDateTime(cv.ketThuc)}</td>
                      <td className="td-center">{formatCheDoDanhGia(cv.cheDoDanhGia)}</td>
                      <td>{cv.noiDung}</td>
                    </tr>
                  ))}
                </tbody>
              </table>
            </div>
          )}
        </div>
      </div>
    </ModalDialog>
  );
}
