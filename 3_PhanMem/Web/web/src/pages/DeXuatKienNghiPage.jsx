import React, { useMemo, useState } from "react";
import PaginationBar from "../components/PaginationBar.jsx";
import { ModalDialog } from "../components/ModalDialog.jsx";
import {
  coQuyenXuLyDeXuat,
  currentDonViId,
  findDonVi,
  fmtDateTime,
  tenNguoiDungTaiKhoan,
} from "../data/mockRepository.js";

function trangThaiLabel(st) {
  if (st === "DUYET") return { text: "Đã phê duyệt", cls: "badge-green" };
  if (st === "TUCHOI") return { text: "Từ chối", cls: "badge-red" };
  return { text: "Đang chờ", cls: "badge-amber" };
}

function nguoiTiepNhanText(state, maDonViNhan) {
  const qt = state.quaTrinhDonVis.find(
    (q) => q.maDonVi === maDonViNhan && q.denLuc == null && state.taiKhoans.some((t) => t.maQuanNhan === q.maQuanNhan && !t.khoa)
  );
  if (qt) {
    const tk = state.taiKhoans.find((t) => t.maQuanNhan === qt.maQuanNhan && !t.khoa);
    if (tk) return tenNguoiDungTaiKhoan(state, tk.maTaiKhoan);
  }
  const dv = findDonVi(state, maDonViNhan);
  return dv ? dv.tenDonVi : "";
}

