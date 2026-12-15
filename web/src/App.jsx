import React, { useEffect, useState } from "react";
import BannerHeader from "./components/BannerHeader.jsx";
import TopMenuBar from "./components/TopMenuBar.jsx";
import SidebarTree from "./components/SidebarTree.jsx";
import StatusFooterBar from "./components/StatusFooterBar.jsx";
import { MessageDialog } from "./components/ModalDialog.jsx";
import LoginModal from "./dialogs/LoginModal.jsx";
import { DoiMatKhauModal, GioiThieuModal, HuongDanModal, SqlConfigModal } from "./dialogs/HeThongDialogs.jsx";
import {
  CongViecPage,
  KeHoachPage,
  LichDinhKyPage,
  MauCongViecPage,
} from "./pages/KeHoachPages.jsx";
import { LichBanPage, PhanCongDonViPage, ViecNhoCaNhanPage } from "./pages/PhanCongPages.jsx";
import HoSoDuyetPage from "./pages/HoSoDuyetPage.jsx";
import { BaoCaoCaNhanPage, BaoCaoTapThePage } from "./pages/BaoCaoPages.jsx";
import { DanhGiaCaNhanPage, DanhGiaTapThePage } from "./pages/DanhGiaPages.jsx";
import { DonViPage, QuanNhanPage } from "./pages/ToChucPages.jsx";
import { NhatKyPage, SaoLuuPage, TaiKhoanPage } from "./pages/QuanTriPages.jsx";
import {
  RepoActions,
  createInitialStore,
  currentDisplayName,
  currentQuanNhan,
  currentTaiKhoan,
} from "./data/mockRepository.js";
import {
  fetchSqlStatus,
  fetchSqlStore,
  resetSqlDatabase,
  runSqlAction,
} from "./api/sqlClient.js";

const STORAGE_KEY = "qlycongtac_mta_store_v1";
const SESSION_TK_KEY = "qlycongtac_mta_tk_id";

function loadStore() {
  try {
    const raw = localStorage.getItem(STORAGE_KEY);
    if (raw) {
      const parsed = JSON.parse(raw);
      if (parsed && Array.isArray(parsed.keHoachs) && Array.isArray(parsed.quanNhans)) {
        return parsed;
      }
    }
  } catch {
    // Ignore corrupt localStorage and recreate clean seed store
  }
  return createInitialStore();
}

function getSavedTkId() {
  const v = Number(localStorage.getItem(SESSION_TK_KEY));
  return Number.isFinite(v) && v > 0 ? v : 1;
}

