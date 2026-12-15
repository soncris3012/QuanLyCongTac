import React, { useMemo, useState } from "react";
import ActionButton from "../components/ActionButton.jsx";
import DataTable from "../components/DataTable.jsx";
import PaginationBar from "../components/PaginationBar.jsx";
import { usePagination } from "../components/usePagination.js";
import {
  baoCaoCuaCongViec,
  buildDonViOptions,
  caNhanCuaViecNho,
  coQuyen,
  congViecsCuaKeHoach,
  danhGiaTapTheMoiNhat,
  exportRowsToCsv,
  findEffectiveHoSoForCongViec,
  findKeHoach,
  findMauCongViec,
  findMucDanhGia,
  findQuanNhan,
  fmtDate,
  fmtDateTime,
  fmtTime,
  formatCheDoDanhGia,
  formatHanhDongDuyet,
  formatKetQuaBaoCao,
  formatLoaiCongViec,
  formatThuTrongTuan,
  formatVaiTro,
  isCongViecFrozen,
  isCongViecVisible,
  isDonViVisible,
  isKeHoachFrozen,
  isKeHoachVisible,
  isTopCommander,
  lichSuCuaHoSo,
  phanCongCuaCongViec,
  tenDonViDayDu,
  tenNguoiDungTaiKhoan,
  trangThaiHoSoCuaHoSo,
  trangThaiHoSoCuaKeHoach,
  viecNhoCuaCongViec,
} from "../data/mockRepository.js";
import {
  ChiTietKeHoachModal,
  CongViecModal,
  KeHoachModal,
  LichDinhKyModal,
  MauCongViecModal,
  SinhLichModal,
  TrinhHoSoModal,
} from "../dialogs/KeHoachDialogs.jsx";
import { PhanCongDonViModal, XuLyHoSoModal } from "../dialogs/NghiepVuDialogs.jsx";

function toggleInList(arr, id) {
  return arr.includes(id) ? arr.filter((x) => x !== id) : [...arr, id];
}

