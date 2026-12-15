import React, { useMemo, useState } from "react";
import ActionButton from "../components/ActionButton.jsx";
import DataTable from "../components/DataTable.jsx";
import PaginationBar from "../components/PaginationBar.jsx";
import { usePagination } from "../components/usePagination.js";
import {
  buildDonViOptions,
  caNhanCuaViecNho,
  donViHienTaiCuaQuanNhan,
  findCapBac,
  findChucVu,
  findCongViec,
  findQuanNhan,
  findViecNho,
  fmtDateTime,
  formatLoaiLichBan,
  formatVaiTro,
  isCongViecVisible,
  isDonViVisible,
  isQuanNhanVisible,
  kiemTraXungDot,
  tenDonViDayDu,
  tenNguoiDungTaiKhoan,
} from "../data/mockRepository.js";
import {
  LichBanModal,
  PhanCongCaNhanModal,
  PhanCongDonViModal,
  ViecNhoModal,
} from "../dialogs/NghiepVuDialogs.jsx";

function toggleInList(arr, key) {
  return arr.includes(key) ? arr.filter((x) => x !== key) : [...arr, key];
}

// ============================================================================
// 2.1. PhanCongDonViPage
// ============================================================================
export function PhanCongDonViPage({ state, runAction, showAlert }) {
  const [cvFilter, setCvFilter] = useState(0);
  const [dvFilter, setDvFilter] = useState(0);
  const [vaiTroFilter, setVaiTroFilter] = useState("");
  const [checkedKeys, setCheckedKeys] = useState([]);
  const [selectedKey, setSelectedKey] = useState(null);
  const [modal, setModal] = useState(null);

  const dvOpts = buildDonViOptions(state, { includeAll: true, onlyBattalionAndCompany: false, activeOnly: false });

  const visibleCvs = useMemo(() => state.congViecs.filter((c) => isCongViecVisible(state, c)), [state]);

  const filtered = useMemo(() => {
    return state.phanCongDonVis.filter((p) => {
      const cv = findCongViec(state, p.maCongViec);
      if (!isDonViVisible(state, p.maDonVi) && !(cv && isDonViVisible(state, cv.maDonViQuanLy))) return false;
      if (cvFilter > 0 && p.maCongViec !== cvFilter) return false;
      if (dvFilter > 0 && p.maDonVi !== dvFilter) return false;
      if (vaiTroFilter && p.vaiTro !== vaiTroFilter) return false;
      return true;
    });
  }, [state, cvFilter, dvFilter, vaiTroFilter]);

  const pg = usePagination(filtered);
  const activeKey = checkedKeys[0] || selectedKey;
  const activePC = state.phanCongDonVis.find((p) => `${p.maCongViec}:${p.maDonVi}` === activeKey) || null;

  return (
    <section className="page-container">
      <div className="page-header-bar">
        <h1 className="page-title">PHÂN CÔNG ĐƠN VỊ</h1>
        <div className="action-btn-group">
          <ActionButton icon="/icons/assign.png" onClick={() => setModal({ type: "add" })}>Phân công đơn vị</ActionButton>
          <ActionButton icon="/icons/edit.png" disabled={!activePC} onClick={() => activePC && setModal({ type: "edit", item: activePC })}>Sửa nội dung</ActionButton>
          <ActionButton
            icon="/icons/delete.png"
            disabled={!activePC}
            onClick={() => {
              if (!activePC) return;
              showAlert("confirm", "Xác nhận xóa", "Xóa phân công đơn vị đã chọn?", async () => {
                const res = await runAction("xoaPhanCongDonVi", activePC.maCongViec, activePC.maDonVi);
                if (!res.ok) showAlert("warning", "Không thể xóa phân công", res.message);
              });
            }}
          >
            Xóa phân công
          </ActionButton>
        </div>
      </div>

      <div className="filter-bar">
        <div className="filter-controls">
          <div className="filter-field">
            <label>Công việc:</label>
            <select className="qt-select" style={{ minWidth: 210 }} value={cvFilter} onChange={(e) => { setCvFilter(Number(e.target.value)); pg.resetPage(); }}>
              <option value={0}>-- Tất cả --</option>
              {visibleCvs.map((c) => <option key={c.maCongViec} value={c.maCongViec}>{c.soCongViec} - {c.tenCongViec}</option>)}
            </select>
          </div>
          <div className="filter-field">
            <label>Đơn vị nhận:</label>
            <select className="qt-select" value={dvFilter} onChange={(e) => { setDvFilter(Number(e.target.value)); pg.resetPage(); }}>
              {dvOpts.map((o) => <option key={o.value} value={o.value}>{o.label}</option>)}
            </select>
          </div>
          <div className="filter-field">
            <label>Vai trò:</label>
            <select className="qt-select" value={vaiTroFilter} onChange={(e) => { setVaiTroFilter(e.target.value); pg.resetPage(); }}>
              <option value="">-- Tất cả --</option>
              <option value="CHUTRI">Chủ trì</option>
              <option value="PHOIHOP">Phối hợp</option>
            </select>
          </div>
        </div>
        <ActionButton icon="/icons/search.png" variant="search" onClick={pg.resetPage}>Tìm kiếm</ActionButton>
      </div>

      <div className="page-body">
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
            { label: "Đơn vị nhận", render: (r) => tenDonViDayDu(state, r.maDonVi) },
            {
              label: "Vai trò",
              align: "center",
              className: (r) => (r.vaiTro === "CHUTRI" ? "text-navy" : ""),
              render: (r) => formatVaiTro(r.vaiTro),
            },
            { label: "Đơn vị giao", render: (r) => tenDonViDayDu(state, r.maDonViGiao || 0) },
            { label: "Người phụ trách", render: (r) => findQuanNhan(state, r.maNguoiPhuTrach)?.hoTen || "" },
            { label: "Nội dung phân việc", key: "noiDungPhanViec" },
            { label: "Thời điểm giao", align: "center", render: (r) => fmtDateTime(r.giaoLuc) },
          ]}
        />
        <PaginationBar totalRecords={pg.total} currentPage={pg.page} pageSize={pg.pageSize} onPageChange={pg.setPage} onPageSizeChange={pg.setPageSize} />
      </div>

      {modal && (
        <PhanCongDonViModal
          state={state}
          editPC={modal.type === "edit" ? modal.item : null}
          onClose={() => setModal(null)}
          onSubmit={async (maCV, maDV, vaiTro, nd, nguoi) => {
            const res = modal.type === "edit"
              ? await runAction("suaPhanCongDonVi", maCV, maDV, nd, nguoi)
              : await runAction("phanCongDonVi", maCV, maDV, vaiTro, nd, nguoi, null);
            if (res.ok) setModal(null);
            return res;
          }}
        />
      )}
    </section>
  );
}

