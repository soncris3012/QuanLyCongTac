import React, { useMemo, useState } from "react";
import ActionButton from "../components/ActionButton.jsx";
import DataTable from "../components/DataTable.jsx";
import PaginationBar from "../components/PaginationBar.jsx";
import { usePagination } from "../components/usePagination.js";
import {
  buildDonViOptions,
  danhGiaCaNhanMoiNhat,
  danhGiaTapTheMoiNhat,
  findCongViec,
  findMucDanhGia,
  findQuanNhan,
  findViecNho,
  fmtDateTime,
  formatCheDoDanhGia,
  formatKetQuaBaoCao,
  isDonViVisible,
  isQuanNhanVisible,
  tenDonViDayDu,
  tenNguoiDungTaiKhoan,
} from "../data/mockRepository.js";
import { DanhGiaModal } from "../dialogs/NghiepVuDialogs.jsx";

function toggleInList(arr, id) {
  return arr.includes(id) ? arr.filter((x) => x !== id) : [...arr, id];
}

// ============================================================================
// 5.1. DanhGiaTapThePage
// ============================================================================
export function DanhGiaTapThePage({ state, runAction }) {
  const [dvFilter, setDvFilter] = useState(0);
  const [cheDoFilter, setCheDoFilter] = useState("");
  const [checkedIds, setCheckedIds] = useState([]);
  const [selectedId, setSelectedId] = useState(state.baoCaoTapThes[0]?.maBaoCao || null);
  const [modal, setModal] = useState(null);

  const dvOpts = buildDonViOptions(state, { includeAll: true, onlyBattalionAndCompany: false, activeOnly: false });

  const filtered = useMemo(() => {
    return state.baoCaoTapThes.filter((bc) => {
      const cv = findCongViec(state, bc.maCongViec);
      if (!isDonViVisible(state, bc.maDonVi) && !(cv && isDonViVisible(state, cv.maDonViQuanLy))) return false;
      if (dvFilter > 0 && bc.maDonVi !== dvFilter) return false;
      if (cheDoFilter && cv?.cheDoDanhGia !== cheDoFilter) return false;
      return true;
    });
  }, [state, dvFilter, cheDoFilter]);

  const pg = usePagination(filtered);
  const activeId = checkedIds[0] || selectedId;
  const historyRows = activeId
    ? state.danhGiaTapThes.filter((d) => d.maBaoCao === activeId).sort((a, b) => b.lanDanhGia - a.lanDanhGia)
    : [];

  return (
    <section className="page-container">
      <div className="page-header-bar">
        <h1 className="page-title">ĐÁNH GIÁ TẬP THỂ</h1>
        <div className="action-btn-group">
          <ActionButton icon="/icons/star_eval.png" disabled={!activeId} onClick={() => activeId && setModal(activeId)}>
            Đánh giá kết quả (lần mới)
          </ActionButton>
        </div>
      </div>

      <div className="filter-bar">
        <div className="filter-controls">
          <div className="filter-field">
            <label>Đơn vị báo cáo:</label>
            <select className="qt-select" value={dvFilter} onChange={(e) => { setDvFilter(Number(e.target.value)); pg.resetPage(); }}>
              {dvOpts.map((o) => <option key={o.value} value={o.value}>{o.label}</option>)}
            </select>
          </div>
          <div className="filter-field">
            <label>Chế độ đánh giá:</label>
            <select className="qt-select" value={cheDoFilter} onChange={(e) => { setCheDoFilter(e.target.value); pg.resetPage(); }}>
              <option value="">-- Tất cả --</option>
              <option value="XACNHAN">Xác nhận</option>
              <option value="CHATLUONG">Chất lượng</option>
            </select>
          </div>
        </div>
        <ActionButton icon="/icons/search.png" variant="search" onClick={pg.resetPage}>Tìm kiếm</ActionButton>
      </div>

      <div className="page-body">
        <div className="split-top">
          <DataTable
            rows={pg.slice}
            rowKey={(r) => r.maBaoCao}
            checkedKeys={checkedIds}
            onToggleCheck={(id) => setCheckedIds((p) => toggleInList(p, id))}
            selectedKey={selectedId}
            onSelectRow={(r) => setSelectedId(r.maBaoCao)}
            columns={[
              { label: "Mã BC", align: "center", className: "td-bold", render: (r) => `BCTT-${r.maBaoCao}` },
              {
                label: "Công việc",
                render: (r) => {
                  const cv = findCongViec(state, r.maCongViec);
                  return cv ? `${cv.soCongViec} - ${cv.tenCongViec}` : "";
                },
              },
              { label: "Đơn vị báo cáo", render: (r) => tenDonViDayDu(state, r.maDonVi) },
              { label: "Lần BC", align: "center", key: "lanBaoCao" },
              { label: "Chế độ", align: "center", render: (r) => formatCheDoDanhGia(findCongViec(state, r.maCongViec)?.cheDoDanhGia) },
              { label: "Kết quả báo cáo", align: "center", render: (r) => formatKetQuaBaoCao(r.ketQua) },
              {
                label: "Đánh giá mới nhất",
                align: "center",
                className: (r) => {
                  const dg = danhGiaTapTheMoiNhat(state, r.maBaoCao);
                  return !dg ? "text-muted" : dg.hoanThanh ? "text-green" : "text-red";
                },
                render: (r) => {
                  const dg = danhGiaTapTheMoiNhat(state, r.maBaoCao);
                  return dg ? (dg.hoanThanh ? "Hoàn thành" : "Không hoàn thành") : "Chưa đánh giá";
                },
              },
              {
                label: "Mức chất lượng",
                align: "center",
                render: (r) => {
                  const dg = danhGiaTapTheMoiNhat(state, r.maBaoCao);
                  return dg?.maMuc ? findMucDanhGia(state, dg.maMuc)?.tenMuc || "" : "";
                },
              },
            ]}
          />
          <PaginationBar totalRecords={pg.total} currentPage={pg.page} pageSize={pg.pageSize} onPageChange={pg.setPage} onPageSizeChange={pg.setPageSize} />
        </div>
        <div className="split-handle" />
        <div className="split-bottom">
          <div className="tabs-header">
            <button type="button" className="tab-btn active">Lịch sử các lần đánh giá tập thể ({historyRows.length})</button>
          </div>
          <div className="tab-body">
            <DataTable
              hasCheckbox={false}
              rows={historyRows}
              rowKey={(r) => r.maDanhGia}
              columns={[
                { label: "Lần ĐG", align: "center", key: "lanDanhGia" },
                { label: "Đơn vị đánh giá", render: (r) => tenDonViDayDu(state, r.maDonViDanhGia) },
                {
                  label: "Kết quả",
                  align: "center",
                  className: (r) => (r.hoanThanh ? "text-green" : "text-red"),
                  render: (r) => (r.hoanThanh ? "Hoàn thành" : "Không hoàn thành"),
                },
                { label: "Mức đánh giá", align: "center", render: (r) => (r.maMuc ? findMucDanhGia(state, r.maMuc)?.tenMuc || "" : "") },
                { label: "Lý do (nếu KHT)", key: "lyDo" },
                { label: "Nhận xét", key: "nhanXet" },
                { label: "Người đánh giá", render: (r) => tenNguoiDungTaiKhoan(state, r.maNguoiDanhGia) },
                { label: "Thời điểm", align: "center", render: (r) => fmtDateTime(r.danhGiaLuc) },
              ]}
            />
          </div>
        </div>
      </div>

      {modal && (
        <DanhGiaModal
          state={state}
          isCollective
          maBaoCaoId={modal}
          onClose={() => setModal(null)}
          onSubmit={async (bcId, dvDG, ht, muc, lyDo, nx) => {
            const res = await runAction("danhGiaTapThe", bcId, dvDG, ht, muc, lyDo, nx);
            if (res.ok) setModal(null);
            return res;
          }}
        />
      )}
    </section>
  );
}