// ============================================================================
// 1.1. KeHoachPage
// ============================================================================
export function KeHoachPage({ state, runAction, showAlert }) {
  const [tenText, setTenText] = useState("");
  const [dvId, setDvId] = useState(0);
  const [trangThai, setTrangThai] = useState("");
  const [checkedIds, setCheckedIds] = useState([]);
  const [selectedId, setSelectedId] = useState(null);
  const [detailTab, setDetailTab] = useState("noidung");
  const [modal, setModal] = useState(null);

  const dvOpts = buildDonViOptions(state, { includeAll: true, onlyBattalionAndCompany: true, activeOnly: false });

  const filtered = useMemo(() => {
    const key = tenText.trim().toLowerCase();
    return state.keHoachs.filter((kh) => {
      if (!isKeHoachVisible(state, kh)) return false;
      if (key && !kh.tenKeHoach.toLowerCase().includes(key) && !kh.soKeHoach.toLowerCase().includes(key)) return false;
      if (dvId > 0 && kh.maDonViLap !== dvId) return false;
      const st = trangThaiHoSoCuaKeHoach(state, kh.maKeHoach).tenTrangThaiHienThi;
      if (trangThai && st !== trangThai) return false;
      return true;
    });
  }, [state, tenText, dvId, trangThai]);

  const pg = usePagination(filtered);
  const activeId = checkedIds[0] || selectedId || filtered[0]?.maKeHoach || null;
  const activeKH = activeId ? findKeHoach(state, activeId) : null;
  const frozen = activeKH ? isKeHoachFrozen(state, activeKH.maKeHoach) : false;
  const activeTasks = activeKH ? congViecsCuaKeHoach(state, activeKH.maKeHoach) : [];
  const activeHoSo = activeKH
    ? state.hoSoDeXuats.find((h) => h.loaiDoiTuong === "KEHOACH" && h.maKeHoach === activeKH.maKeHoach) || null
    : null;
  const activeHoSoSt = activeHoSo ? trangThaiHoSoCuaHoSo(state, activeHoSo.maHoSo) : null;
  const isKhDecided = Boolean(activeHoSoSt && (activeHoSoSt.hanhDongCuoi === "DUYET" || activeHoSoSt.hanhDongCuoi === "TUCHOI"));
  const canProcessHoSo = Boolean(
    activeHoSo && activeHoSoSt && (
      !isKhDecided || (activeHoSoSt.maDonViXuLy && coQuyen(state, state.currentTaiKhoanId, "XU_LY_HO_SO", activeHoSoSt.maDonViXuLy))
    )
  );
  const activeDuyetRows = activeHoSo ? lichSuCuaHoSo(state, activeHoSo.maHoSo) : [];

  const columns = [
    { label: "Số kế hoạch", key: "soKeHoach", className: "td-bold" },
    { label: "Tên kế hoạch", key: "tenKeHoach" },
    { label: "Đơn vị lập", render: (r) => tenDonViDayDu(state, r.maDonViLap) },
    { label: "Ngày lập", align: "center", render: (r) => fmtDate(r.nhapLuc) },
    { label: "Người lập", render: (r) => tenNguoiDungTaiKhoan(state, r.maNguoiLap) },
    { label: "Bắt đầu", align: "center", render: (r) => fmtDate(r.batDau) },
    { label: "Kết thúc", align: "center", render: (r) => fmtDate(r.ketThuc) },
    {
      label: "Trạng thái hồ sơ",
      align: "center",
      className: (r) => {
        const t = trangThaiHoSoCuaKeHoach(state, r.maKeHoach).tenTrangThaiHienThi;
        return t === "Đã phê duyệt" ? "text-green" : t === "Đang trình" ? "text-amber" : t === "Từ chối" ? "text-red" : "text-muted";
      },
      render: (r) => trangThaiHoSoCuaKeHoach(state, r.maKeHoach).tenTrangThaiHienThi,
    },
  ];

  return (
    <section className="page-container">
      <div className="page-header-bar">
        <h1 className="page-title">KẾ HOẠCH CÔNG TÁC</h1>
        <div className="action-btn-group">
          <ActionButton icon="/icons/add.png" onClick={() => setModal({ type: "add" })}>Lập kế hoạch</ActionButton>
          <ActionButton
            icon="/icons/page_plan.png"
            disabled={!activeKH}
            onClick={() => activeKH && setModal({ type: "detail", item: activeKH })}
          >
            Xem nội dung
          </ActionButton>
          <ActionButton
            icon="/icons/edit.png"
            disabled={!activeKH || frozen}
            onClick={() => activeKH && setModal({ type: "edit", item: activeKH })}
          >
            Sửa
          </ActionButton>
          <ActionButton
            icon="/icons/delete.png"
            disabled={!activeKH || frozen}
            onClick={() => {
              if (!activeKH) return;
              showAlert("confirm", "Xác nhận xóa", `Bạn có chắc chắn muốn xóa kế hoạch ${activeKH.soKeHoach}?`, async () => {
                const res = await runAction("xoaKeHoach", activeKH.maKeHoach);
                if (!res.ok) showAlert("warning", "Không thể xóa kế hoạch", res.message);
              });
            }}
          >
            Xóa
          </ActionButton>
          {!isTopCommander(state) && (
            <ActionButton
              icon="/icons/send.png"
              disabled={!activeKH || frozen}
              onClick={() => {
                if (!activeKH) {
                  showAlert("warning", "Chưa chọn kế hoạch", "Vui lòng chọn 1 kế hoạch chưa trình để gửi trình hồ sơ.");
                  return;
                }
                setModal({ type: "trinh", maKeHoach: activeKH.maKeHoach });
              }}
            >
              Trình hồ sơ
            </ActionButton>
          )}
          <ActionButton
            icon="/icons/check_green.png"
            disabled={!canProcessHoSo}
            onClick={() => activeHoSo && setModal({ type: "xuly", maHoSo: activeHoSo.maHoSo })}
          >
            {isKhDecided ? "Sửa quyết định" : "Phê duyệt / Xử lý"}
          </ActionButton>
        </div>
      </div>

      <div className="filter-bar">
        <div className="filter-controls">
          <div className="filter-field">
            <label>Tên kế hoạch:</label>
            <input
              className="qt-input"
              style={{ width: 195 }}
              placeholder="Nhập tên hoặc số kế hoạch..."
              value={tenText}
              onChange={(e) => { setTenText(e.target.value); pg.resetPage(); }}
            />
          </div>
          <div className="filter-field">
            <label>Đơn vị lập:</label>
            <select className="qt-select" value={dvId} onChange={(e) => { setDvId(Number(e.target.value)); pg.resetPage(); }}>
              {dvOpts.map((o) => <option key={o.value} value={o.value}>{o.label}</option>)}
            </select>
          </div>
          <div className="filter-field">
            <label>Trạng thái:</label>
            <select className="qt-select" value={trangThai} onChange={(e) => { setTrangThai(e.target.value); pg.resetPage(); }}>
              <option value="">-- Tất cả --</option>
              <option value="Chưa trình">Chưa trình</option>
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
            columns={columns}
            rows={pg.slice}
            rowKey={(r) => r.maKeHoach}
            checkedKeys={checkedIds}
            onToggleCheck={(id) => setCheckedIds((p) => toggleInList(p, id))}
            selectedKey={activeId}
            onSelectRow={(r) => setSelectedId(r.maKeHoach)}
            onDoubleClickRow={(r) => setModal({ type: "detail", item: r })}
          />
          <PaginationBar
            totalRecords={pg.total}
            currentPage={pg.page}
            pageSize={pg.pageSize}
            onPageChange={pg.setPage}
            onPageSizeChange={pg.setPageSize}
          />
        </div>
        <div className="split-handle" />
        <div className="split-bottom">
          <div className="tabs-header">
            <button type="button" className={`tab-btn ${detailTab === "noidung" ? "active" : ""}`} onClick={() => setDetailTab("noidung")}>
              Nội dung kế hoạch
            </button>
            <button type="button" className={`tab-btn ${detailTab === "cv" ? "active" : ""}`} onClick={() => setDetailTab("cv")}>
              Công việc thuộc kế hoạch ({activeTasks.length})
            </button>
            <button type="button" className={`tab-btn ${detailTab === "duyet" ? "active" : ""}`} onClick={() => setDetailTab("duyet")}>
              Lịch sử duyệt ({activeDuyetRows.length})
            </button>
          </div>
          <div className="tab-body" style={{ padding: detailTab === "noidung" ? "8px 10px" : 0, overflowY: "auto" }}>
            {detailTab === "noidung" && (
              activeKH ? (
                <div style={{ display: "flex", flexDirection: "column", gap: 6 }}>
                  <div style={{ display: "flex", flexWrap: "wrap", gap: "4px 18px", fontSize: 12, color: "#374151" }}>
                    <span><strong>Số KH:</strong> {activeKH.soKeHoach}</span>
                    <span><strong>Tên kế hoạch:</strong> {activeKH.tenKeHoach}</span>
                    <span><strong>Đơn vị lập:</strong> {tenDonViDayDu(state, activeKH.maDonViLap)}</span>
                    <span><strong>Thời gian:</strong> {fmtDateTime(activeKH.batDau)} → {fmtDateTime(activeKH.ketThuc)}</span>
                  </div>
                  <div
                    style={{
                      background: "#f8fafc",
                      border: "1px solid #cbd5e1",
                      borderRadius: 3,
                      padding: "8px 10px",
                      whiteSpace: "pre-wrap",
                      lineHeight: 1.5,
                    }}
                  >
                    {activeKH.noiDung?.trim() || "(Chưa có mô tả nội dung chi tiết)"}
                  </div>
                </div>
              ) : (
                <div style={{ color: "#6b7280" }}>Chọn một kế hoạch để xem nội dung chi tiết.</div>
              )
            )}
            {detailTab === "cv" && (
              <DataTable
                hasCheckbox={false}
                rows={activeTasks}
                rowKey={(r) => r.maCongViec}
                emptyText="Kế hoạch này chưa có công việc con."
                columns={[
                  { label: "Số CV", className: "td-bold", key: "soCongViec" },
                  { label: "Tên công việc", key: "tenCongViec" },
                  { label: "Đơn vị quản lý", render: (r) => tenDonViDayDu(state, r.maDonViQuanLy) },
                  { label: "Bắt đầu", align: "center", render: (r) => fmtDateTime(r.batDau) },
                  { label: "Kết thúc", align: "center", render: (r) => fmtDateTime(r.ketThuc) },
                  { label: "Chế độ", align: "center", render: (r) => formatCheDoDanhGia(r.cheDoDanhGia) },
                  { label: "Nội dung công việc", key: "noiDung" },
                ]}
              />
            )}
            {detailTab === "duyet" && (
              <DataTable
                hasCheckbox={false}
                rows={activeDuyetRows}
                rowKey={(r) => r.soBuoc}
                emptyText="Kế hoạch này chưa có lịch sử trình / phê duyệt."
                columns={[
                  { label: "Bước", align: "center", key: "soBuoc" },
                  { label: "Đơn vị xử lý", render: (r) => tenDonViDayDu(state, r.maDonViXuLy) },
                  { label: "Người xử lý", render: (r) => tenNguoiDungTaiKhoan(state, r.maNguoiXuLy) },
                  { label: "Hành động", align: "center", render: (r) => formatHanhDongDuyet(r.hanhDong) },
                  { label: "Đơn vị nhận", render: (r) => tenDonViDayDu(state, r.maDonViNhan || 0) },
                  { label: "Thời điểm", align: "center", render: (r) => fmtDateTime(r.thoiDiem) },
                  { label: "Ý kiến", key: "yKien" },
                ]}
              />
            )}
          </div>
        </div>
      </div>

      {modal?.type === "detail" && (
        <ChiTietKeHoachModal
          state={state}
          kh={modal.item}
          hoSo={state.hoSoDeXuats.find((h) => h.loaiDoiTuong === "KEHOACH" && h.maKeHoach === modal.item.maKeHoach) || null}
          canProcess={(() => {
            const hs = state.hoSoDeXuats.find((h) => h.loaiDoiTuong === "KEHOACH" && h.maKeHoach === modal.item.maKeHoach);
            if (!hs) return false;
            const st = trangThaiHoSoCuaHoSo(state, hs.maHoSo);
            return st.hanhDongCuoi !== "DUYET" && st.hanhDongCuoi !== "TUCHOI";
          })()}
          onClose={() => setModal(null)}
          onTrinh={(maKH) => setModal({ type: "trinh", maKeHoach: maKH })}
          onXuLy={(maHS) => setModal({ type: "xuly", maHoSo: maHS })}
        />
      )}

      {modal?.type === "add" && (
        <KeHoachModal
          state={state}
          onClose={() => setModal(null)}
          onSubmit={async (kh, tk) => {
            const res = await runAction("themKeHoach", kh, tk);
            if (res.ok) setModal(null);
            return res;
          }}
        />
      )}
      {modal?.type === "edit" && (
        <KeHoachModal
          state={state}
          editItem={modal.item}
          onClose={() => setModal(null)}
          onSubmit={async (kh) => {
            const res = await runAction("suaKeHoach", kh);
            if (res.ok) setModal(null);
            return res;
          }}
        />
      )}
      {modal?.type === "trinh" && (
        <TrinhHoSoModal
          state={state}
          maKeHoach={modal.maKeHoach}
          onClose={() => setModal(null)}
          onSubmit={async (maKH, maCV, dvNhan) => {
            const res = await runAction("trinhHoSo", maKH, maCV, dvNhan);
            if (res.ok) {
              setModal(null);
              showAlert("info", "Trình hồ sơ thành công", res.message);
            }
            return res;
          }}
        />
      )}
      {modal?.type === "xuly" && (
        <XuLyHoSoModal
          state={state}
          maHoSo={modal.maHoSo}
          initialAction="DUYET"
          onClose={() => setModal(null)}
          onSubmit={async (maHS, dvXL, hd, dvNhan, yKien) => {
            const res = await runAction("xuLyHoSo", maHS, dvXL, hd, dvNhan, yKien);
            if (res.ok) {
              setModal(null);
              showAlert("info", "Xử lý hồ sơ thành công", res.message);
            }
            return res;
          }}
        />
      )}
    </section>
  );
}

