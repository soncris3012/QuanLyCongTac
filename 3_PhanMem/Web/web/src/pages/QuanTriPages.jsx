import React, { useMemo, useState } from "react";
import ActionButton from "../components/ActionButton.jsx";
import DataTable from "../components/DataTable.jsx";
import { ModalDialog } from "../components/ModalDialog.jsx";
import PaginationBar from "../components/PaginationBar.jsx";
import { usePagination } from "../components/usePagination.js";
import {
  coQuyen,
  currentDonViId,
  donViHienTaiCuaQuanNhan,
  exportRowsToCsv,
  findQuanNhan,
  findTaiKhoan,
  fmtDateTime,
  isTaiKhoanVisible,
  tenDonViDayDu,
  tenNguoiDungTaiKhoan,
} from "../data/mockRepository.js";
import { CapQuyenModal, SaoLuuModal, TaiKhoanModal } from "../dialogs/HeThongDialogs.jsx";

function toggleInList(arr, key) {
  return arr.includes(key) ? arr.filter((x) => x !== key) : [...arr, key];
}

// ============================================================================
// 7.1. TaiKhoanPage
// ============================================================================
export function TaiKhoanPage({ state, runAction, showAlert }) {
  const [keyText, setKeyText] = useState("");
  const [checkedIds, setCheckedIds] = useState([]);
  const [selectedId, setSelectedId] = useState(state.taiKhoans[0]?.maTaiKhoan || null);
  const [checkedPerms, setCheckedPerms] = useState([]);
  const [selectedPermKey, setSelectedPermKey] = useState(null);
  const [modal, setModal] = useState(null);

  const filtered = useMemo(() => {
    const k = keyText.trim().toLowerCase();
    return state.taiKhoans.filter((tk) => {
      if (!isTaiKhoanVisible(state, tk)) return false;
      const qn = findQuanNhan(state, tk.maQuanNhan);
      if (!k) return true;
      return tk.tenDangNhap.toLowerCase().includes(k) || qn?.hoTen.toLowerCase().includes(k) || qn?.soHieu.toLowerCase().includes(k);
    });
  }, [state, keyText]);

  const pg = usePagination(filtered);
  const activeId = checkedIds[0] || selectedId;
  const activeTK = activeId ? findTaiKhoan(state, activeId) : null;
  const perms = activeTK ? state.capQuyens.filter((cq) => cq.maTaiKhoan === activeTK.maTaiKhoan) : [];
  const activePermKey = checkedPerms[0] || selectedPermKey;
  const myDvId = currentDonViId(state);
  const canManageAccounts = coQuyen(state, state.currentTaiKhoanId, "QUAN_TRI_TAI_KHOAN", myDvId);
  const canManagePerms = coQuyen(state, state.currentTaiKhoanId, "QUAN_TRI_PHAN_QUYEN", myDvId);
  const [resetPass, setResetPass] = useState("");
  const [resetErr, setResetErr] = useState("");

  return (
    <section className="page-container">
      <div className="page-header-bar">
        <h1 className="page-title">TÀI KHOẢN &amp; PHÂN QUYỀN</h1>
        <div className="action-btn-group">
          <ActionButton icon="/icons/add.png" disabled={!canManageAccounts} onClick={() => setModal({ type: "add" })}>Tạo tài khoản</ActionButton>
          <ActionButton
            icon="/icons/delete.png"
            disabled={!activeTK || !canManageAccounts}
            onClick={async () => {
              if (!activeTK) return;
              const res = await runAction("daoKhoaTaiKhoan", activeTK.maTaiKhoan);
              if (!res.ok) showAlert("warning", "Thao tác không hợp lệ", res.message);
            }}
          >
            Khóa/Mở khóa
          </ActionButton>
          <ActionButton
            icon="/icons/edit.png"
            disabled={!activeTK || !canManageAccounts}
            onClick={() => {
              if (!activeTK) return;
              setResetPass("");
              setResetErr("");
              setModal({ type: "reset", tk: activeTK });
            }}
          >
            Đặt lại mật khẩu
          </ActionButton>
          <ActionButton icon="/icons/shield_key.png" disabled={!activeTK || !canManagePerms} onClick={() => activeTK && setModal({ type: "cap", tk: activeTK })}>
            Cấp quyền
          </ActionButton>
          <ActionButton
            icon="/icons/delete.png"
            disabled={!activeTK || !activePermKey || !canManagePerms}
            onClick={async () => {
              if (!activeTK || !activePermKey) return;
              const [, maCN, dvStr] = activePermKey.split(":");
              const res = await runAction("thuHoiQuyen", activeTK.maTaiKhoan, maCN, Number(dvStr));
              if (!res.ok) showAlert("warning", "Không thể thu hồi quyền", res.message);
            }}
          >
            Thu hồi quyền
          </ActionButton>
        </div>
      </div>

      <div className="filter-bar">
        <div className="filter-controls">
          <div className="filter-field">
            <label>Tìm tài khoản:</label>
            <input className="qt-input" style={{ width: 250 }} placeholder="Tìm tên đăng nhập hoặc họ tên quân nhân..." value={keyText} onChange={(e) => { setKeyText(e.target.value); pg.resetPage(); }} />
          </div>
        </div>
        <ActionButton icon="/icons/search.png" variant="search" onClick={pg.resetPage}>Tìm kiếm</ActionButton>
      </div>

      <div className="page-body">
        <div className="split-top">
          <DataTable
            rows={pg.slice}
            rowKey={(r) => r.maTaiKhoan}
            checkedKeys={checkedIds}
            onToggleCheck={(id) => setCheckedIds((p) => toggleInList(p, id))}
            selectedKey={selectedId}
            onSelectRow={(r) => { setSelectedId(r.maTaiKhoan); setCheckedPerms([]); setSelectedPermKey(null); }}
            columns={[
              { label: "Mã TK", align: "center", className: "td-bold", render: (r) => `TK-${r.maTaiKhoan}` },
              { label: "Tên đăng nhập", className: "td-bold", key: "tenDangNhap" },
              { label: "Số hiệu", align: "center", render: (r) => findQuanNhan(state, r.maQuanNhan)?.soHieu || "" },
              { label: "Họ và tên", render: (r) => findQuanNhan(state, r.maQuanNhan)?.hoTen || "" },
              { label: "Đơn vị", render: (r) => tenDonViDayDu(state, donViHienTaiCuaQuanNhan(state, r.maQuanNhan)) },
              { label: "Số quyền", align: "center", render: (r) => state.capQuyens.filter((cq) => cq.maTaiKhoan === r.maTaiKhoan).length },
              {
                label: "Trạng thái",
                align: "center",
                className: (r) => (r.khoa ? "text-red" : "text-green"),
                render: (r) => (r.khoa ? "Đã khóa" : "Đang mở"),
              },
            ]}
          />
          <PaginationBar totalRecords={pg.total} currentPage={pg.page} pageSize={pg.pageSize} onPageChange={pg.setPage} onPageSizeChange={pg.setPageSize} />
        </div>
        <div className="split-handle" />
        <div className="split-bottom">
          <div className="tabs-header">
            <button type="button" className="tab-btn active">Danh sách quyền theo phạm vi đơn vị ({perms.length})</button>
          </div>
          <div className="tab-body">
            <DataTable
              rows={perms}
              rowKey={(r) => `${r.maTaiKhoan}:${r.maChucNang}:${r.maDonViPhamVi}`}
              checkedKeys={checkedPerms}
              onToggleCheck={(k) => setCheckedPerms((p) => toggleInList(p, k))}
              selectedKey={selectedPermKey}
              onSelectRow={(_, k) => setSelectedPermKey(k)}
              columns={[
                { label: "Tên chức năng", className: "td-bold", render: (r) => state.chucNangs.find((c) => c.maChucNang === r.maChucNang)?.tenChucNang || r.maChucNang },
                { label: "Đơn vị phạm vi", render: (r) => tenDonViDayDu(state, r.maDonViPhamVi) },
                { label: "Bao gồm cấp dưới", align: "center", render: (r) => (r.baoGomCapDuoi ? "Có" : "Không") },
              ]}
            />
          </div>
        </div>
      </div>

      {modal?.type === "add" && (
        <TaiKhoanModal
          state={state}
          onClose={() => setModal(null)}
          onSubmit={async (qnId, user, pass) => {
            const res = await runAction("themTaiKhoan", qnId, user, pass);
            if (res.ok) setModal(null);
            return res;
          }}
        />
      )}
      {modal?.type === "cap" && (
        <CapQuyenModal
          state={state}
          tk={modal.tk}
          onClose={() => setModal(null)}
          onSubmit={async (cq) => {
            const res = await runAction("capQuyen", cq);
            if (res.ok) setModal(null);
            return res;
          }}
        />
      )}
      {modal?.type === "reset" && (
        <ModalDialog
          title={`Đặt lại mật khẩu — ${modal.tk.tenDangNhap}`}
          onClose={() => setModal(null)}
          footer={
            <>
              <ActionButton
                icon="/icons/check_green.png"
                variant="primary"
                onClick={async () => {
                  const res = await runAction("datLaiMatKhau", modal.tk.maTaiKhoan, resetPass);
                  if (res.ok) {
                    setModal(null);
                    showAlert("info", "Đặt lại mật khẩu", res.message);
                  } else {
                    setResetErr(res.message || "Không thể đặt lại mật khẩu.");
                  }
                }}
              >
                Xác nhận
              </ActionButton>
              <ActionButton onClick={() => setModal(null)}>Hủy bỏ</ActionButton>
            </>
          }
        >
          {resetErr && <div className="warn-banner">{resetErr}</div>}
          <div className="form-grid">
            <label className="form-label">Tài khoản:</label>
            <strong>{modal.tk.tenDangNhap} — {tenNguoiDungTaiKhoan(state, modal.tk.maTaiKhoan)}</strong>
            <label className="form-label">Mật khẩu mới (*):</label>
            <input
              type="password"
              className="qt-input"
              placeholder="Nhập mật khẩu mới (tối thiểu 4 ký tự)..."
              value={resetPass}
              onChange={(e) => setResetPass(e.target.value)}
            />
          </div>
        </ModalDialog>
      )}
    </section>
  );
}