// ============================================================================
// 2.2. ViecNhoCaNhanPage (kem bang quan nhan & kiem tra xung dot)
// ============================================================================
export function ViecNhoCaNhanPage({ state, runAction, showAlert }) {
  const [cvFilter, setCvFilter] = useState(0);
  const [dvFilter, setDvFilter] = useState(0);
  const [tenText, setTenText] = useState("");
  const [checkedVN, setCheckedVN] = useState([]);
  const [selectedVNId, setSelectedVNId] = useState(state.viecNhos[0]?.maViecNho || null);
  const [checkedAssignees, setCheckedAssignees] = useState([]);
  const [selectedAssigneeKey, setSelectedAssigneeKey] = useState(null);
  const [modal, setModal] = useState(null);

  const dvOpts = buildDonViOptions(state, { includeAll: true, onlyBattalionAndCompany: false, activeOnly: false });
  const visibleCvs = useMemo(() => state.congViecs.filter((c) => isCongViecVisible(state, c)), [state]);

  const filtered = useMemo(() => {
    const k = tenText.trim().toLowerCase();
    return state.viecNhos.filter((v) => {
      if (!isDonViVisible(state, v.maDonVi)) return false;
      if (cvFilter > 0 && v.maCongViec !== cvFilter) return false;
      if (dvFilter > 0 && v.maDonVi !== dvFilter) return false;
      if (k && !v.tenViecNho.toLowerCase().includes(k) && !v.noiDung.toLowerCase().includes(k)) return false;
      return true;
    });
  }, [state, cvFilter, dvFilter, tenText]);

  const pg = usePagination(filtered);
  const activeVNId = checkedVN[0] || selectedVNId;
  const activeVN = findViecNho(state, activeVNId);
  const assignees = activeVN ? caNhanCuaViecNho(state, activeVN.maViecNho) : [];

  const activeAssigneeKey = checkedAssignees[0] || selectedAssigneeKey;

  return (
    <section className="page-container">
      <div className="page-header-bar">
        <h1 className="page-title">VIỆC NHỎ &amp; PHÂN CÔNG CÁ NHÂN</h1>
        <div className="action-btn-group">
          <ActionButton icon="/icons/add.png" onClick={() => setModal({ type: "chia" })}>Chia việc nhỏ</ActionButton>
          <ActionButton
            icon="/icons/assign.png"
            disabled={!activeVN}
            onClick={() => activeVN && setModal({ type: "giao", maViecNho: activeVN.maViecNho })}
          >
            Giao cá nhân
          </ActionButton>
          <ActionButton
            icon="/icons/delete.png"
            disabled={!activeVN || !activeAssigneeKey}
            onClick={async () => {
              if (!activeVN || !activeAssigneeKey) return;
              const [, qnId] = String(activeAssigneeKey).split(":").map(Number);
              const res = await runAction("xoaPhanCongCaNhan", activeVN.maViecNho, qnId);
              if (!res.ok) showAlert("warning", "Không thể gỡ phân công", res.message);
            }}
          >
            Gỡ cá nhân
          </ActionButton>
        </div>
      </div>

      <div className="filter-bar">
        <div className="filter-controls">
          <div className="filter-field">
            <label>Công việc gốc:</label>
            <select className="qt-select" style={{ minWidth: 190 }} value={cvFilter} onChange={(e) => { setCvFilter(Number(e.target.value)); pg.resetPage(); }}>
              <option value={0}>-- Tất cả --</option>
              {visibleCvs.map((c) => <option key={c.maCongViec} value={c.maCongViec}>{c.soCongViec} - {c.tenCongViec}</option>)}
            </select>
          </div>
          <div className="filter-field">
            <label>Đơn vị chia việc:</label>
            <select className="qt-select" value={dvFilter} onChange={(e) => { setDvFilter(Number(e.target.value)); pg.resetPage(); }}>
              {dvOpts.map((o) => <option key={o.value} value={o.value}>{o.label}</option>)}
            </select>
          </div>
          <div className="filter-field">
            <label>Tên việc nhỏ:</label>
            <input className="qt-input" placeholder="Tìm tên việc nhỏ..." value={tenText} onChange={(e) => { setTenText(e.target.value); pg.resetPage(); }} />
          </div>
        </div>
        <ActionButton icon="/icons/search.png" variant="search" onClick={pg.resetPage}>Tìm kiếm</ActionButton>
      </div>

      <div className="page-body">
        <div className="split-top">
          <DataTable
            rows={pg.slice}
            rowKey={(r) => r.maViecNho}
            checkedKeys={checkedVN}
            onToggleCheck={(id) => setCheckedVN((p) => toggleInList(p, id))}
            selectedKey={selectedVNId}
            onSelectRow={(r) => { setSelectedVNId(r.maViecNho); setCheckedAssignees([]); setSelectedAssigneeKey(null); }}
            columns={[
              { label: "Mã", align: "center", className: "td-bold", render: (r) => `VN-${r.maViecNho}` },
              { label: "Công việc gốc", render: (r) => findCongViec(state, r.maCongViec)?.soCongViec || "" },
              { label: "Đơn vị chia việc", render: (r) => tenDonViDayDu(state, r.maDonVi) },
              { label: "Tên việc nhỏ", key: "tenViecNho", className: "td-bold" },
              { label: "Việc nhỏ cha", render: (r) => findViecNho(state, r.maViecNhoCha)?.tenViecNho || "" },
              { label: "Bắt đầu", align: "center", render: (r) => fmtDateTime(r.batDau) },
              { label: "Kết thúc", align: "center", render: (r) => fmtDateTime(r.ketThuc) },
              { label: "Số cá nhân", align: "center", render: (r) => caNhanCuaViecNho(state, r.maViecNho).length },
            ]}
          />
          <PaginationBar totalRecords={pg.total} currentPage={pg.page} pageSize={pg.pageSize} onPageChange={pg.setPage} onPageSizeChange={pg.setPageSize} />
        </div>
        <div className="split-handle" />
        <div className="split-bottom">
          <div className="tabs-header">
            <button type="button" className="tab-btn active">
              Quân nhân được phân công thực hiện ({assignees.length})
            </button>
          </div>
          <div className="tab-body">
            <DataTable
              rows={assignees}
              rowKey={(r) => `${r.maViecNho}:${r.maQuanNhan}`}
              checkedKeys={checkedAssignees}
              onToggleCheck={(k) => setCheckedAssignees((p) => toggleInList(p, k))}
              selectedKey={selectedAssigneeKey}
              onSelectRow={(_, k) => setSelectedAssigneeKey(k)}
              columns={[
                { label: "Số hiệu", align: "center", render: (r) => findQuanNhan(state, r.maQuanNhan)?.soHieu || "" },
                { label: "Họ và tên", render: (r) => findQuanNhan(state, r.maQuanNhan)?.hoTen || "" },
                { label: "Cấp bậc", render: (r) => findCapBac(state, findQuanNhan(state, r.maQuanNhan)?.maCapBac)?.tenCapBac || "" },
                { label: "Chức vụ", render: (r) => findChucVu(state, findQuanNhan(state, r.maQuanNhan)?.maChucVu)?.tenChucVu || "" },
                { label: "Đơn vị", render: (r) => tenDonViDayDu(state, donViHienTaiCuaQuanNhan(state, r.maQuanNhan)) },
                { label: "Thời điểm giao", align: "center", render: (r) => fmtDateTime(r.giaoLuc) },
                {
                  label: "Cảnh báo lịch",
                  className: (r) => {
                    if (!activeVN) return "";
                    const xd = kiemTraXungDot(state, r.maQuanNhan, activeVN.batDau, activeVN.ketThuc, activeVN.maViecNho);
                    return xd.mucDo === "CUNG" ? "text-red" : xd.mucDo === "MEM" ? "text-amber" : "text-green";
                  },
                  render: (r) => {
                    if (!activeVN) return "";
                    const xd = kiemTraXungDot(state, r.maQuanNhan, activeVN.batDau, activeVN.ketThuc, activeVN.maViecNho);
                    return xd.mucDo === "KHONG_GHI_NHAN" ? "Không xung đột" : xd.chiTiet;
                  },
                },
              ]}
            />
          </div>
        </div>
      </div>

      {modal?.type === "chia" && (
        <ViecNhoModal
          state={state}
          initialCongViecId={activeVN?.maCongViec || 0}
          initialDonViId={activeVN?.maDonVi || 0}
          onClose={() => setModal(null)}
          onSubmit={async (vn) => {
            const res = await runAction("chiaViecNho", vn);
            if (res.ok) setModal(null);
            return res;
          }}
        />
      )}
      {modal?.type === "giao" && (
        <PhanCongCaNhanModal
          state={state}
          maViecNho={modal.maViecNho}
          onClose={() => setModal(null)}
          onAskConfirm={(title, msg, onYes) => {
            showAlert("confirm", title, msg, () => {
              const res2 = onYes();
              if (res2?.ok) setModal(null);
            });
          }}
          onSubmit={async (vnId, qnId, allowSoft) => {
            const res = await runAction("phanCongCaNhan", vnId, qnId, allowSoft);
            if (res.ok) setModal(null);
            return res;
          }}
        />
      )}
    </section>
  );
}

