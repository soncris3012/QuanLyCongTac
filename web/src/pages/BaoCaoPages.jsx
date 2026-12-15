import React, { useMemo, useState } from "react";
import ActionButton from "../components/ActionButton.jsx";
import DataTable from "../components/DataTable.jsx";
import PaginationBar from "../components/PaginationBar.jsx";
import { usePagination } from "../components/usePagination.js";
import {
  baoCaoCaNhanMoiNhat,
  baoCaoTapTheMoiNhat,
  buildDonViOptions,
  donViHienTaiCuaQuanNhan,
  findCongViec,
  findQuanNhan,
  findViecNho,
  fmtDateTime,
  formatKetQuaBaoCao,
  formatLoaiNhanXet,
  formatTrangThaiThamGia,
  formatVaiTro,
  isDonViVisible,
  isQuanNhanVisible,
  tenDonViDayDu,
  tenNguoiDungTaiKhoan,
} from "../data/mockRepository.js";
import {
  BaoCaoCaNhanModal,
  BaoCaoTapTheModal,
  NhanXetCaNhanModal,
  ThamGiaThucTeModal,
} from "../dialogs/NghiepVuDialogs.jsx";

function toggleInList(arr, key) {
  return arr.includes(key) ? arr.filter((x) => x !== key) : [...arr, key];
}

