import React, { useMemo, useState } from "react";
import ActionButton from "../components/ActionButton.jsx";
import DataTable from "../components/DataTable.jsx";
import PaginationBar from "../components/PaginationBar.jsx";
import { usePagination } from "../components/usePagination.js";
import {
  buildDonViOptions,
  findCongViec,
  findKeHoach,
  fmtDateTime,
  formatHanhDongDuyet,
  isHoSoVisible,
  lichSuCuaHoSo,
  tenDonViDayDu,
  tenNguoiDungTaiKhoan,
  trangThaiHoSoCuaHoSo,
} from "../data/mockRepository.js";
import { ChiTietHoSoModal, HoSoNoiDungPanel, XuLyHoSoModal } from "../dialogs/NghiepVuDialogs.jsx";

function toggleInList(arr, id) {
  return arr.includes(id) ? arr.filter((x) => x !== id) : [...arr, id];
}

export default function HoSoDuyetPage({ state, runAction }) {
  const [keyText, setKeyText] = useState("");
  const [dvChoFilter, setDvChoFilter] = useState(0);
  const [stFilter, setStFilter] = useState("");
  const [checkedIds, setCheckedIds] = useState([]);
  const [selectedId, setSelectedId] = useState(null);
  const [activeTab, setActiveTab] = useState("noidung");
  const [modal, setModal] = useState(null);

  const dvOpts = buildDonViOptions(state, { includeAll: true, onlyBattalionAndCompany: true, activeOnly: false });

  const filtered = useMemo(() => {
    const k = keyText.trim().toLowerCase();
    return state.hoSoDeXuats.filter((hs) => {
      if (!isHoSoVisible(state, hs)) return false;
      const st = trangThaiHoSoCuaHoSo(state, hs.maHoSo);
      const kh = hs.maKeHoach ? findKeHoach(state, hs.maKeHoach) : null;
      const cv = hs.maCongViec ? findCongViec(state, hs.maCongViec) : null;
      const objLabel = kh ? `${kh.soKeHoach} - ${kh.tenKeHoach}` : cv ? `${cv.soCongViec} - ${cv.tenCongViec}` : "";
      if (dvChoFilter > 0 && st.maDonViDangCho !== dvChoFilter) return false;
      if (stFilter && st.tenTrangThaiHienThi !== stFilter) return false;
      if (k && !objLabel.toLowerCase().includes(k) && !`hs-${hs.maHoSo}`.includes(k)) return false;
      return true;
    });
  }, [state, keyText, dvChoFilter, stFilter]);

  const pg = usePagination(filtered);
  const activeId = checkedIds[0] || selectedId || filtered[0]?.maHoSo || null;
  const activeSt = activeId ? trangThaiHoSoCuaHoSo(state, activeId) : null;
  const isFinal = activeSt && (activeSt.hanhDongCuoi === "DUYET" || activeSt.hanhDongCuoi === "TUCHOI");
  const historyRows = activeId ? lichSuCuaHoSo(state, activeId) : [];

  return (
    <section className="page-container">
      <div className="page-header-bar">
        <h1 className="page-title">HỒ SƠ ĐỀ XUẤT &amp; PHÊ DUYỆT</h1>
        <div className="action-btn-group">
          <ActionButton icon="/icons/page_plan.png" disabled={!activeId} onClick={() => setModal({ type: "detail", maHoSo: activeId })}>Xem nội dung</ActionButton>
          <ActionButton icon="/icons/send.png" disabled={!activeId || isFinal} onClick={() => setModal({ type: "xuly", maHoSo: activeId, action: "TIEPNHAN" })}>Tiếp nhận</ActionButton>
          <ActionButton icon="/icons/assign.png" disabled={!activeId || isFinal} onClick={() => setModal({ type: "xuly", maHoSo: activeId, action: "CHUYEN" })}>Chuyển cấp trên</ActionButton>
          <ActionButton icon="/icons/check_green.png" disabled={!activeId || isFinal} onClick={() => setModal({ type: "xuly", maHoSo: activeId, action: "DUYET" })}>Phê duyệt</ActionButton>
          <ActionButton icon="/icons/delete.png" disabled={!activeId || isFinal} onClick={() => setModal({ type: "xuly", maHoSo: activeId, action: "TUCHOI" })}>Từ chối</ActionButton>
        </div>
      </div>

      <div className="filter-bar">
        <div className="filter-controls">
          <div className="filter-field">
            <label>Tìm kiếm:</label>
            <input className="qt-input" style={{ width: 200 }} placeholder="Tìm số/tên kế hoạch hoặc công việc..." value={keyText} onChange={(e) => { setKeyText(e.target.value); pg.resetPage(); }} />
          </div>
          <div className="filter-field">
            <label>Đơn vị đang chờ:</label>
            <select className="qt-select" value={dvChoFilter} onChange={(e) => { setDvChoFilter(Number(e.target.value)); pg.resetPage(); }}>
              {dvOpts.map((o) => <option key={o.value} value={o.value}>{o.label}</option>)}
            </select>
          </div>
          <div className="filter-field">
            <label>Trạng thái:</label>
            <select className="qt-select" value={stFilter} onChange={(e) => { setStFilter(e.target.value); pg.resetPage(); }}>
              <option value="">-- Tất cả --</option>
              <option value="Đang trình">Đang trình</option>
              <option value="Đã phê duyệt">Đã phê duyệt</option>
              <option value="Từ chối">Từ chối</option>
            </select>
          </div>
        </div>
        <ActionButton icon="/icons/search.png" variant="search" onClick={pg.resetPage}>Tìm kiếm</ActionButton>
      </div>

      <div className="page-body">
        <div className="split-top">
          <DataTable
            rows={pg.slice}
            rowKey={(r) => r.maHoSo}
            checkedKeys={checkedIds}
            onToggleCheck={(id) => setCheckedIds((p) => toggleInList(p, id))}
            selectedKey={activeId}
            onSelectRow={(r) => setSelectedId(r.maHoSo)}
            onDoubleClickRow={(r) => setModal({ type: "detail", maHoSo: r.maHoSo })}
            columns={[
              { label: "Mã hồ sơ", align: "center", className: "td-bold", render: (r) => `HS-${String(r.maHoSo).padStart(3, "0")}` },
              { label: "Loại đối tượng", align: "center", render: (r) => (r.maKeHoach != null ? "Kế hoạch" : "Công việc đột xuất") },
              {
                label: "Số & Tên đối tượng",
                render: (r) => {
                  const kh = r.maKeHoach ? findKeHoach(state, r.maKeHoach) : null;
                  const cv = r.maCongViec ? findCongViec(state, r.maCongViec) : null;
                  return kh ? `${kh.soKeHoach} - ${kh.tenKeHoach}` : cv ? `${cv.soCongViec} - ${cv.tenCongViec}` : "";
                },
              },
              { label: "Người trình", render: (r) => tenNguoiDungTaiKhoan(state, r.maNguoiTrinh) },
              { label: "Đơn vị nhận đầu", render: (r) => tenDonViDayDu(state, r.maDonViNhanDau) },
              {
                label: "Đơn vị đang chờ",
                render: (r) => {
                  const st = trangThaiHoSoCuaHoSo(state, r.maHoSo);
                  return st.maDonViDangCho ? tenDonViDayDu(state, st.maDonViDangCho) : "-- Đã kết thúc --";
                },
              },
              { label: "Thời điểm trình", align: "center", render: (r) => fmtDateTime(r.trinhLuc) },
              {
                label: "Trạng thái",
                align: "center",
                className: (r) => {
                  const t = trangThaiHoSoCuaHoSo(state, r.maHoSo).tenTrangThaiHienThi;
                  return t === "Đã phê duyệt" ? "text-green" : t === "Từ chối" ? "text-red" : "text-amber";
                },
                render: (r) => trangThaiHoSoCuaHoSo(state, r.maHoSo).tenTrangThaiHienThi,
              },
            ]}
          />
          <PaginationBar totalRecords={pg.total} currentPage={pg.page} pageSize={pg.pageSize} onPageChange={pg.setPage} onPageSizeChange={pg.setPageSize} />
        </div>
        <div className="split-handle" />
        <div className="split-bottom">
          <div className="tabs-header">
            <button type="button" className={`tab-btn ${activeTab === "noidung" ? "active" : ""}`} onClick={() => setActiveTab("noidung")}>
              Nội dung đề xuất
            </button>
            <button type="button" className={`tab-btn ${activeTab === "history" ? "active" : ""}`} onClick={() => setActiveTab("history")}>
              Lịch sử xử lý hồ sơ ({historyRows.length})
            </button>
          </div>
          <div className="tab-body" style={{ padding: activeTab === "noidung" ? "8px 10px" : 0, overflowY: "auto" }}>
            {activeTab === "noidung" && <HoSoNoiDungPanel state={state} maHoSo={activeId} />}
            {activeTab === "history" && (
              <DataTable
                hasCheckbox={false}
                rows={historyRows}
                rowKey={(r) => r.soBuoc}
                columns={[
                  { label: "Bước", align: "center", key: "soBuoc" },
                  { label: "Đơn vị xử lý", render: (r) => tenDonViDayDu(state, r.maDonViXuLy) },
                  { label: "Người xử lý", render: (r) => tenNguoiDungTaiKhoan(state, r.maNguoiXuLy) },
                  { label: "Hành động", align: "center", render: (r) => formatHanhDongDuyet(r.hanhDong) },
                  { label: "Đơn vị nhận", render: (r) => tenDonViDayDu(state, r.maDonViNhan || 0) },
                  { label: "Thời điểm", align: "center", render: (r) => fmtDateTime(r.thoiDiem) },
                  { label: "Ý kiến xử lý", key: "yKien" },
                ]}
              />
            )}
          </div>
        </div>
      </div>

      {modal?.type === "detail" && (
        <ChiTietHoSoModal
          state={state}
          maHoSo={modal.maHoSo}
          isFinal={isFinal}
          onClose={() => setModal(null)}
          onSelectAction={(act) => setModal({ type: "xuly", maHoSo: modal.maHoSo, action: act })}
        />
      )}

      {modal?.type === "xuly" && (
        <XuLyHoSoModal
          state={state}
          maHoSo={modal.maHoSo}
          initialAction={modal.action}
          onClose={() => setModal(null)}
          onSubmit={async (hsId, dvXuLy, hanhDong, dvNhan, yKien) => {
            const res = await runAction("xuLyHoSo", hsId, dvXuLy, hanhDong, dvNhan, yKien);
            if (res.ok) setModal(null);
            return res;
          }}
        />
      )}
    </section>
  );
}