// ============================================================================
// 2.3. LichBanPage
// ============================================================================
export function LichBanPage({ state, runAction, showAlert }) {
  const [dvFilter, setDvFilter] = useState(0);
  const [loaiFilter, setLoaiFilter] = useState("");
  const [qnText, setQnText] = useState("");
  const [checkedIds, setCheckedIds] = useState([]);
  const [selectedId, setSelectedId] = useState(null);
  const [modal, setModal] = useState(false);

  const dvOpts = buildDonViOptions(state, { includeAll: true, onlyBattalionAndCompany: false, activeOnly: false });

  const filtered = useMemo(() => {
    const k = qnText.trim().toLowerCase();
    return state.lichBans.filter((lb) => {
      if (!isQuanNhanVisible(state, lb.maQuanNhan)) return false;
      const qn = findQuanNhan(state, lb.maQuanNhan);
      const dvId = qn ? donViHienTaiCuaQuanNhan(state, qn.maQuanNhan) : 0;
      if (dvFilter > 0 && dvId !== dvFilter) return false;
      if (loaiFilter && lb.loaiBan !== loaiFilter) return false;
      if (k && !qn?.soHieu.toLowerCase().includes(k) && !qn?.hoTen.toLowerCase().includes(k) && !lb.lyDo.toLowerCase().includes(k)) return false;
      return true;
    });
  }, [state, dvFilter, loaiFilter, qnText]);

  const pg = usePagination(filtered);
  const activeId = checkedIds[0] || selectedId;

  return (
    <section className="page-container">
      <div className="page-header-bar">
        <h1 className="page-title">LỊCH BẬN QUÂN NHÂN</h1>
        <div className="action-btn-group">
          <ActionButton icon="/icons/add.png" onClick={() => setModal(true)}>Thêm lịch bận</ActionButton>
          <ActionButton
            icon="/icons/delete.png"
            disabled={!activeId}
            onClick={() => {
              if (!activeId) return;
              showAlert("confirm", "Xác nhận xóa", "Xóa lịch bận đã chọn?", async () => {
                const res = await runAction("xoaLichBan", activeId);
                if (!res.ok) showAlert("warning", "Không thể xóa", res.message);
              });
            }}
          >
            Xóa lịch bận
          </ActionButton>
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
            <label>Loại bận:</label>
            <select className="qt-select" value={loaiFilter} onChange={(e) => { setLoaiFilter(e.target.value); pg.resetPage(); }}>
              <option value="">-- Tất cả --</option>
              <option value="CUNG">Bận cứng</option>
              <option value="MEM">Bận mềm</option>
            </select>
          </div>
          <div className="filter-field">
            <label>Tìm:</label>
            <input className="qt-input" placeholder="Tìm số hiệu, họ tên hoặc lý do..." value={qnText} onChange={(e) => { setQnText(e.target.value); pg.resetPage(); }} />
          </div>
        </div>
        <ActionButton icon="/icons/search.png" variant="search" onClick={pg.resetPage}>Tìm kiếm</ActionButton>
      </div>

      <div className="page-body">
        <DataTable
          rows={pg.slice}
          rowKey={(r) => r.maLichBan}
          checkedKeys={checkedIds}
          onToggleCheck={(id) => setCheckedIds((p) => toggleInList(p, id))}
          selectedKey={selectedId}
          onSelectRow={(r) => setSelectedId(r.maLichBan)}
          columns={[
            { label: "Mã", align: "center", className: "td-bold", render: (r) => `LB-${r.maLichBan}` },
            { label: "Số hiệu", align: "center", render: (r) => findQuanNhan(state, r.maQuanNhan)?.soHieu || "" },
            { label: "Họ và tên", render: (r) => findQuanNhan(state, r.maQuanNhan)?.hoTen || "" },
            { label: "Đơn vị", render: (r) => tenDonViDayDu(state, donViHienTaiCuaQuanNhan(state, r.maQuanNhan)) },
            {
              label: "Loại bận",
              align: "center",
              className: (r) => (r.loaiBan === "CUNG" ? "text-red" : "text-amber"),
              render: (r) => formatLoaiLichBan(r.loaiBan),
            },
            { label: "Bắt đầu", align: "center", render: (r) => fmtDateTime(r.batDau) },
            { label: "Kết thúc", align: "center", render: (r) => fmtDateTime(r.ketThuc) },
            { label: "Lý do", key: "lyDo" },
            { label: "Người nhập", render: (r) => tenNguoiDungTaiKhoan(state, r.maNguoiNhap) },
          ]}
        />
        <PaginationBar totalRecords={pg.total} currentPage={pg.page} pageSize={pg.pageSize} onPageChange={pg.setPage} onPageSizeChange={pg.setPageSize} />
      </div>

      {modal && (
        <LichBanModal
          state={state}
          onClose={() => setModal(false)}
          onSubmit={async (lb) => {
            const res = await runAction("themLichBan", lb);
            if (res.ok) setModal(false);
            return res;
          }}
        />
      )}
    </section>
  );
}