// ============================================================================
// 5.2. DanhGiaCaNhanPage
// ============================================================================
export function DanhGiaCaNhanPage({ state, runAction }) {
  const [cheDoFilter, setCheDoFilter] = useState("");
  const [checkedIds, setCheckedIds] = useState([]);
  const [selectedId, setSelectedId] = useState(state.baoCaoCaNhans[0]?.maBaoCaoCaNhan || null);
  const [modal, setModal] = useState(null);

  const filtered = useMemo(() => {
    return state.baoCaoCaNhans.filter((bc) => {
      const vn = findViecNho(state, bc.maViecNho);
      if (!(vn && isDonViVisible(state, vn.maDonVi)) && !isQuanNhanVisible(state, bc.maQuanNhan)) return false;
      const cv = vn ? findCongViec(state, vn.maCongViec) : null;
      if (cheDoFilter && cv?.cheDoDanhGia !== cheDoFilter) return false;
      return true;
    });
  }, [state, cheDoFilter]);

  const pg = usePagination(filtered);
  const activeId = checkedIds[0] || selectedId;
  const historyRows = activeId
    ? state.danhGiaCaNhans.filter((d) => d.maBaoCaoCaNhan === activeId).sort((a, b) => b.lanDanhGia - a.lanDanhGia)
    : [];

  return (
    <section className="page-container">
      <div className="page-header-bar">
        <h1 className="page-title">ĐÁNH GIÁ CÁ NHÂN</h1>
        <div className="action-btn-group">
          <ActionButton icon="/icons/star_eval.png" disabled={!activeId} onClick={() => activeId && setModal(activeId)}>
            Đánh giá cá nhân (lần mới)
          </ActionButton>
        </div>
      </div>

      <div className="filter-bar">
        <div className="filter-controls">
          <div className="filter-field">
            <label>Chế độ đánh giá:</label>
            <select className="qt-select" value={cheDoFilter} onChange={(e) => { setCheDoFilter(e.target.value); pg.resetPage(); }}>
              <option value="">-- Tất cả --</option>
              <option value="XACNHAN">Xác nhận</option>
              <option value="CHATLUONG">Chất lượng</option>
            </select>
          </div>
        </div>
        <ActionButton icon="/icons/search.png" variant="search" onClick={pg.resetPage}>Tìm kiếm</ActionButton>
      </div>

      <div className="page-body">
        <div className="split-top">
          <DataTable
            rows={pg.slice}
            rowKey={(r) => r.maBaoCaoCaNhan}
            checkedKeys={checkedIds}
            onToggleCheck={(id) => setCheckedIds((p) => toggleInList(p, id))}
            selectedKey={selectedId}
            onSelectRow={(r) => setSelectedId(r.maBaoCaoCaNhan)}
            columns={[
              { label: "Mã BC", align: "center", className: "td-bold", render: (r) => `BCCN-${r.maBaoCaoCaNhan}` },
              { label: "Việc nhỏ", render: (r) => findViecNho(state, r.maViecNho)?.tenViecNho || "" },
              { label: "Quân nhân", render: (r) => findQuanNhan(state, r.maQuanNhan)?.hoTen || "" },
              { label: "Lần BC", align: "center", key: "lanBaoCao" },
              {
                label: "Chế độ",
                align: "center",
                render: (r) => {
                  const vn = findViecNho(state, r.maViecNho);
                  const cv = vn ? findCongViec(state, vn.maCongViec) : null;
                  return formatCheDoDanhGia(cv?.cheDoDanhGia);
                },
              },
              { label: "Kết quả báo cáo", align: "center", render: (r) => formatKetQuaBaoCao(r.ketQua) },
              {
                label: "Đánh giá mới nhất",
                align: "center",
                className: (r) => {
                  const dg = danhGiaCaNhanMoiNhat(state, r.maBaoCaoCaNhan);
                  return !dg ? "text-muted" : dg.hoanThanh ? "text-green" : "text-red";
                },
                render: (r) => {
                  const dg = danhGiaCaNhanMoiNhat(state, r.maBaoCaoCaNhan);
                  return dg ? (dg.hoanThanh ? "Hoàn thành" : "Không hoàn thành") : "Chưa đánh giá";
                },
              },
              {
                label: "Mức chất lượng",
                align: "center",
                render: (r) => {
                  const dg = danhGiaCaNhanMoiNhat(state, r.maBaoCaoCaNhan);
                  return dg?.maMuc ? findMucDanhGia(state, dg.maMuc)?.tenMuc || "" : "";
                },
              },
            ]}
          />
          <PaginationBar totalRecords={pg.total} currentPage={pg.page} pageSize={pg.pageSize} onPageChange={pg.setPage} onPageSizeChange={pg.setPageSize} />
        </div>
        <div className="split-handle" />
        <div className="split-bottom">
          <div className="tabs-header">
            <button type="button" className="tab-btn active">Lịch sử các lần đánh giá cá nhân ({historyRows.length})</button>
          </div>
          <div className="tab-body">
            <DataTable
              hasCheckbox={false}
              rows={historyRows}
              rowKey={(r) => r.maDanhGiaCaNhan}
              columns={[
                { label: "Lần ĐG", align: "center", key: "lanDanhGia" },
                { label: "Đơn vị đánh giá", render: (r) => tenDonViDayDu(state, r.maDonViDanhGia) },
                {
                  label: "Kết quả",
                  align: "center",
                  className: (r) => (r.hoanThanh ? "text-green" : "text-red"),
                  render: (r) => (r.hoanThanh ? "Hoàn thành" : "Không hoàn thành"),
                },
                { label: "Mức đánh giá", align: "center", render: (r) => (r.maMuc ? findMucDanhGia(state, r.maMuc)?.tenMuc || "" : "") },
                { label: "Lý do (nếu KHT)", key: "lyDo" },
                { label: "Nhận xét", key: "nhanXet" },
                { label: "Người đánh giá", render: (r) => tenNguoiDungTaiKhoan(state, r.maNguoiDanhGia) },
                { label: "Thời điểm", align: "center", render: (r) => fmtDateTime(r.danhGiaLuc) },
              ]}
            />
          </div>
        </div>
      </div>

      {modal && (
        <DanhGiaModal
          state={state}
          isCollective={false}
          maBaoCaoId={modal}
          onClose={() => setModal(null)}
          onSubmit={async (bcId, dvDG, ht, muc, lyDo, nx) => {
            const res = await runAction("danhGiaCaNhan", bcId, dvDG, ht, muc, lyDo, nx);
            if (res.ok) setModal(null);
            return res;
          }}
        />
      )}
    </section>
  );
}
