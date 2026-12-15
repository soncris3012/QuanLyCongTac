import React, { useMemo, useState } from "react";
import ActionButton from "../components/ActionButton.jsx";
import DataTable from "../components/DataTable.jsx";
import PaginationBar from "../components/PaginationBar.jsx";
import { usePagination } from "../components/usePagination.js";
import {
  buildDonViOptions,
  demQuanSoDonVi,
  donViHienTaiCuaQuanNhan,
  exportRowsToCsv,
  findCapBac,
  findChucVu,
  findDonVi,
  findQuanNhan,
  fmtDateTime,
  formatCapDonVi,
  isQuanNhanVisible,
  tenDonViDayDu,
  visibleDonViIdSet,
} from "../data/mockRepository.js";
import {
  DanhMucModal,
  DieuChuyenModal,
  DonViModal,
  QuanNhanModal,
} from "../dialogs/HeThongDialogs.jsx";

function toggleInList(arr, id) {
  return arr.includes(id) ? arr.filter((x) => x !== id) : [...arr, id];
}

// ============================================================================
// 6.1. DonViPage (Cay don vi 3 tang)
// ============================================================================
export function DonViPage({ state, runAction, showAlert }) {
  const [searchText, setSearchText] = useState("");
  const [capFilter, setCapFilter] = useState("");
  const [selectedId, setSelectedId] = useState(state.donVis[0]?.maDonVi || null);
  const [expandedIds, setExpandedIds] = useState(() => {
    const init = {};
    state.donVis.forEach((d) => { init[d.maDonVi] = true; });
    return init;
  });
  const [modal, setModal] = useState(null);

  const flatRows = useMemo(() => {
    const scope = visibleDonViIdSet(state);
    const scopedDvs = state.donVis.filter((d) => scope.has(d.maDonVi));
    const key = searchText.trim().toLowerCase();
    const match = (d) => (!key || d.tenDonVi.toLowerCase().includes(key) || d.kyHieu.toLowerCase().includes(key)) && (!capFilter || d.capDonVi === capFilter);
    const hasFilter = Boolean(key || capFilter);
    const out = [];
    const visitNode = (dv, depth) => {
      const children = scopedDvs.filter((c) => c.maDonViCha === dv.maDonVi);
      if (!hasFilter || match(dv)) {
        out.push({ ...dv, depth, hasChild: children.length > 0 });
      }
      if (hasFilter || expandedIds[dv.maDonVi]) {
        for (const child of children) visitNode(child, depth + 1);
      }
    };
    const roots = scopedDvs.filter((d) => !d.maDonViCha || !scope.has(d.maDonViCha));
    for (const root of roots) visitNode(root, 0);
    return out;
  }, [state, searchText, capFilter, expandedIds]);

  const activeDV = selectedId ? findDonVi(state, selectedId) : null;

  return (
    <section className="page-container">
      <div className="page-header-bar">
        <h1 className="page-title">ĐƠN VỊ TỔ CHỨC (CÂY 3 TẦNG)</h1>
        <div className="action-btn-group">
          <ActionButton icon="/icons/add.png" onClick={() => setModal({ type: "add" })}>Thêm đơn vị</ActionButton>
          <ActionButton icon="/icons/edit.png" disabled={!activeDV} onClick={() => activeDV && setModal({ type: "edit", item: activeDV })}>Sửa đơn vị</ActionButton>
          <ActionButton
            icon="/icons/delete.png"
            disabled={!activeDV}
            onClick={async () => {
              if (!activeDV) return;
              const res = await runAction("daoTrangThaiDonVi", activeDV.maDonVi);
              if (!res.ok) showAlert?.("warning", "Thao tác không hợp lệ", res.message);
            }}
          >
            Bật/Ngừng
          </ActionButton>
        </div>
      </div>

      <div className="filter-bar">
        <div className="filter-controls">
          <div className="filter-field">
            <label>Tìm đơn vị:</label>
            <input className="qt-input" placeholder="Tìm ký hiệu hoặc tên đơn vị..." value={searchText} onChange={(e) => setSearchText(e.target.value)} />
          </div>
          <div className="filter-field">
            <label>Cấp đơn vị:</label>
            <select className="qt-select" value={capFilter} onChange={(e) => setCapFilter(e.target.value)}>
              <option value="">-- Tất cả --</option>
              <option value="TIEUDOAN">Tiểu đoàn</option>
              <option value="DAIDOI">Đại đội</option>
              <option value="LOPCN">Lớp chuyên ngành</option>
            </select>
          </div>
        </div>
        <ActionButton icon="/icons/search.png" variant="search" onClick={() => {}}>Tìm kiếm</ActionButton>
      </div>

      <div className="page-body">
        <div className="table-scroll">
          <table className="qt-table">
            <thead>
              <tr>
                <th>Đơn vị (Cây tổ chức)</th>
                <th>Ký hiệu</th>
                <th>Cấp đơn vị</th>
                <th>Quân số hiện tại</th>
                <th>Trạng thái</th>
              </tr>
            </thead>
            <tbody>
              {flatRows.map((dv) => {
                const isSelected = selectedId === dv.maDonVi;
                const isOpen = Boolean(expandedIds[dv.maDonVi]);
                return (
                  <tr
                    key={dv.maDonVi}
                    className={isSelected ? "selected" : ""}
                    onClick={() => setSelectedId(dv.maDonVi)}
                  >
                    <td style={{ paddingLeft: 10 + dv.depth * 22, fontWeight: dv.depth < 2 ? 700 : 400 }}>
                      <span style={{ display: "inline-flex", alignItems: "center", gap: 6 }}>
                        {dv.hasChild ? (
                          <button
                            type="button"
                            onClick={(e) => {
                              e.stopPropagation();
                              setExpandedIds((p) => ({ ...p, [dv.maDonVi]: !p[dv.maDonVi] }));
                            }}
                            style={{ border: "1px solid #cbd5e1", background: "#fff", width: 16, height: 16, fontSize: 10, cursor: "pointer", padding: 0 }}
                          >
                            {isOpen ? "-" : "+"}
                          </button>
                        ) : (
                          <span style={{ width: 16, display: "inline-block" }} />
                        )}
                        <img src={dv.depth < 2 ? "/icons/org_tree.png" : "/icons/users.png"} alt="" style={{ width: 15, height: 15 }} />
                        <span>{dv.tenDonVi}</span>
                      </span>
                    </td>
                    <td className="td-center td-bold">{dv.kyHieu}</td>
                    <td className="td-center">{formatCapDonVi(dv.capDonVi)}</td>
                    <td className="td-center">{demQuanSoDonVi(state, dv.maDonVi, true)}</td>
                    <td className={`td-center ${dv.hoatDong ? "text-green" : "text-red"}`}>
                      {dv.hoatDong ? "Đang hoạt động" : "Ngừng hoạt động"}
                    </td>
                  </tr>
                );
              })}
            </tbody>
          </table>
        </div>
      </div>

      {modal && (
        <DonViModal
          state={state}
          editItem={modal.type === "edit" ? modal.item : null}
          onClose={() => setModal(null)}
          onSubmit={async (dv) => {
            const res = await runAction(modal.type === "edit" ? "suaDonVi" : "themDonVi", dv);
            if (res.ok) setModal(null);
            return res;
          }}
        />
      )}
    </section>
  );
}