// ============================================================================
// 4.1. BaoCaoTapThePage
// ============================================================================
export function BaoCaoTapThePage({ state, runAction, showAlert }) {
  const [cvFilter, setCvFilter] = useState(0);
  const [dvFilter, setDvFilter] = useState(0);
  const [kqFilter, setKqFilter] = useState("");
  const [checkedKeys, setCheckedKeys] = useState([]);
  const [selectedKey, setSelectedKey] = useState(
    state.phanCongDonVis[0] ? `${state.phanCongDonVis[0].maCongViec}:${state.phanCongDonVis[0].maDonVi}` : null
  );
  const [activeTab, setActiveTab] = useState("history");
  const [modal, setModal] = useState(null);

  const dvOpts = buildDonViOptions(state, { includeAll: true, onlyBattalionAndCompany: false, activeOnly: false });

  const filtered = useMemo(() => {
    return state.phanCongDonVis.filter((p) => {
      const cv = findCongViec(state, p.maCongViec);
      if (!isDonViVisible(state, p.maDonVi) && !(cv && isDonViVisible(state, cv.maDonViQuanLy))) return false;
      if (cvFilter > 0 && p.maCongViec !== cvFilter) return false;
      if (dvFilter > 0 && p.maDonVi !== dvFilter) return false;
      const latest = baoCaoTapTheMoiNhat(state, p.maCongViec, p.maDonVi);
      if (kqFilter === "CHUA_BAO_CAO" && latest) return false;
      if (kqFilter && kqFilter !== "CHUA_BAO_CAO" && (!latest || latest.ketQua !== kqFilter)) return false;
      return true;
    });
  }, [state, cvFilter, dvFilter, kqFilter]);

  const pg = usePagination(filtered);
  const activeKey = checkedKeys[0] || selectedKey;
  const [actCvId, actDvId] = activeKey ? activeKey.split(":").map(Number) : [0, 0];
  const latestBC = actCvId && actDvId ? baoCaoTapTheMoiNhat(state, actCvId, actDvId) : null;

  const historyRows = actCvId && actDvId
    ? state.baoCaoTapThes.filter((b) => b.maCongViec === actCvId && b.maDonVi === actDvId).sort((a, b) => b.lanBaoCao - a.lanBaoCao)
    : [];
  const thamGiaRows = latestBC ? state.thamGiaThucTes.filter((t) => t.maBaoCao === latestBC.maBaoCao) : [];
  const nhanXetRows = latestBC ? state.nhanXetCaNhans.filter((n) => n.maBaoCao === latestBC.maBaoCao) : [];

  return (
    <section className="page-container">
      <div className="page-header-bar">
        <h1 className="page-title">BÁO CÁO TẬP THỂ</h1>
        <div className="action-btn-group">
          <ActionButton icon="/icons/report_group.png" disabled={!actCvId || !actDvId} onClick={() => setModal({ type: "nop", maCV: actCvId, maDV: actDvId })}>
            Nộp báo cáo (lần mới)
          </ActionButton>
          <ActionButton icon="/icons/check_green.png" disabled={!latestBC} onClick={() => latestBC && setModal({ type: "tg", maBC: latestBC.maBaoCao })}>
            Ghi nhận tham gia thực tế
          </ActionButton>
          <ActionButton
            icon="/icons/users.png"
            disabled={!latestBC}
            onClick={async () => {
              if (!latestBC) return;
              const res = await runAction("diemDanhNhanhTheoDonVi", latestBC.maBaoCao);
              if (res.ok) {
                setActiveTab("tg");
                showAlert?.("info", "Điểm danh nhanh", res.message);
              } else {
                showAlert?.("warning", "Không thể điểm danh nhanh", res.message);
              }
            }}
          >
            Điểm danh nhanh
          </ActionButton>
          <ActionButton icon="/icons/edit.png" disabled={!latestBC} onClick={() => latestBC && setModal({ type: "nx", maBC: latestBC.maBaoCao })}>
            Nhận xét cá nhân
          </ActionButton>
        </div>
      </div>

      <div className="filter-bar">
        <div className="filter-controls">
          <div className="filter-field">
            <label>Công việc:</label>
            <select className="qt-select" style={{ minWidth: 210 }} value={cvFilter} onChange={(e) => { setCvFilter(Number(e.target.value)); pg.resetPage(); }}>
              <option value={0}>-- Tất cả --</option>
              {state.congViecs.map((c) => <option key={c.maCongViec} value={c.maCongViec}>{c.soCongViec} - {c.tenCongViec}</option>)}
            </select>
          </div>
          <div className="filter-field">
            <label>Đơn vị thực hiện:</label>
            <select className="qt-select" value={dvFilter} onChange={(e) => { setDvFilter(Number(e.target.value)); pg.resetPage(); }}>
              {dvOpts.map((o) => <option key={o.value} value={o.value}>{o.label}</option>)}
            </select>
          </div>
          <div className="filter-field">
            <label>Kết quả mới nhất:</label>
            <select className="qt-select" value={kqFilter} onChange={(e) => { setKqFilter(e.target.value); pg.resetPage(); }}>
              <option value="">-- Tất cả --</option>
              <option value="CHUA_BAO_CAO">Chưa báo cáo</option>
              <option value="DANG_LAM">Đang thực hiện</option>
              <option value="HOAN_THANH">Hoàn thành</option>
              <option value="KHONG_HOAN_THANH">Không hoàn thành</option>
            </select>
          </div>
        </div>
        <ActionButton icon="/icons/search.png" variant="search" onClick={pg.resetPage}>Tìm kiếm</ActionButton>
      </div>

      <div className="page-body">
        <div className="split-top">
          <DataTable
            rows={pg.slice}
            rowKey={(r) => `${r.maCongViec}:${r.maDonVi}`}
            checkedKeys={checkedKeys}
            onToggleCheck={(k) => setCheckedKeys((p) => toggleInList(p, k))}
            selectedKey={selectedKey}
            onSelectRow={(_, k) => setSelectedKey(k)}
            columns={[
              { label: "Số công việc", className: "td-bold", render: (r) => findCongViec(state, r.maCongViec)?.soCongViec || "" },
              { label: "Tên công việc", render: (r) => findCongViec(state, r.maCongViec)?.tenCongViec || "" },
              { label: "Đơn vị thực hiện", render: (r) => tenDonViDayDu(state, r.maDonVi) },
              { label: "Vai trò", align: "center", render: (r) => formatVaiTro(r.vaiTro) },
              {
                label: "Lần mới nhất",
                align: "center",
                render: (r) => {
                  const l = baoCaoTapTheMoiNhat(state, r.maCongViec, r.maDonVi);
                  return l ? `Lần ${l.lanBaoCao}` : "--";
                },
              },
              {
                label: "Thời điểm thực tế",
                align: "center",
                render: (r) => {
                  const l = baoCaoTapTheMoiNhat(state, r.maCongViec, r.maDonVi);
                  return l ? fmtDateTime(l.thucTeLuc) : "";
                },
              },
              {
                label: "Kết quả",
                align: "center",
                className: (r) => {
                  const l = baoCaoTapTheMoiNhat(state, r.maCongViec, r.maDonVi);
                  if (!l) return "text-muted";
                  return l.ketQua === "HOAN_THANH" ? "text-green" : l.ketQua === "KHONG_HOAN_THANH" ? "text-red" : "text-amber";
                },
                render: (r) => {
                  const l = baoCaoTapTheMoiNhat(state, r.maCongViec, r.maDonVi);
                  return l ? formatKetQuaBaoCao(l.ketQua) : "Chưa báo cáo";
                },
              },
              { label: "Nội dung báo cáo", render: (r) => baoCaoTapTheMoiNhat(state, r.maCongViec, r.maDonVi)?.noiDung || "" },
            ]}
          />
          <PaginationBar totalRecords={pg.total} currentPage={pg.page} pageSize={pg.pageSize} onPageChange={pg.setPage} onPageSizeChange={pg.setPageSize} />
        </div>
        <div className="split-handle" />
        <div className="split-bottom">
          <div className="tabs-header">
            {[
              ["history", `Lịch sử các lần báo cáo (${historyRows.length})`],
              ["tg", `Quân số tham gia thực tế (${thamGiaRows.length})`],
              ["nx", `Nhận xét cá nhân (${nhanXetRows.length})`],
            ].map(([k, lbl]) => (
              <button key={k} type="button" className={`tab-btn ${activeTab === k ? "active" : ""}`} onClick={() => setActiveTab(k)}>
                {lbl}
              </button>
            ))}
          </div>
          <div className="tab-body">
            {activeTab === "history" && (
              <DataTable
                hasCheckbox={false}
                rows={historyRows}
                rowKey={(r) => r.maBaoCao}
                columns={[
                  { label: "Lần BC", align: "center", key: "lanBaoCao" },
                  { label: "Thời điểm thực tế", align: "center", render: (r) => fmtDateTime(r.thucTeLuc) },
                  { label: "Kết quả", align: "center", render: (r) => formatKetQuaBaoCao(r.ketQua) },
                  { label: "Lý do", key: "lyDo" },
                  { label: "Nội dung", key: "noiDung" },
                  { label: "Người nhập", render: (r) => tenNguoiDungTaiKhoan(state, r.maNguoiNhap) },
                  { label: "Thời điểm nhập", align: "center", render: (r) => fmtDateTime(r.nhapLuc) },
                ]}
              />
            )}
            {activeTab === "tg" && (
              <DataTable
                hasCheckbox={false}
                rows={thamGiaRows}
                rowKey={(r) => `${r.maBaoCao}:${r.maQuanNhan}`}
                columns={[
                  { label: "Số hiệu", align: "center", render: (r) => findQuanNhan(state, r.maQuanNhan)?.soHieu || "" },
                  { label: "Họ và tên", render: (r) => findQuanNhan(state, r.maQuanNhan)?.hoTen || "" },
                  { label: "Đơn vị", render: (r) => tenDonViDayDu(state, donViHienTaiCuaQuanNhan(state, r.maQuanNhan)) },
                  {
                    label: "Trạng thái",
                    align: "center",
                    className: (r) => (r.trangThai === "COMAT" ? "text-green" : "text-red"),
                    render: (r) => formatTrangThaiThamGia(r.trangThai),
                  },
                  { label: "Lý do (Vắng/Miễn)", key: "lyDo" },
                ]}
              />
            )}
            {activeTab === "nx" && (
              <DataTable
                hasCheckbox={false}
                rows={nhanXetRows}
                rowKey={(r) => r.maNhanXet}
                columns={[
                  { label: "Quân nhân", render: (r) => findQuanNhan(state, r.maQuanNhan)?.hoTen || "" },
                  {
                    label: "Loại nhận xét",
                    align: "center",
                    className: (r) => (r.loai === "TICHCUC" ? "text-green" : "text-amber"),
                    render: (r) => formatLoaiNhanXet(r.loai),
                  },
                  { label: "Nội dung", key: "noiDung" },
                  { label: "Người nhận xét", render: (r) => tenNguoiDungTaiKhoan(state, r.maNguoiNhanXet) },
                  { label: "Thời điểm", align: "center", render: (r) => fmtDateTime(r.nhanXetLuc) },
                ]}
              />
            )}
          </div>
        </div>
      </div>

      {modal?.type === "nop" && (
        <BaoCaoTapTheModal
          state={state}
          maCongViec={modal.maCV}
          maDonVi={modal.maDV}
          onClose={() => setModal(null)}
          onSubmit={async (cv, dv, luc, kq, lyDo, nd) => {
            const res = await runAction("nopBaoCaoTapThe", cv, dv, luc, kq, lyDo, nd);
            if (res.ok) setModal(null);
            return res;
          }}
        />
      )}
      {modal?.type === "tg" && (
        <ThamGiaThucTeModal
          state={state}
          maBaoCao={modal.maBC}
          onClose={() => setModal(null)}
          onSubmit={async (bcId, qnId, tt, lyDo) => {
            const res = await runAction("ghiNhanThamGiaThucTe", bcId, qnId, tt, lyDo);
            if (res.ok) setModal(null);
            return res;
          }}
        />
      )}
      {modal?.type === "nx" && (
        <NhanXetCaNhanModal
          state={state}
          maBaoCao={modal.maBC}
          onClose={() => setModal(null)}
          onSubmit={async (bcId, qnId, loai, nd) => {
            const res = await runAction("themNhanXetCaNhan", bcId, qnId, loai, nd);
            if (res.ok) setModal(null);
            return res;
          }}
        />
      )}
    </section>
  );
}