// ============================================================================
// 7.2. NhatKyPage
// ============================================================================
export function NhatKyPage({ state, showAlert }) {
  const [keyText, setKeyText] = useState("");
  const [loaiFilter, setLoaiFilter] = useState("");
  const [checkedIds, setCheckedIds] = useState([]);
  const [selectedId, setSelectedId] = useState(null);

  const filtered = useMemo(() => {
    const k = keyText.trim().toLowerCase();
    return [...state.nhatKys]
      .sort((a, b) => b.maNhatKy - a.maNhatKy)
      .filter((nk) => {
        if (nk.maTaiKhoan) {
          const tk = findTaiKhoan(state, nk.maTaiKhoan);
          if (tk && !isTaiKhoanVisible(state, tk)) return false;
        }
        if (loaiFilter && !nk.doiTuong.includes(loaiFilter) && !nk.loaiThaoTac.includes(loaiFilter)) return false;
        if (k) {
          const user = tenNguoiDungTaiKhoan(state, nk.maTaiKhoan).toLowerCase();
          if (!nk.chiTiet.toLowerCase().includes(k) && !nk.loaiThaoTac.toLowerCase().includes(k) && !user.includes(k)) return false;
        }
        return true;
      });
  }, [state, keyText, loaiFilter]);

  const pg = usePagination(filtered);

  const handleCsv = () => {
    exportRowsToCsv(
      ["Mã NK", "Thời điểm", "Tài khoản", "Loại thao tác", "Đối tượng", "Mã đối tượng", "Chi tiết"],
      filtered.map((n) => [`NK-${n.maNhatKy}`, fmtDateTime(n.thoiDiem), tenNguoiDungTaiKhoan(state, n.maTaiKhoan), n.loaiThaoTac, n.doiTuong, n.maDoiTuong, n.chiTiet]),
      "NhatKyThaoTac.csv"
    );
    showAlert("info", "Xuất CSV thành công", `Đã xuất ${filtered.length} dòng nhật ký.`);
  };

  return (
    <section className="page-container">
      <div className="page-header-bar">
        <h1 className="page-title">NHẬT KÝ THAO TÁC (CHỈ ĐỌC)</h1>
        <div className="action-btn-group">
          <ActionButton icon="/icons/csv.png" onClick={handleCsv}>Xuất CSV</ActionButton>
        </div>
      </div>

      <div className="filter-bar">
        <div className="filter-controls">
          <div className="filter-field">
            <label>Từ khóa:</label>
            <input className="qt-input" style={{ width: 220 }} placeholder="Tìm đối tượng, chi tiết hoặc tài khoản..." value={keyText} onChange={(e) => { setKeyText(e.target.value); pg.resetPage(); }} />
          </div>
          <div className="filter-field">
            <label>Nhóm thao tác:</label>
            <select className="qt-select" value={loaiFilter} onChange={(e) => { setLoaiFilter(e.target.value); pg.resetPage(); }}>
              <option value="">-- Tất cả --</option>
              <option value="KE_HOACH">Kế hoạch / Công việc</option>
              <option value="HO_SO">Hồ sơ duyệt</option>
              <option value="PHAN_CONG">Phân công</option>
              <option value="BAO_CAO">Báo cáo / Đánh giá</option>
            </select>
          </div>
        </div>
        <ActionButton icon="/icons/search.png" variant="search" onClick={pg.resetPage}>Tìm kiếm</ActionButton>
      </div>

      <div className="page-body">
        <DataTable
          rows={pg.slice}
          rowKey={(r) => r.maNhatKy}
          checkedKeys={checkedIds}
          onToggleCheck={(id) => setCheckedIds((p) => toggleInList(p, id))}
          selectedKey={selectedId}
          onSelectRow={(r) => setSelectedId(r.maNhatKy)}
          columns={[
            { label: "Mã NK", align: "center", className: "td-bold", render: (r) => `NK-${r.maNhatKy}` },
            { label: "Thời điểm", align: "center", render: (r) => fmtDateTime(r.thoiDiem) },
            { label: "Tài khoản", render: (r) => tenNguoiDungTaiKhoan(state, r.maTaiKhoan) },
            { label: "Loại thao tác", align: "center", className: "td-bold", key: "loaiThaoTac" },
            { label: "Đối tượng", align: "center", key: "doiTuong" },
            { label: "Mã đối tượng", align: "center", key: "maDoiTuong" },
            { label: "Chi tiết", key: "chiTiet" },
          ]}
        />
        <PaginationBar totalRecords={pg.total} currentPage={pg.page} pageSize={pg.pageSize} onPageChange={pg.setPage} onPageSizeChange={pg.setPageSize} />
      </div>
    </section>
  );
}