// ============================================================================
// 6.2. QuanNhanPage
// ============================================================================
export function QuanNhanPage({ state, runAction, showAlert }) {
  const [keyText, setKeyText] = useState("");
  const [dvFilter, setDvFilter] = useState(0);
  const [cbFilter, setCbFilter] = useState(0);
  const [cvFilter, setCvFilter] = useState(0);
  const [checkedIds, setCheckedIds] = useState([]);
  const [selectedId, setSelectedId] = useState(state.quanNhans[0]?.maQuanNhan || null);
  const [modal, setModal] = useState(null);

  const dvOpts = buildDonViOptions(state, { includeAll: true, onlyBattalionAndCompany: false, activeOnly: false });

  const filtered = useMemo(() => {
    const k = keyText.trim().toLowerCase();
    return state.quanNhans.filter((q) => {
      if (!isQuanNhanVisible(state, q.maQuanNhan)) return false;
      if (k && !q.soHieu.toLowerCase().includes(k) && !q.hoTen.toLowerCase().includes(k)) return false;
      if (dvFilter > 0 && donViHienTaiCuaQuanNhan(state, q.maQuanNhan) !== dvFilter) return false;
      if (cbFilter > 0 && q.maCapBac !== cbFilter) return false;
      if (cvFilter > 0 && q.maChucVu !== cvFilter) return false;
      return true;
    });
  }, [state, keyText, dvFilter, cbFilter, cvFilter]);

  const pg = usePagination(filtered);
  const activeId = checkedIds[0] || selectedId;
  const activeQN = activeId ? findQuanNhan(state, activeId) : null;
  const qtRows = activeId
    ? state.quaTrinhDonVis.filter((q) => q.maQuanNhan === activeId).sort((a, b) => (a.tuLuc < b.tuLuc ? 1 : -1))
    : [];

  const handleCsv = () => {
    exportRowsToCsv(
      ["Số hiệu", "Họ và tên", "Cấp bậc", "Chức vụ", "Đơn vị hiện tại", "Trạng thái"],
      filtered.map((q) => [
        q.soHieu,
        q.hoTen,
        findCapBac(state, q.maCapBac)?.tenCapBac || "",
        findChucVu(state, q.maChucVu)?.tenChucVu || "",
        tenDonViDayDu(state, donViHienTaiCuaQuanNhan(state, q.maQuanNhan)),
        q.hoatDong ? "Đang công tác" : "Ngừng hoạt động",
      ]),
      "DanhSachQuanNhan.csv"
    );
    showAlert("info", "Xuất CSV thành công", `Đã xuất ${filtered.length} quân nhân ra DanhSachQuanNhan.csv.`);
  };

  return (
    <section className="page-container">
      <div className="page-header-bar">
        <h1 className="page-title">QUÂN NHÂN &amp; QUÁ TRÌNH CÔNG TÁC</h1>
        <div className="action-btn-group">
          <ActionButton icon="/icons/add.png" onClick={() => setModal({ type: "add" })}>Thêm quân nhân</ActionButton>
          <ActionButton icon="/icons/assign.png" disabled={!activeQN} onClick={() => activeQN && setModal({ type: "dc", item: activeQN })}>
            Điều chuyển đơn vị
          </ActionButton>
          <ActionButton icon="/icons/csv.png" onClick={handleCsv}>Xuất CSV</ActionButton>
        </div>
      </div>

      <div className="filter-bar">
        <div className="filter-controls">
          <div className="filter-field">
            <label>Tìm kiếm:</label>
            <input className="qt-input" style={{ width: 170 }} placeholder="Tìm số hiệu hoặc họ tên..." value={keyText} onChange={(e) => { setKeyText(e.target.value); pg.resetPage(); }} />
          </div>
          <div className="filter-field">
            <label>Đơn vị:</label>
            <select className="qt-select" value={dvFilter} onChange={(e) => { setDvFilter(Number(e.target.value)); pg.resetPage(); }}>
              {dvOpts.map((o) => <option key={o.value} value={o.value}>{o.label}</option>)}
            </select>
          </div>
          <div className="filter-field">
            <label>Cấp bậc:</label>
            <select className="qt-select" value={cbFilter} onChange={(e) => { setCbFilter(Number(e.target.value)); pg.resetPage(); }}>
              <option value={0}>-- Tất cả --</option>
              {state.capBacs.map((c) => <option key={c.maCapBac} value={c.maCapBac}>{c.tenCapBac}</option>)}
            </select>
          </div>
          <div className="filter-field">
            <label>Chức vụ:</label>
            <select className="qt-select" value={cvFilter} onChange={(e) => { setCvFilter(Number(e.target.value)); pg.resetPage(); }}>
              <option value={0}>-- Tất cả --</option>
              {state.chucVus.map((c) => <option key={c.maChucVu} value={c.maChucVu}>{c.tenChucVu}</option>)}
            </select>
          </div>
        </div>
        <ActionButton icon="/icons/search.png" variant="search" onClick={pg.resetPage}>Tìm kiếm</ActionButton>
      </div>

      <div className="page-body">
        <div className="split-top">
          <DataTable
            rows={pg.slice}
            rowKey={(r) => r.maQuanNhan}
            checkedKeys={checkedIds}
            onToggleCheck={(id) => setCheckedIds((p) => toggleInList(p, id))}
            selectedKey={selectedId}
            onSelectRow={(r) => setSelectedId(r.maQuanNhan)}
            columns={[
              { label: "Số hiệu", align: "center", className: "td-bold", key: "soHieu" },
              { label: "Họ và tên", key: "hoTen" },
              { label: "Cấp bậc", render: (r) => findCapBac(state, r.maCapBac)?.tenCapBac || "" },
              { label: "Chức vụ", render: (r) => findChucVu(state, r.maChucVu)?.tenChucVu || "" },
              { label: "Đơn vị hiện tại", render: (r) => tenDonViDayDu(state, donViHienTaiCuaQuanNhan(state, r.maQuanNhan)) },
              {
                label: "Trạng thái",
                align: "center",
                className: (r) => (r.hoatDong ? "text-green" : "text-red"),
                render: (r) => (r.hoatDong ? "Đang công tác" : "Ngừng hoạt động"),
              },
            ]}
          />
          <PaginationBar totalRecords={pg.total} currentPage={pg.page} pageSize={pg.pageSize} onPageChange={pg.setPage} onPageSizeChange={pg.setPageSize} />
        </div>
        <div className="split-handle" />
        <div className="split-bottom">
          <div className="tabs-header">
            <button type="button" className="tab-btn active">Quá trình công tác theo đơn vị ({qtRows.length})</button>
          </div>
          <div className="tab-body">
            <DataTable
              hasCheckbox={false}
              rows={qtRows}
              rowKey={(r) => `${r.maQuanNhan}:${r.tuLuc}`}
              columns={[
                { label: "Đơn vị công tác", render: (r) => findDonVi(state, r.maDonVi)?.tenDonVi || "" },
                { label: "Ký hiệu", align: "center", render: (r) => findDonVi(state, r.maDonVi)?.kyHieu || "" },
                { label: "Từ thời điểm", align: "center", render: (r) => fmtDateTime(r.tuLuc) },
                { label: "Đến thời điểm", align: "center", render: (r) => (r.denLuc ? fmtDateTime(r.denLuc) : "Hiện nay") },
                { label: "Trạng thái", align: "center", className: (r) => (r.denLuc ? "text-muted" : "text-green"), render: (r) => (r.denLuc ? "Đã chuyển đi" : "Đơn vị hiện tại") },
              ]}
            />
          </div>
        </div>
      </div>

      {modal?.type === "add" && (
        <QuanNhanModal
          state={state}
          onClose={() => setModal(null)}
          onSubmit={async (qn, dvId, tu) => {
            const res = await runAction("themQuanNhan", qn, dvId, tu);
            if (res.ok) setModal(null);
            return res;
          }}
        />
      )}
      {modal?.type === "dc" && (
        <DieuChuyenModal
          state={state}
          qn={modal.item}
          onClose={() => setModal(null)}
          onSubmit={async (qnId, dvMoi, td) => {
            const res = await runAction("dieuChuyenQuanNhan", qnId, dvMoi, td);
            if (res.ok) setModal(null);
            return res;
          }}
        />
      )}
    </section>
  );
}