// ============================================================================
// 4.2. BaoCaoCaNhanPage
// ============================================================================
export function BaoCaoCaNhanPage({ state, runAction }) {
  const [vnFilter, setVnFilter] = useState(0);
  const [kqFilter, setKqFilter] = useState("");
  const [checkedKeys, setCheckedKeys] = useState([]);
  const [selectedKey, setSelectedKey] = useState(
    state.phanCongCaNhans[0] ? `${state.phanCongCaNhans[0].maViecNho}:${state.phanCongCaNhans[0].maQuanNhan}` : null
  );
  const [modal, setModal] = useState(null);

  const visibleVns = useMemo(() => state.viecNhos.filter((v) => isDonViVisible(state, v.maDonVi)), [state]);

  const filtered = useMemo(() => {
    return state.phanCongCaNhans.filter((p) => {
      const vn = findViecNho(state, p.maViecNho);
      if (!(vn && isDonViVisible(state, vn.maDonVi)) && !isQuanNhanVisible(state, p.maQuanNhan)) return false;
      if (vnFilter > 0 && p.maViecNho !== vnFilter) return false;
      const latest = baoCaoCaNhanMoiNhat(state, p.maViecNho, p.maQuanNhan);
      if (kqFilter === "CHUA_BAO_CAO" && latest) return false;
      if (kqFilter && kqFilter !== "CHUA_BAO_CAO" && (!latest || latest.ketQua !== kqFilter)) return false;
      return true;
    });
  }, [state, vnFilter, kqFilter]);

  const pg = usePagination(filtered);
  const activeKey = checkedKeys[0] || selectedKey;
  const [actVnId, actQnId] = activeKey ? activeKey.split(":").map(Number) : [0, 0];
  const historyRows = actVnId && actQnId
    ? state.baoCaoCaNhans.filter((b) => b.maViecNho === actVnId && b.maQuanNhan === actQnId).sort((a, b) => b.lanBaoCao - a.lanBaoCao)
    : [];

  return (
    <section className="page-container">
      <div className="page-header-bar">
        <h1 className="page-title">BÁO CÁO CÁ NHÂN</h1>
        <div className="action-btn-group">
          <ActionButton icon="/icons/report_person.png" disabled={!actVnId || !actQnId} onClick={() => setModal({ maVN: actVnId, maQN: actQnId })}>
            Nộp báo cáo cá nhân (lần mới)
          </ActionButton>
        </div>
      </div>

      <div className="filter-bar">
        <div className="filter-controls">
          <div className="filter-field">
            <label>Việc nhỏ:</label>
            <select className="qt-select" style={{ minWidth: 210 }} value={vnFilter} onChange={(e) => { setVnFilter(Number(e.target.value)); pg.resetPage(); }}>
              <option value={0}>-- Tất cả --</option>
              {visibleVns.map((v) => <option key={v.maViecNho} value={v.maViecNho}>{v.tenViecNho}</option>)}
            </select>
          </div>
          <div className="filter-field">
            <label>Kết quả mới nhất:</label>
            <select className="qt-select" value={kqFilter} onChange={(e) => { setKqFilter(e.target.value); pg.resetPage(); }}>
              <option value="">-- Tất cả --</option>
              <option value="CHUA_BAO_CAO">Chưa báo cáo</option>
              <option value="DANG_LAM">Đang thực hiện</option>
              <option value="HOAN_THANH">Hoàn thành</option>
              <option value="KHONG_HOAN_THANH">Không hoàn thành</option>
            </select>
          </div>
        </div>
        <ActionButton icon="/icons/search.png" variant="search" onClick={pg.resetPage}>Tìm kiếm</ActionButton>
      </div>

      <div className="page-body">
        <div className="split-top">
          <DataTable
            rows={pg.slice}
            rowKey={(r) => `${r.maViecNho}:${r.maQuanNhan}`}
            checkedKeys={checkedKeys}
            onToggleCheck={(k) => setCheckedKeys((p) => toggleInList(p, k))}
            selectedKey={selectedKey}
            onSelectRow={(_, k) => setSelectedKey(k)}
            columns={[
              { label: "Việc nhỏ", className: "td-bold", render: (r) => findViecNho(state, r.maViecNho)?.tenViecNho || "" },
              { label: "Số hiệu", align: "center", render: (r) => findQuanNhan(state, r.maQuanNhan)?.soHieu || "" },
              { label: "Quân nhân", render: (r) => findQuanNhan(state, r.maQuanNhan)?.hoTen || "" },
              { label: "Đơn vị", render: (r) => tenDonViDayDu(state, donViHienTaiCuaQuanNhan(state, r.maQuanNhan)) },
              {
                label: "Lần mới nhất",
                align: "center",
                render: (r) => {
                  const l = baoCaoCaNhanMoiNhat(state, r.maViecNho, r.maQuanNhan);
                  return l ? `Lần ${l.lanBaoCao}` : "--";
                },
              },
              {
                label: "Thời điểm thực tế",
                align: "center",
                render: (r) => {
                  const l = baoCaoCaNhanMoiNhat(state, r.maViecNho, r.maQuanNhan);
                  return l ? fmtDateTime(l.thucTeLuc) : "";
                },
              },
              {
                label: "Kết quả",
                align: "center",
                className: (r) => {
                  const l = baoCaoCaNhanMoiNhat(state, r.maViecNho, r.maQuanNhan);
                  if (!l) return "text-muted";
                  return l.ketQua === "HOAN_THANH" ? "text-green" : l.ketQua === "KHONG_HOAN_THANH" ? "text-red" : "text-amber";
                },
                render: (r) => {
                  const l = baoCaoCaNhanMoiNhat(state, r.maViecNho, r.maQuanNhan);
                  return l ? formatKetQuaBaoCao(l.ketQua) : "Chưa báo cáo";
                },
              },
              { label: "Nội dung", render: (r) => baoCaoCaNhanMoiNhat(state, r.maViecNho, r.maQuanNhan)?.noiDung || "" },
            ]}
          />
          <PaginationBar totalRecords={pg.total} currentPage={pg.page} pageSize={pg.pageSize} onPageChange={pg.setPage} onPageSizeChange={pg.setPageSize} />
        </div>
        <div className="split-handle" />
        <div className="split-bottom">
          <div className="tabs-header">
            <button type="button" className="tab-btn active">Lịch sử các lần báo cáo cá nhân ({historyRows.length})</button>
          </div>
          <div className="tab-body">
            <DataTable
              hasCheckbox={false}
              rows={historyRows}
              rowKey={(r) => r.maBaoCaoCaNhan}
              columns={[
                { label: "Lần BC", align: "center", key: "lanBaoCao" },
                { label: "Thời điểm thực tế", align: "center", render: (r) => fmtDateTime(r.thucTeLuc) },
                { label: "Kết quả", align: "center", render: (r) => formatKetQuaBaoCao(r.ketQua) },
                { label: "Lý do", key: "lyDo" },
                { label: "Nội dung", key: "noiDung" },
                { label: "Người nhập", render: (r) => tenNguoiDungTaiKhoan(state, r.maNguoiNhap) },
                { label: "Thời điểm nhập", align: "center", render: (r) => fmtDateTime(r.nhapLuc) },
              ]}
            />
          </div>
        </div>
      </div>

      {modal && (
        <BaoCaoCaNhanModal
          state={state}
          maViecNho={modal.maVN}
          maQuanNhan={modal.maQN}
          onClose={() => setModal(null)}
          onSubmit={async (vn, qn, luc, kq, lyDo, nd) => {
            const res = await runAction("nopBaoCaoCaNhan", vn, qn, luc, kq, lyDo, nd);
            if (res.ok) setModal(null);
            return res;
          }}
        />
      )}
    </section>
  );
}