// ============================================================================
// 7.3. SaoLuuPage
// ============================================================================
export function SaoLuuPage({ state, runAction }) {
  const [loaiFilter, setLoaiFilter] = useState("");
  const [checkedIds, setCheckedIds] = useState([]);
  const [selectedId, setSelectedId] = useState(null);
  const [modal, setModal] = useState(false);

  const canBackup = coQuyen(state, state.currentTaiKhoanId, "QUAN_TRI_SAO_LUU", currentDonViId(state));

  const filtered = useMemo(() => {
    if (!canBackup) return [];
    return [...state.lichSuSaoLuus]
      .sort((a, b) => b.maLan - a.maLan)
      .filter((s) => !loaiFilter || s.loai === loaiFilter);
  }, [state.lichSuSaoLuus, loaiFilter, canBackup]);

  const pg = usePagination(filtered);

  return (
    <section className="page-container">
      <div className="page-header-bar">
        <h1 className="page-title">LỊCH SỬ SAO LƯU &amp; PHỤC HỒI</h1>
        <div className="action-btn-group">
          <ActionButton icon="/icons/backup.png" disabled={!canBackup} onClick={() => setModal(true)}>Ghi nhận sao lưu / phục hồi</ActionButton>
        </div>
      </div>

      <div className="filter-bar">
        <div className="filter-controls">
          <div className="filter-field">
            <label>Loại tác vụ:</label>
            <select className="qt-select" value={loaiFilter} onChange={(e) => { setLoaiFilter(e.target.value); pg.resetPage(); }}>
              <option value="">-- Tất cả --</option>
              <option value="FULL">FULL</option>
              <option value="DIFF">DIFF</option>
              <option value="LOG">LOG</option>
              <option value="RESTORE">RESTORE</option>
            </select>
          </div>
        </div>
        <ActionButton icon="/icons/search.png" variant="search" onClick={pg.resetPage}>Tìm kiếm</ActionButton>
      </div>

      <div className="page-body">
        <DataTable
          rows={pg.slice}
          rowKey={(r) => r.maLan}
          checkedKeys={checkedIds}
          onToggleCheck={(id) => setCheckedIds((p) => toggleInList(p, id))}
          selectedKey={selectedId}
          onSelectRow={(r) => setSelectedId(r.maLan)}
          columns={[
            { label: "Mã lần", align: "center", className: "td-bold", render: (r) => `SL-${r.maLan}` },
            { label: "Loại", align: "center", className: "td-bold", key: "loai" },
            { label: "Người thực hiện", render: (r) => tenNguoiDungTaiKhoan(state, r.maTaiKhoan) },
            { label: "Bắt đầu", align: "center", render: (r) => fmtDateTime(r.batDau) },
            { label: "Kết thúc", align: "center", render: (r) => fmtDateTime(r.ketThuc) },
            {
              label: "Kết quả",
              align: "center",
              className: (r) => (r.thanhCong ? "text-green" : "text-red"),
              render: (r) => (r.thanhCong ? "Thành công" : "Thất bại"),
            },
            { label: "Vị trí tệp", key: "viTriTep" },
            { label: "Mã kiểm tra", align: "center", key: "maKiemTra" },
          ]}
        />
        <PaginationBar totalRecords={pg.total} currentPage={pg.page} pageSize={pg.pageSize} onPageChange={pg.setPage} onPageSizeChange={pg.setPageSize} />
      </div>

      {modal && (
        <SaoLuuModal
          state={state}
          onClose={() => setModal(false)}
          onSubmit={async (loai, bd, kt, tc, tep, check) => {
            const res = await runAction("ghiNhanSaoLuu", loai, bd, kt, tc, tep, check);
            if (res.ok) setModal(false);
            return res;
          }}
        />
      )}
    </section>
  );
}