// ============================================================================
// 6.3. DanhMucPage (4 tab: CapBac, ChucVu, MucDanhGia, ChucNang)
// ============================================================================
export function DanhMucPage({ state, runAction }) {
  const [searchText, setSearchText] = useState("");
  const [tab, setTab] = useState("CAPBAC");
  const [modalKind, setModalKind] = useState(null);

  const k = searchText.trim().toLowerCase();
  const capBacs = state.capBacs.filter((c) => !k || c.tenCapBac.toLowerCase().includes(k));
  const chucVus = state.chucVus.filter((c) => !k || c.tenChucVu.toLowerCase().includes(k));
  const mucDGs = state.mucDanhGias.filter((c) => !k || c.tenMuc.toLowerCase().includes(k));
  const chucNangs = state.chucNangs.filter((c) => !k || c.maChucNang.toLowerCase().includes(k) || c.tenChucNang.toLowerCase().includes(k));

  return (
    <section className="page-container">
      <div className="page-header-bar">
        <h1 className="page-title">DANH MỤC HỆ THỐNG</h1>
        <div className="action-btn-group">
          <ActionButton
            icon="/icons/add.png"
            disabled={tab === "CHUCNANG"}
            onClick={() => setModalKind(tab)}
          >
            Thêm mục mới
          </ActionButton>
        </div>
      </div>

      <div className="filter-bar">
        <div className="filter-controls">
          <div className="filter-field">
            <label>Tìm danh mục:</label>
            <input className="qt-input" style={{ width: 220 }} placeholder="Tìm tên danh mục..." value={searchText} onChange={(e) => setSearchText(e.target.value)} />
          </div>
        </div>
        <ActionButton icon="/icons/search.png" variant="search" onClick={() => {}}>Tìm kiếm</ActionButton>
      </div>

      <div className="page-body">
        <div className="tabs-header">
          {[
            ["CAPBAC", `Cấp bậc (${capBacs.length})`],
            ["CHUCVU", `Chức vụ (${chucVus.length})`],
            ["MUCDG", `Mức đánh giá (${mucDGs.length})`],
            ["CHUCNANG", `Chức năng hệ thống (${chucNangs.length})`],
          ].map(([id, lbl]) => (
            <button key={id} type="button" className={`tab-btn ${tab === id ? "active" : ""}`} onClick={() => setTab(id)}>
              {lbl}
            </button>
          ))}
        </div>
        <div className="tab-body">
          {tab === "CAPBAC" && (
            <DataTable
              rows={capBacs}
              rowKey={(r) => r.maCapBac}
              columns={[{ label: "Mã", align: "center", key: "maCapBac" }, { label: "Tên cấp bậc", key: "tenCapBac" }]}
            />
          )}
          {tab === "CHUCVU" && (
            <DataTable
              rows={chucVus}
              rowKey={(r) => r.maChucVu}
              columns={[{ label: "Mã", align: "center", key: "maChucVu" }, { label: "Tên chức vụ", key: "tenChucVu" }]}
            />
          )}
          {tab === "MUCDG" && (
            <DataTable
              rows={mucDGs}
              rowKey={(r) => r.maMuc}
              columns={[{ label: "Mã", align: "center", key: "maMuc" }, { label: "Tên mức đánh giá", key: "tenMuc" }]}
            />
          )}
          {tab === "CHUCNANG" && (
            <DataTable
              rows={chucNangs}
              rowKey={(r) => r.maChucNang}
              columns={[{ label: "Mã chức năng", className: "td-bold", key: "maChucNang" }, { label: "Tên chức năng", key: "tenChucNang" }]}
            />
          )}
        </div>
      </div>

      {modalKind && (
        <DanhMucModal
          kind={modalKind}
          onClose={() => setModalKind(null)}
          onSubmit={async (kind, ten) => {
            const res = await runAction("themDanhMuc", kind, ten);
            if (res.ok) setModalKind(null);
            return res;
          }}
        />
      )}
    </section>
  );
}