export default function DeXuatKienNghiPage({ state, runAction, showAlert }) {
  const [keyword, setKeyword] = useState("");
  const [statusFilter, setStatusFilter] = useState("ALL");
  const [histFilter, setHistFilter] = useState("ALL");
  const [page, setPage] = useState(1);
  const [pageSize, setPageSize] = useState(20);
  const [selectedId, setSelectedId] = useState(null);
  const [modal, setModal] = useState(null); // "gui" | "xuly"
  const [noiDung, setNoiDung] = useState("");
  const [hanhDong, setHanhDong] = useState("DUYET");
  const [yKien, setYKien] = useState("");

  const dvHienTai = findDonVi(state, currentDonViId(state));
  const dvCha = dvHienTai?.maDonViCha ? findDonVi(state, dvHienTai.maDonViCha) : null;
  const canGuiDeXuat = Boolean(dvHienTai && dvHienTai.capDonVi !== "TIEUDOAN" && dvHienTai.maDonViCha != null);

  const list = useMemo(() => {
    const q = keyword.trim().toLowerCase();
    return [...(state.deXuatKienNghis || [])]
      .sort((a, b) => (b.thoiDiemDeXuat || "").localeCompare(a.thoiDiemDeXuat || "") || b.maDeXuat - a.maDeXuat)
      .filter((d) => {
        if (statusFilter !== "ALL" && d.trangThai !== statusFilter) return false;
        if (!q) return true;
        const dvNguon = findDonVi(state, d.maDonViDeXuat);
        return (
          (d.noiDungDeXuat || "").toLowerCase().includes(q) ||
          (d.yKienXuLy || "").toLowerCase().includes(q) ||
          (dvNguon?.kyHieu || "").toLowerCase().includes(q) ||
          (dvNguon?.tenDonVi || "").toLowerCase().includes(q)
        );
      });
  }, [state, keyword, statusFilter]);

  const totalPages = Math.max(1, Math.ceil(list.length / pageSize));
  const safePage = Math.min(page, totalPages);
  const pageRows = list.slice((safePage - 1) * pageSize, safePage * pageSize);

  const selectedDx = list.find((d) => d.maDeXuat === selectedId) || pageRows[0] || null;
  const canXuLySelected = Boolean(selectedDx && coQuyenXuLyDeXuat(state, selectedDx));

  const historyRows = useMemo(() => {
    return [...(state.lichSuXuLyDeXuats || [])]
      .sort((a, b) => (b.thoiDiem || "").localeCompare(a.thoiDiem || "") || b.maLichSu - a.maLichSu)
      .filter((l) => {
        if (histFilter !== "ALL" && l.hanhDong !== histFilter) return false;
        return true;
      });
  }, [state.lichSuXuLyDeXuats, histFilter]);

  const handleOpenGui = () => {
    setNoiDung("");
    setModal("gui");
  };

  const handleOpenXuLy = () => {
    if (!selectedDx) {
      showAlert("warning", "Chưa chọn dòng", "Vui lòng chọn một đề xuất kiến nghị cần xử lý.");
      return;
    }
    if (!coQuyenXuLyDeXuat(state, selectedDx)) {
      showAlert("warning", "Không có quyền xử lý", "Tài khoản hiện tại không có thẩm quyền phê duyệt/từ chối đề xuất này.");
      return;
    }
    setHanhDong(selectedDx.trangThai === "TUCHOI" ? "TUCHOI" : "DUYET");
    setYKien(selectedDx.yKienXuLy || "");
    setModal("xuly");
  };

  const submitGui = async (e) => {
    e.preventDefault();
    const res = await runAction("guiDeXuatKienNghi", noiDung);
    if (!res.ok) {
      showAlert("warning", "Không thể gửi đề xuất", res.message);
      return;
    }
    setModal(null);
    setSelectedId(res.createdId || null);
    showAlert("info", "Thành công", res.message);
  };

  const submitXuLy = async (e) => {
    e.preventDefault();
    if (!selectedDx) return;
    const res = await runAction("xuLyDeXuatKienNghi", selectedDx.maDeXuat, hanhDong, yKien);
    if (!res.ok) {
      showAlert("warning", "Không thể xử lý đề xuất", res.message);
      return;
    }
    setModal(null);
    showAlert("info", "Thành công", res.message);
  };

  return (
    <main className="content-area">
      <div className="page-header-row">
        <div className="page-title">ĐỀ XUẤT KIẾN NGHỊ</div>
        <div className="action-btn-group">
          <button
            type="button"
            className="btn-action"
            disabled={!canGuiDeXuat}
            title={canGuiDeXuat ? "Gửi ý kiến đề xuất lên cấp trên trực tiếp" : "Cấp Tiểu đoàn không sử dụng chức năng gửi đề xuất"}
            onClick={handleOpenGui}
          >
            <img src="/icons/add.png" alt="" className="btn-icon" />
            <span>Đề xuất kiến nghị</span>
          </button>
          <button
            type="button"
            className="btn-action"
            disabled={!canXuLySelected}
            title={canXuLySelected ? "Phê duyệt hoặc từ chối đề xuất đang chọn" : "Chỉ cấp Tiểu đoàn hoặc Đại đội (với đề xuất của Lớp trực thuộc) được xử lý"}
            onClick={handleOpenXuLy}
          >
            <img src="/icons/check_green.png" alt="" className="btn-icon" />
            <span>Xử lý (Duyệt / Từ chối)</span>
          </button>
        </div>
      </div>

      <div className="filter-bar">
        <label className="filter-label">Từ khóa:</label>
        <input
          className="qt-input"
          style={{ width: 220 }}
          placeholder="Nội dung đề xuất, đơn vị..."
          value={keyword}
          onChange={(e) => { setKeyword(e.target.value); setPage(1); }}
        />
        <label className="filter-label">Trạng thái:</label>
        <select
          className="qt-select"
          value={statusFilter}
          onChange={(e) => { setStatusFilter(e.target.value); setPage(1); }}
        >
          <option value="ALL">-- Tất cả --</option>
          <option value="MOI">Đang chờ</option>
          <option value="DUYET">Đã phê duyệt</option>
          <option value="TUCHOI">Từ chối</option>
        </select>
        <button type="button" className="btn-action" onClick={() => setPage(1)}>
          <img src="/icons/search.png" alt="" className="btn-icon" />
          <span>Tìm kiếm</span>
        </button>
      </div>

      <div className="split-vertical">
        <div className="split-top">
          <div className="table-scroll">
            <table className="data-table">
              <thead>
                <tr>
                  <th style={{ width: 32 }}>☐</th>
                  <th style={{ width: 72 }}>Mã ĐX</th>
                  <th style={{ width: 120 }}>Đơn vị đề xuất</th>
                  <th>Ý kiến đề xuất</th>
                  <th style={{ width: 125 }}>Thời điểm đề xuất</th>
                  <th style={{ width: 185 }}>Người tiếp nhận</th>
                  <th style={{ width: 110 }}>Trạng thái</th>
                  <th style={{ width: 210 }}>Ý kiến xử lý</th>
                </tr>
              </thead>
              <tbody>
                {pageRows.length === 0 ? (
                  <tr><td colSpan={8} style={{ textAlign: "center", padding: 14, color: "#64748b" }}>Không có đề xuất kiến nghị nào phù hợp.</td></tr>
                ) : pageRows.map((d) => {
                  const dvNguon = findDonVi(state, d.maDonViDeXuat);
                  const st = trangThaiLabel(d.trangThai);
                  const isSel = selectedDx?.maDeXuat === d.maDeXuat;
                  return (
                    <tr
                      key={d.maDeXuat}
                      className={isSel ? "row-selected" : ""}
                      onClick={() => setSelectedId(d.maDeXuat)}
                    >
                      <td style={{ textAlign: "center" }}>
                        <input type="checkbox" checked={isSel} onChange={() => setSelectedId(d.maDeXuat)} />
                      </td>
                      <td style={{ textAlign: "center", fontWeight: 700 }}>ĐX-{d.maDeXuat}</td>
                      <td>{dvNguon ? dvNguon.kyHieu : ""}</td>
                      <td>{d.noiDungDeXuat}</td>
                      <td style={{ textAlign: "center" }}>{fmtDateTime(d.thoiDiemDeXuat)}</td>
                      <td>{nguoiTiepNhanText(state, d.maDonViNhan)}</td>
                      <td style={{ textAlign: "center" }}><span className={st.cls}>{st.text}</span></td>
                      <td>{d.yKienXuLy || ""}</td>
                    </tr>
                  );
                })}
              </tbody>
            </table>
          </div>
          <PaginationBar
            page={safePage}
            pageSize={pageSize}
            totalItems={list.length}
            onPageChange={setPage}
            onPageSizeChange={(sz) => { setPageSize(sz); setPage(1); }}
          />
        </div>

        <div className="split-bottom">
          <div className="detail-tab-bar" style={{ justifyContent: "space-between", alignItems: "center", paddingRight: 8 }}>
            <div style={{ display: "flex", gap: 4 }}>
              <button type="button" className="detail-tab active">
                Lịch sử xử lý đề xuất ({historyRows.length})
              </button>
            </div>
            <div style={{ display: "flex", alignItems: "center", gap: 6 }}>
              <span style={{ fontSize: 12, color: "#334155" }}>Lọc kết quả:</span>
              <select className="qt-select" value={histFilter} onChange={(e) => setHistFilter(e.target.value)}>
                <option value="ALL">-- Tất cả --</option>
                <option value="DUYET">Đã phê duyệt</option>
                <option value="TUCHOI">Từ chối</option>
              </select>
            </div>
          </div>
          <div className="detail-tab-body" style={{ padding: 0 }}>
            <table className="data-table">
              <thead>
                <tr>
                  <th style={{ width: 65 }}>Bước</th>
                  <th style={{ width: 115 }}>Đơn vị đề xuất</th>
                  <th style={{ width: 185 }}>Người xử lý</th>
                  <th>Ý kiến đề xuất</th>
                  <th style={{ width: 105 }}>Trạng thái</th>
                  <th style={{ width: 125 }}>Thời điểm xử lý</th>
                  <th style={{ width: 220 }}>Ý kiến xử lý</th>
                </tr>
              </thead>
              <tbody>
                {historyRows.length === 0 ? (
                  <tr><td colSpan={7} style={{ textAlign: "center", padding: 10, color: "#64748b" }}>Chưa có lịch sử xử lý đề xuất.</td></tr>
                ) : historyRows.map((l) => {
                  const dx = (state.deXuatKienNghis || []).find((d) => d.maDeXuat === l.maDeXuat);
                  const dvNguon = dx ? findDonVi(state, dx.maDonViDeXuat) : null;
                  const st = trangThaiLabel(l.hanhDong);
                  return (
                    <tr key={l.maLichSu}>
                      <td style={{ textAlign: "center" }}>Lần {l.soBuoc}</td>
                      <td>{dvNguon ? dvNguon.kyHieu : ""}</td>
                      <td>{tenNguoiDungTaiKhoan(state, l.maNguoiXuLy)}</td>
                      <td>{dx?.noiDungDeXuat || ""}</td>
                      <td style={{ textAlign: "center" }}><span className={st.cls}>{st.text}</span></td>
                      <td style={{ textAlign: "center" }}>{fmtDateTime(l.thoiDiem)}</td>
                      <td>{l.yKien || ""}</td>
                    </tr>
                  );
                })}
              </tbody>
            </table>
          </div>
        </div>
      </div>

      {modal === "gui" && (
        <ModalDialog title="Gửi đề xuất kiến nghị" onClose={() => setModal(null)} width={520}>
          <form onSubmit={submitGui}>
            <div className="form-grid" style={{ gridTemplateColumns: "140px 1fr" }}>
              <label className="form-label">Đơn vị đề xuất:</label>
              <input className="qt-input" disabled value={dvHienTai ? `${dvHienTai.tenDonVi} (${dvHienTai.kyHieu})` : ""} />
              <label className="form-label">Đơn vị tiếp nhận:</label>
              <input className="qt-input" disabled value={dvCha ? `${dvCha.tenDonVi} (${dvCha.kyHieu})` : ""} />
              <label className="form-label">Nội dung đề xuất (*):</label>
              <textarea
                className="qt-textarea"
                rows={4}
                required
                placeholder="Nhập nội dung ý kiến, đề xuất kiến nghị gửi cấp trên..."
                value={noiDung}
                onChange={(e) => setNoiDung(e.target.value)}
              />
            </div>
            <div className="modal-footer">
              <button type="submit" className="btn-action">Gửi đề xuất</button>
              <button type="button" className="btn-action" onClick={() => setModal(null)}>Đóng</button>
            </div>
          </form>
        </ModalDialog>
      )}

      {modal === "xuly" && selectedDx && (
        <ModalDialog title={`Xử lý đề xuất ĐX-${selectedDx.maDeXuat}`} onClose={() => setModal(null)} width={520}>
          <form onSubmit={submitXuLy}>
            <div className="form-grid" style={{ gridTemplateColumns: "140px 1fr" }}>
              <label className="form-label">Đơn vị đề xuất:</label>
              <input className="qt-input" disabled value={findDonVi(state, selectedDx.maDonViDeXuat)?.tenDonVi || ""} />
              <label className="form-label">Nội dung đề xuất:</label>
              <textarea className="qt-textarea" rows={3} disabled value={selectedDx.noiDungDeXuat} />
              <label className="form-label">Quyết định (*):</label>
              <select className="qt-select" value={hanhDong} onChange={(e) => setHanhDong(e.target.value)}>
                <option value="DUYET">Phê duyệt (DUYET)</option>
                <option value="TUCHOI">Từ chối (TUCHOI)</option>
              </select>
              <label className="form-label">Ý kiến xử lý:</label>
              <textarea
                className="qt-textarea"
                rows={3}
                placeholder="Nhập ý kiến chỉ đạo / phản hồi..."
                value={yKien}
                onChange={(e) => setYKien(e.target.value)}
              />
            </div>
            <div className="modal-footer">
              <button type="submit" className="btn-action">Lưu quyết định</button>
              <button type="button" className="btn-action" onClick={() => setModal(null)}>Đóng</button>
            </div>
          </form>
        </ModalDialog>
      )}
    </main>
  );
}