// ============================================================================
// 1.2. CongViecPage (kem 4 Tab chi tiet phia duoi)
// ============================================================================
export function CongViecPage({ state, runAction, showAlert }) {
  const [maKHFilter, setMaKHFilter] = useState(0);
  const [loaiFilter, setLoaiFilter] = useState("");
  const [checkedIds, setCheckedIds] = useState([]);
  const [selectedId, setSelectedId] = useState(null);
  const [activeTab, setActiveTab] = useState("noidung");
  const [modal, setModal] = useState(null);

  const visiblePlans = useMemo(() => state.keHoachs.filter((k) => isKeHoachVisible(state, k)), [state]);

  const filtered = useMemo(() => {
    return state.congViecs.filter((c) => {
      if (!isCongViecVisible(state, c)) return false;
      if (maKHFilter > 0 && c.maKeHoach !== maKHFilter) return false;
      if (loaiFilter && c.loai !== loaiFilter) return false;
      return true;
    });
  }, [state, maKHFilter, loaiFilter]);

  const pg = usePagination(filtered);
  const activeId = checkedIds[0] || selectedId || filtered[0]?.maCongViec || null;
  const activeCV = state.congViecs.find((c) => c.maCongViec === activeId) || null;
  const frozen = activeCV ? isCongViecFrozen(state, activeCV.maCongViec) : false;

  const pcdvRows = activeCV ? phanCongCuaCongViec(state, activeCV.maCongViec) : [];
  const vnRows = activeCV ? viecNhoCuaCongViec(state, activeCV.maCongViec) : [];
  const bcRows = activeCV ? baoCaoCuaCongViec(state, activeCV.maCongViec) : [];
  const effectiveHs = activeCV ? findEffectiveHoSoForCongViec(state, activeCV.maCongViec) : null;
  const duyetRows = effectiveHs ? lichSuCuaHoSo(state, effectiveHs.maHoSo) : [];
  const effectiveHsSt = effectiveHs ? trangThaiHoSoCuaHoSo(state, effectiveHs.maHoSo) : null;
  const isCvDecided = Boolean(effectiveHsSt && (effectiveHsSt.hanhDongCuoi === "DUYET" || effectiveHsSt.hanhDongCuoi === "TUCHOI"));
  const canProcessCvHs = Boolean(
    effectiveHs && effectiveHsSt && (
      !isCvDecided || (effectiveHsSt.maDonViXuLy && coQuyen(state, state.currentTaiKhoanId, "XU_LY_HO_SO", effectiveHsSt.maDonViXuLy))
    )
  );

  const mainCols = [
    { label: "Số công việc", key: "soCongViec", className: "td-bold" },
    { label: "Tên công việc", key: "tenCongViec" },
    { label: "Loại", align: "center", render: (r) => formatLoaiCongViec(r.loai) },
    { label: "Đơn vị quản lý", render: (r) => tenDonViDayDu(state, r.maDonViQuanLy) },
    { label: "Bắt đầu", align: "center", render: (r) => fmtDateTime(r.batDau) },
    { label: "Kết thúc", align: "center", render: (r) => fmtDateTime(r.ketThuc) },
    { label: "Chế độ đánh giá", align: "center", render: (r) => formatCheDoDanhGia(r.cheDoDanhGia) },
  ];

  const handleExportCsv = () => {
    exportRowsToCsv(
      ["Số công việc", "Tên công việc", "Loại", "Đơn vị quản lý", "Bắt đầu", "Kết thúc", "Chế độ đánh giá"],
      pg.slice.map((r) => [
        r.soCongViec, r.tenCongViec, formatLoaiCongViec(r.loai),
        tenDonViDayDu(state, r.maDonViQuanLy), fmtDateTime(r.batDau), fmtDateTime(r.ketThuc), formatCheDoDanhGia(r.cheDoDanhGia),
      ]),
      "DanhSachCongViec.csv"
    );
    showAlert("info", "Xuất CSV thành công", `Đã xuất ${pg.slice.length} công việc ra tệp DanhSachCongViec.csv.`);
  };

  return (
    <section className="page-container">
      <div className="page-header-bar">
        <h1 className="page-title">CÔNG VIỆC</h1>
        <div className="action-btn-group">
          <ActionButton icon="/icons/add.png" onClick={() => setModal({ type: "add" })}>Thêm công việc</ActionButton>
          <ActionButton icon="/icons/edit.png" disabled={!activeCV || frozen} onClick={() => activeCV && setModal({ type: "edit", item: activeCV })}>Sửa</ActionButton>
          <ActionButton
            icon="/icons/delete.png"
            disabled={!activeCV || frozen}
            onClick={() => {
              if (!activeCV) return;
              showAlert("confirm", "Xác nhận xóa", `Xóa công việc ${activeCV.soCongViec}?`, async () => {
                const res = await runAction("xoaCongViec", activeCV.maCongViec);
                if (!res.ok) showAlert("warning", "Không thể xóa công việc", res.message);
              });
            }}
          >
            Xóa
          </ActionButton>
          <ActionButton icon="/icons/assign.png" onClick={() => setModal({ type: "phancong", cvId: activeCV?.maCongViec || 0 })}>Phân công</ActionButton>
          {!isTopCommander(state) && (
            <ActionButton
              icon="/icons/send.png"
              disabled={!activeCV || activeCV.loai !== "DOTXUAT" || frozen}
              onClick={() => activeCV && setModal({ type: "trinh", cvId: activeCV.maCongViec })}
            >
              Trình hồ sơ
            </ActionButton>
          )}
          <ActionButton
            icon="/icons/check_green.png"
            disabled={!canProcessCvHs}
            onClick={() => effectiveHs && setModal({ type: "xuly", maHoSo: effectiveHs.maHoSo })}
          >
            {isCvDecided ? "Sửa quyết định" : "Phê duyệt / Xử lý"}
          </ActionButton>
          <ActionButton icon="/icons/csv.png" onClick={handleExportCsv}>Xuất CSV</ActionButton>
        </div>
      </div>

      <div className="filter-bar">
        <div className="filter-controls">
          <div className="filter-field">
            <label>Kế hoạch:</label>
            <select className="qt-select" style={{ minWidth: 230 }} value={maKHFilter} onChange={(e) => { setMaKHFilter(Number(e.target.value)); pg.resetPage(); }}>
              <option value={0}>-- Tất cả --</option>
              {visiblePlans.map((k) => <option key={k.maKeHoach} value={k.maKeHoach}>{k.soKeHoach} - {k.tenKeHoach}</option>)}
            </select>
          </div>
          <div className="filter-field">
            <label>Loại công việc:</label>
            <div className="radio-group">
              {[
                ["", "Tất cả"],
                ["KEHOACH", "Kế hoạch"],
                ["THUONGXUYEN", "Thường xuyên"],
                ["DOTXUAT", "Đột xuất"],
              ].map(([val, lbl]) => (
                <label key={val} className="radio-label">
                  <input type="radio" name="loaiCvFilter" checked={loaiFilter === val} onChange={() => { setLoaiFilter(val); pg.resetPage(); }} />
                  <span>{lbl}</span>
                </label>
              ))}
            </div>
          </div>
        </div>
        <ActionButton icon="/icons/search.png" variant="search" onClick={pg.resetPage}>Tìm kiếm</ActionButton>
      </div>

      <div className="page-body">
        <div className="split-top">
          <DataTable
            columns={mainCols}
            rows={pg.slice}
            rowKey={(r) => r.maCongViec}
            checkedKeys={checkedIds}
            onToggleCheck={(id) => setCheckedIds((p) => toggleInList(p, id))}
            selectedKey={selectedId}
            onSelectRow={(r) => setSelectedId(r.maCongViec)}
          />
          <PaginationBar
            totalRecords={pg.total}
            currentPage={pg.page}
            pageSize={pg.pageSize}
            onPageChange={pg.setPage}
            onPageSizeChange={pg.setPageSize}
          />
        </div>
        <div className="split-handle" />
        <div className="split-bottom">
          <div className="tabs-header">
            {[
              ["noidung", "Nội dung công việc"],
              ["pcdv", `Phân công đơn vị (${pcdvRows.length})`],
              ["vn", `Việc nhỏ (${vnRows.length})`],
              ["bc", `Báo cáo tập thể (${bcRows.length})`],
              ["duyet", `Lịch sử duyệt (${duyetRows.length})`],
            ].map(([k, lbl]) => (
              <button key={k} type="button" className={`tab-btn ${activeTab === k ? "active" : ""}`} onClick={() => setActiveTab(k)}>
                {lbl}
              </button>
            ))}
          </div>
          <div className="tab-body" style={{ padding: activeTab === "noidung" ? "8px 10px" : 0, overflowY: "auto" }}>
            {activeTab === "noidung" && (
              activeCV ? (
                <div style={{ display: "flex", flexDirection: "column", gap: 6 }}>
                  <div style={{ display: "flex", flexWrap: "wrap", gap: "4px 18px", fontSize: 12, color: "#374151" }}>
                    <span><strong>Số CV:</strong> {activeCV.soCongViec}</span>
                    <span><strong>Tên công việc:</strong> {activeCV.tenCongViec}</span>
                    <span><strong>Loại:</strong> {formatLoaiCongViec(activeCV.loai)}</span>
                    <span><strong>Đơn vị QL:</strong> {tenDonViDayDu(state, activeCV.maDonViQuanLy)}</span>
                    <span><strong>Chế độ:</strong> {formatCheDoDanhGia(activeCV.cheDoDanhGia)}</span>
                    {activeCV.maKeHoach && (
                      <span><strong>Thuộc KH:</strong> {findKeHoach(state, activeCV.maKeHoach)?.soKeHoach || ""}</span>
                    )}
                  </div>
                  <div
                    style={{
                      background: "#f8fafc",
                      border: "1px solid #cbd5e1",
                      borderRadius: 3,
                      padding: "8px 10px",
                      whiteSpace: "pre-wrap",
                      lineHeight: 1.5,
                    }}
                  >
                    {activeCV.noiDung?.trim() || "(Chưa có mô tả nội dung công việc)"}
                  </div>
                </div>
              ) : (
                <div style={{ color: "#6b7280" }}>Chọn một công việc để xem nội dung chi tiết.</div>
              )
            )}
            {activeTab === "pcdv" && (
              <DataTable
                hasCheckbox={false}
                rows={pcdvRows}
                rowKey={(r) => `${r.maCongViec}:${r.maDonVi}`}
                columns={[
                  { label: "Đơn vị nhận", render: (r) => tenDonViDayDu(state, r.maDonVi) },
                  { label: "Vai trò", align: "center", render: (r) => formatVaiTro(r.vaiTro) },
                  { label: "Đơn vị giao", render: (r) => tenDonViDayDu(state, r.maDonViGiao || 0) },
                  { label: "Người phụ trách", render: (r) => findQuanNhan(state, r.maNguoiPhuTrach)?.hoTen || "" },
                  { label: "Nội dung phân việc", key: "noiDungPhanViec" },
                  { label: "Thời điểm giao", align: "center", render: (r) => fmtDateTime(r.giaoLuc) },
                ]}
              />
            )}
            {activeTab === "vn" && (
              <DataTable
                hasCheckbox={false}
                rows={vnRows}
                rowKey={(r) => r.maViecNho}
                columns={[
                  { label: "Mã", align: "center", render: (r) => `VN-${r.maViecNho}` },
                  { label: "Đơn vị chia việc", render: (r) => tenDonViDayDu(state, r.maDonVi) },
                  { label: "Tên việc nhỏ", key: "tenViecNho" },
                  { label: "Việc nhỏ cha", render: (r) => vnRows.find((x) => x.maViecNho === r.maViecNhoCha)?.tenViecNho || "" },
                  { label: "Bắt đầu", align: "center", render: (r) => fmtDateTime(r.batDau) },
                  { label: "Kết thúc", align: "center", render: (r) => fmtDateTime(r.ketThuc) },
                  {
                    label: "Cá nhân thực hiện",
                    render: (r) =>
                      caNhanCuaViecNho(state, r.maViecNho)
                        .map((p) => findQuanNhan(state, p.maQuanNhan)?.hoTen)
                        .filter(Boolean)
                        .join(", "),
                  },
                ]}
              />
            )}
            {activeTab === "bc" && (
              <DataTable
                hasCheckbox={false}
                rows={bcRows}
                rowKey={(r) => r.maBaoCao}
                columns={[
                  { label: "Đơn vị báo cáo", render: (r) => tenDonViDayDu(state, r.maDonVi) },
                  { label: "Lần", align: "center", key: "lanBaoCao" },
                  { label: "Thời điểm thực tế", align: "center", render: (r) => fmtDateTime(r.thucTeLuc) },
                  { label: "Kết quả", align: "center", render: (r) => formatKetQuaBaoCao(r.ketQua) },
                  { label: "Lý do", key: "lyDo" },
                  { label: "Nội dung báo cáo", key: "noiDung" },
                  {
                    label: "Đánh giá",
                    align: "center",
                    render: (r) => {
                      const dg = danhGiaTapTheMoiNhat(state, r.maBaoCao);
                      if (!dg) return "Chưa đánh giá";
                      const muc = dg.maMuc ? findMucDanhGia(state, dg.maMuc)?.tenMuc : "";
                      return dg.hoanThanh ? `Hoàn thành${muc ? ` (${muc})` : ""}` : "Không hoàn thành";
                    },
                  },
                ]}
              />
            )}
            {activeTab === "duyet" && (
              <DataTable
                hasCheckbox={false}
                rows={duyetRows}
                rowKey={(r) => r.soBuoc}
                columns={[
                  { label: "Bước", align: "center", key: "soBuoc" },
                  { label: "Đơn vị xử lý", render: (r) => tenDonViDayDu(state, r.maDonViXuLy) },
                  { label: "Người xử lý", render: (r) => tenNguoiDungTaiKhoan(state, r.maNguoiXuLy) },
                  { label: "Hành động", align: "center", render: (r) => formatHanhDongDuyet(r.hanhDong) },
                  { label: "Đơn vị nhận", render: (r) => tenDonViDayDu(state, r.maDonViNhan || 0) },
                  { label: "Thời điểm", align: "center", render: (r) => fmtDateTime(r.thoiDiem) },
                  { label: "Ý kiến", key: "yKien" },
                ]}
              />
            )}
          </div>
        </div>
      </div>

      {modal?.type === "add" && (
        <CongViecModal
          state={state}
          onClose={() => setModal(null)}
          onSubmit={async (cv) => {
            const res = await runAction("themCongViec", cv);
            if (res.ok) setModal(null);
            return res;
          }}
        />
      )}
      {modal?.type === "edit" && (
        <CongViecModal
          state={state}
          editItem={modal.item}
          onClose={() => setModal(null)}
          onSubmit={async (cv) => {
            const res = await runAction("suaCongViec", cv);
            if (res.ok) setModal(null);
            return res;
          }}
        />
      )}
      {modal?.type === "phancong" && (
        <PhanCongDonViModal
          state={state}
          initialCongViecId={modal.cvId}
          onClose={() => setModal(null)}
          onSubmit={async (maCV, maDV, vaiTro, nd, nguoi) => {
            const res = await runAction("phanCongDonVi", maCV, maDV, vaiTro, nd, nguoi, null);
            if (res.ok) {
              setModal(null);
              showAlert("info", "Phân công thành công", res.message);
            }
            return res;
          }}
        />
      )}
      {modal?.type === "trinh" && (
        <TrinhHoSoModal
          state={state}
          maCongViec={modal.cvId}
          onClose={() => setModal(null)}
          onSubmit={async (maKH, maCV, dvNhan) => {
            const res = await runAction("trinhHoSo", maKH, maCV, dvNhan);
            if (res.ok) {
              setModal(null);
              showAlert("info", "Trình hồ sơ thành công", res.message);
            }
            return res;
          }}
        />
      )}
      {modal?.type === "xuly" && (
        <XuLyHoSoModal
          state={state}
          maHoSo={modal.maHoSo}
          initialAction="DUYET"
          onClose={() => setModal(null)}
          onSubmit={async (maHS, dvXL, hd, dvNhan, yKien) => {
            const res = await runAction("xuLyHoSo", maHS, dvXL, hd, dvNhan, yKien);
            if (res.ok) {
              setModal(null);
              showAlert("info", "Xử lý hồ sơ thành công", res.message);
            }
            return res;
          }}
        />
      )}
    </section>
  );
}