export default function App() {
  const [state, setState] = useState(loadStore);
  const [activePage, setActivePage] = useState("kehoach");
  const [sysModal, setSysModal] = useState(null);
  const [returnToLoginAfterSql, setReturnToLoginAfterSql] = useState(false);
  const [alertState, setAlertState] = useState(null);
  const [sqlStatus, setSqlStatus] = useState({
    connected: false,
    apiAvailable: false,
    message: "Đang sử dụng dữ liệu cục bộ trên trình duyệt.",
    config: null,
  });

  useEffect(() => {
    let cancelled = false;
    async function initSql() {
      const status = await fetchSqlStatus();
      if (cancelled || !status?.apiAvailable) return;
      const storeRes = await fetchSqlStore(getSavedTkId());
      if (cancelled) return;
      setSqlStatus({
        connected: Boolean(storeRes.connected),
        apiAvailable: Boolean(storeRes.apiAvailable ?? status.apiAvailable),
        apiBase: storeRes.apiBase ?? status.apiBase ?? "",
        message: storeRes.message || status.message,
        config: storeRes.config || status.config || null,
      });
      if (storeRes.connected && storeRes.state) {
        setState(storeRes.state);
      }
    }
    initSql();
    return () => { cancelled = true; };
  }, []);

  useEffect(() => {
    try {
      localStorage.setItem(SESSION_TK_KEY, String(state.currentTaiKhoanId || 1));
      if (!sqlStatus.connected) {
        localStorage.setItem(STORAGE_KEY, JSON.stringify(state));
      }
    } catch {
      // Ignore quota exceeded
    }
  }, [state, sqlStatus.connected]);

  const showAlert = (kind, title, message, onConfirm = null) => {
    setAlertState({ kind, title, message, onConfirm });
  };

  const applySqlConnected = (nextState, statusPayload) => {
    if (nextState) setState(nextState);
    setSqlStatus({
      connected: true,
      apiAvailable: true,
      apiBase: statusPayload?.apiBase ?? sqlStatus.apiBase ?? "",
      message: statusPayload?.message || "Đã kết nối SQL Server.",
      config: statusPayload?.config || sqlStatus.config,
    });
  };

  const runAction = async (actionName, ...args) => {
    if (sqlStatus.connected) {
      const res = await runSqlAction(actionName, args, state.currentTaiKhoanId, state.systemDate);
      if (!res.apiAvailable) {
        setSqlStatus((prev) => ({ ...prev, connected: false, apiAvailable: false, message: res.message }));
        return { ok: false, requiresSoftConflictConfirm: false, message: res.message, createdId: 0 };
      }
      if (res.ok && res.state) {
        setState(res.state);
      }
      return res;
    }

    const fn = RepoActions[actionName];
    if (!fn) return { ok: false, message: "Thao tác không hợp lệ." };
    const { nextState, res } = fn(state, ...args);
    if (res.ok && nextState !== state) {
      setState(nextState);
    }
    return res;
  };

  const handleSyncSql = async () => {
    if (!sqlStatus.connected) {
      setSysModal("sql");
      return;
    }
    const res = await fetchSqlStore(state.currentTaiKhoanId);
    if (res.connected && res.state) {
      setState(res.state);
      showAlert("info", "Đồng bộ SQL Server", "Đã tải dữ liệu mới nhất từ SQL Server.");
    } else {
      showAlert("warning", "Đồng bộ thất bại", res.message || "Không thể đồng bộ từ SQL Server.");
    }
  };

  const tk = currentTaiKhoan(state);
  const qn = currentQuanNhan(state);
  const unitName = currentDisplayName(state);

  const renderPage = () => {
    const common = { state, runAction, showAlert };
    const pageKey = `${activePage}-${state.currentTaiKhoanId}`;
    switch (activePage) {
      case "kehoach": return <KeHoachPage key={pageKey} {...common} />;
      case "congviec": return <CongViecPage key={pageKey} {...common} />;
      case "maucongviec": return <MauCongViecPage key={pageKey} {...common} />;
      case "lichdinhky": return <LichDinhKyPage key={pageKey} {...common} />;
      case "phancongdonvi": return <PhanCongDonViPage key={pageKey} {...common} />;
      case "viecnho": return <ViecNhoCaNhanPage key={pageKey} {...common} />;
      case "lichban": return <LichBanPage key={pageKey} {...common} />;
      case "hosoduyet": return <HoSoDuyetPage key={pageKey} {...common} />;
      case "baocaotapthe": return <BaoCaoTapThePage key={pageKey} {...common} />;
      case "baocaocanhan": return <BaoCaoCaNhanPage key={pageKey} {...common} />;
      case "danhgiatapthe": return <DanhGiaTapThePage key={pageKey} {...common} />;
      case "danhgiacanhan": return <DanhGiaCaNhanPage key={pageKey} {...common} />;
      case "donvi": return <DonViPage key={pageKey} {...common} />;
      case "quannhan": return <QuanNhanPage key={pageKey} {...common} />;
      case "taikhoan": return <TaiKhoanPage key={pageKey} {...common} />;
      case "nhatky": return <NhatKyPage key={pageKey} {...common} />;
      case "saoluu": return <SaoLuuPage key={pageKey} {...common} />;
      default: return <KeHoachPage key={pageKey} {...common} />;
    }
  };

  return (
    <div className="app-shell">
      <BannerHeader unitName={unitName} systemDate={state.systemDate} />
      <TopMenuBar
        onSwitchAccount={() => setSysModal("login")}
        onChangePass={() => setSysModal("password")}
        onSqlConfig={() => {
          setReturnToLoginAfterSql(false);
          setSysModal("sql");
        }}
        onSyncSql={handleSyncSql}
        sqlConnected={sqlStatus.connected}
        onLogout={() => setSysModal("login")}
        onOpenGuide={() => setSysModal("guide")}
        onOpenAbout={() => setSysModal("about")}
        onSelectPage={setActivePage}
        onResetData={() => {
          const msg = sqlStatus.connected
            ? "Khôi phục toàn bộ CSDL SQL Server về dữ liệu mẫu ban đầu của Tiểu đoàn 1?"
            : "Đặt lại toàn bộ dữ liệu về trạng thái ban đầu của Tiểu đoàn 1?";
          showAlert("confirm", "Khôi phục dữ liệu mẫu", msg, async () => {
            if (sqlStatus.connected) {
              const res = await resetSqlDatabase();
              if (!res.ok) {
                showAlert("warning", "Khôi phục thất bại", res.message || "Không thể khôi phục CSDL SQL Server.");
                return;
              }
              if (res.state) setState(res.state);
              setActivePage("kehoach");
              showAlert("info", "Khôi phục thành công", res.message || "Đã khôi phục dữ liệu SQL Server.");
            } else {
              localStorage.removeItem(STORAGE_KEY);
              setState(createInitialStore());
              setActivePage("kehoach");
            }
          });
        }}
      />

      <div className="body-wrapper">
        <SidebarTree activePage={activePage} onSelectPage={setActivePage} />
        {renderPage()}
      </div>

      <StatusFooterBar
        accountName={tk?.tenDangNhap}
        personName={qn?.hoTen}
        sqlStatus={sqlStatus}
        onOpenSqlConfig={() => {
          setReturnToLoginAfterSql(false);
          setSysModal("sql");
        }}
      />

      {sysModal === "login" && (
        <LoginModal
          state={state}
          sqlStatus={sqlStatus}
          onClose={() => setSysModal(null)}
          onOpenSqlConfig={() => {
            setReturnToLoginAfterSql(true);
            setSysModal("sql");
          }}
          onLogin={async (user, pass) => {
            const res = await runAction("dangNhap", user, pass);
            if (res.ok) setSysModal(null);
            return res;
          }}
        />
      )}
      {sysModal === "password" && (
        <DoiMatKhauModal
          onClose={() => setSysModal(null)}
          onSubmit={async (oldP, newP) => {
            const res = await runAction("doiMatKhau", oldP, newP);
            if (res.ok) {
              setSysModal(null);
              showAlert("info", "Thành công", res.message);
            }
            return res;
          }}
        />
      )}
      {sysModal === "sql" && (
        <SqlConfigModal
          sqlStatus={sqlStatus}
          currentTaiKhoanId={state.currentTaiKhoanId}
          onConnectedState={(nextState, statusPayload) => {
            applySqlConnected(nextState, statusPayload);
            if (returnToLoginAfterSql) {
              setReturnToLoginAfterSql(false);
              setSysModal("login");
            } else {
              setSysModal(null);
            }
          }}
          onUseLocal={(res) => {
            setSqlStatus({
              connected: false,
              apiAvailable: Boolean(res?.apiAvailable),
              message: res?.message || "Chế độ cục bộ.",
              config: res?.config || sqlStatus.config,
            });
            setState(loadStore());
            if (returnToLoginAfterSql) {
              setReturnToLoginAfterSql(false);
              setSysModal("login");
            } else {
              setSysModal(null);
            }
          }}
          onClose={() => {
            if (returnToLoginAfterSql) {
              setReturnToLoginAfterSql(false);
              setSysModal("login");
            } else {
              setSysModal(null);
            }
          }}
        />
      )}
      {sysModal === "guide" && <HuongDanModal onClose={() => setSysModal(null)} />}
      {sysModal === "about" && <GioiThieuModal onClose={() => setSysModal(null)} />}

      <MessageDialog
        alertState={alertState}
        onClose={() => setAlertState(null)}
        onConfirm={() => {
          const cb = alertState?.onConfirm;
          setAlertState(null);
          if (cb) cb();
        }}
      />
    </div>
  );
}