// ============================================================================
// 1.3. MauCongViecPage
// ============================================================================
export function MauCongViecPage({ state, runAction, showAlert }) {
  const [tenText, setTenText] = useState("");
  const [cheDo, setCheDo] = useState("");
  const [checkedIds, setCheckedIds] = useState([]);
  const [selectedId, setSelectedId] = useState(null);
  const [modal, setModal] = useState(null);

  const filtered = useMemo(() => {
    const k = tenText.trim().toLowerCase();
    return state.mauCongViecs.filter((m) => {
      if (k && !m.tenMau.toLowerCase().includes(k) && !m.noiDungMau.toLowerCase().includes(k)) return false;
      if (cheDo && m.cheDoDanhGia !== cheDo) return false;
      return true;
    });
  }, [state.mauCongViecs, tenText, cheDo]);

  const pg = usePagination(filtered);
  const activeId = checkedIds[0] || selectedId;
  const activeMau = state.mauCongViecs.find((m) => m.maMau === activeId) || null;

  return (
    <section className="page-container">
      <div className="page-header-bar">
        <h1 className="page-title">MẪU CÔNG VIỆC</h1>
        <div className="action-btn-group">
          <ActionButton icon="/icons/add.png" onClick={() => setModal({ type: "add" })}>Thêm mẫu</ActionButton>
          <ActionButton icon="/icons/edit.png" disabled={!activeMau} onClick={() => activeMau && setModal({ type: "edit", item: activeMau })}>Sửa</ActionButton>
          <ActionButton
            icon="/icons/delete.png"
            disabled={!activeMau}
            onClick={() => {
              if (!activeMau) return;
              showAlert("confirm", "Xác nhận xóa", `Xóa mẫu công việc "${activeMau.tenMau}"?`, async () => {
                const res = await runAction("xoaMauCongViec", activeMau.maMau);
                if (!res.ok) showAlert("warning", "Không thể xóa mẫu", res.message);
              });
            }}
          >
            Xóa
          </ActionButton>
        </div>
      </div>

      <div className="filter-bar">
        <div className="filter-controls">
          <div className="filter-field">
            <label>Tên mẫu:</label>
            <input className="qt-input" style={{ width: 210 }} placeholder="Nhập tên hoặc nội dung mẫu..." value={tenText} onChange={(e) => { setTenText(e.target.value); pg.resetPage(); }} />
          </div>
          <div className="filter-field">
            <label>Chế độ đánh giá:</label>
            <select className="qt-select" value={cheDo} onChange={(e) => { setCheDo(e.target.value); pg.resetPage(); }}>
              <option value="">-- Tất cả --</option>
              <option value="XACNHAN">Xác nhận</option>
              <option value="CHATLUONG">Chất lượng</option>
            </select>
          </div>
        </div>
        <ActionButton icon="/icons/search.png" variant="search" onClick={pg.resetPage}>Tìm kiếm</ActionButton>
      </div>

      <div className="page-body">
        <DataTable
          rows={pg.slice}
          rowKey={(r) => r.maMau}
          checkedKeys={checkedIds}
          onToggleCheck={(id) => setCheckedIds((p) => toggleInList(p, id))}
          selectedKey={selectedId}
          onSelectRow={(r) => setSelectedId(r.maMau)}
          columns={[
            { label: "Mã mẫu", align: "center", className: "td-bold", render: (r) => `MCV-${String(r.maMau).padStart(3, "0")}` },
            { label: "Tên mẫu", key: "tenMau", className: "td-bold" },
            { label: "Nội dung mẫu", key: "noiDungMau" },
            {
              label: "Chế độ đánh giá",
              align: "center",
              className: (r) => (r.cheDoDanhGia === "CHATLUONG" ? "text-navy" : "text-green"),
              render: (r) => formatCheDoDanhGia(r.cheDoDanhGia),
            },
          ]}
        />
        <PaginationBar totalRecords={pg.total} currentPage={pg.page} pageSize={pg.pageSize} onPageChange={pg.setPage} onPageSizeChange={pg.setPageSize} />
      </div>

      {modal && (
        <MauCongViecModal
          editItem={modal.type === "edit" ? modal.item : null}
          onClose={() => setModal(null)}
          onSubmit={async (m) => {
            const res = await runAction(modal.type === "edit" ? "suaMauCongViec" : "themMauCongViec", m);
            if (res.ok) setModal(null);
            return res;
          }}
        />
      )}
    </section>
  );
}

// ============================================================================
// 1.4. LichDinhKyPage
// ============================================================================
export function LichDinhKyPage({ state, runAction, showAlert }) {
  const [dvFilter, setDvFilter] = useState(0);
  const [hdFilter, setHdFilter] = useState(-1);
  const [checkedIds, setCheckedIds] = useState([]);
  const [selectedId, setSelectedId] = useState(null);
  const [modal, setModal] = useState(null);

  const dvOpts = buildDonViOptions(state, { includeAll: true, onlyBattalionAndCompany: false, activeOnly: false });

  const filtered = useMemo(() => {
    return state.lichDinhKys.filter((l) => {
      if (!isDonViVisible(state, l.maDonVi)) return false;
      if (dvFilter > 0 && l.maDonVi !== dvFilter) return false;
      if (hdFilter === 1 && !l.hoatDong) return false;
      if (hdFilter === 0 && l.hoatDong) return false;
      return true;
    });
  }, [state, dvFilter, hdFilter]);

  const pg = usePagination(filtered);
  const activeId = checkedIds[0] || selectedId;
  const activeLich = state.lichDinhKys.find((l) => l.maLich === activeId) || null;

  return (
    <section className="page-container">
      <div className="page-header-bar">
        <h1 className="page-title">LỊCH ĐỊNH KỲ</h1>
        <div className="action-btn-group">
          <ActionButton icon="/icons/add.png" onClick={() => setModal({ type: "add" })}>Thêm lịch</ActionButton>
          <ActionButton icon="/icons/edit.png" disabled={!activeLich} onClick={() => activeLich && setModal({ type: "edit", item: activeLich })}>Sửa</ActionButton>
          <ActionButton
            icon="/icons/delete.png"
            disabled={!activeLich}
            onClick={async () => {
              if (!activeLich) return;
              const res = await runAction("daoTrangThaiLichDinhKy", activeLich.maLich);
              if (!res.ok) showAlert("warning", "Thao tác không hợp lệ", res.message);
            }}
          >
            Bật/Ngừng
          </ActionButton>
          <ActionButton icon="/icons/generate.png" onClick={() => setModal({ type: "sinh" })}>Sinh công việc</ActionButton>
        </div>
      </div>

      <div className="filter-bar">
        <div className="filter-controls">
          <div className="filter-field">
            <label>Đơn vị:</label>
            <select className="qt-select" value={dvFilter} onChange={(e) => { setDvFilter(Number(e.target.value)); pg.resetPage(); }}>
              {dvOpts.map((o) => <option key={o.value} value={o.value}>{o.label}</option>)}
            </select>
          </div>
          <div className="filter-field">
            <label>Hoạt động:</label>
            <select className="qt-select" value={hdFilter} onChange={(e) => { setHdFilter(Number(e.target.value)); pg.resetPage(); }}>
              <option value={-1}>-- Tất cả --</option>
              <option value={1}>Đang hoạt động</option>
              <option value={0}>Ngừng hoạt động</option>
            </select>
          </div>
        </div>
        <ActionButton icon="/icons/search.png" variant="search" onClick={pg.resetPage}>Tìm kiếm</ActionButton>
      </div>

      <div className="page-body">
        <DataTable
          rows={pg.slice}
          rowKey={(r) => r.maLich}
          checkedKeys={checkedIds}
          onToggleCheck={(id) => setCheckedIds((p) => toggleInList(p, id))}
          selectedKey={selectedId}
          onSelectRow={(r) => setSelectedId(r.maLich)}
          columns={[
            { label: "Mã lịch", align: "center", className: "td-bold", render: (r) => `LĐK-${String(r.maLich).padStart(3, "0")}` },
            { label: "Tên mẫu", render: (r) => findMauCongViec(state, r.maMau)?.tenMau || "" },
            { label: "Đơn vị", render: (r) => tenDonViDayDu(state, r.maDonVi) },
            { label: "Thứ", align: "center", render: (r) => formatThuTrongTuan(r.thuTrongTuan) },
            { label: "Giờ bắt đầu", align: "center", render: (r) => fmtTime(r.gioBatDau) },
            { label: "Giờ kết thúc", align: "center", render: (r) => fmtTime(r.gioKetThuc) },
            { label: "Từ ngày", align: "center", render: (r) => fmtDate(r.tuNgay) },
            { label: "Đến ngày", align: "center", render: (r) => (r.denNgay ? fmtDate(r.denNgay) : "Không giới hạn") },
            {
              label: "Hoạt động",
              align: "center",
              className: (r) => (r.hoatDong ? "text-green" : "text-red"),
              render: (r) => (r.hoatDong ? "Đang hoạt động" : "Ngừng hoạt động"),
            },
          ]}
        />
        <PaginationBar totalRecords={pg.total} currentPage={pg.page} pageSize={pg.pageSize} onPageChange={pg.setPage} onPageSizeChange={pg.setPageSize} />
      </div>

      {(modal?.type === "add" || modal?.type === "edit") && (
        <LichDinhKyModal
          state={state}
          editItem={modal.type === "edit" ? modal.item : null}
          onClose={() => setModal(null)}
          onSubmit={async (l) => {
            const res = await runAction(modal.type === "edit" ? "suaLichDinhKy" : "themLichDinhKy", l);
            if (res.ok) setModal(null);
            return res;
          }}
        />
      )}
      {modal?.type === "sinh" && (
        <SinhLichModal
          state={state}
          onClose={() => setModal(null)}
          onSubmit={async (tu, den, dv, autoAssign) => {
            const res = await runAction("sinhCongViecDinhKy", tu, den, dv, autoAssign);
            if (res.ok) {
              setModal(null);
              showAlert("info", "Sinh công việc thành công", `${res.message}\nXem trong mục Công việc -> Loại Thường xuyên.`);
            }
            return res;
          }}
        />
      )}
    </section>
  );
}
