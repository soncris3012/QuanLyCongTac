import React, { useEffect, useRef, useState } from "react";
import BannerHeader from "./components/BannerHeader.jsx";
import TopMenuBar from "./components/TopMenuBar.jsx";
import SidebarTree from "./components/SidebarTree.jsx";
import StatusFooterBar from "./components/StatusFooterBar.jsx";
import { MessageDialog } from "./components/ModalDialog.jsx";
import LoginModal from "./dialogs/LoginModal.jsx";
import { DoiMatKhauModal, GioiThieuModal, HuongDanModal } from "./dialogs/HeThongDialogs.jsx";
import {
  CongViecPage,
  KeHoachPage,
  LichDinhKyPage,
  MauCongViecPage,
} from "./pages/KeHoachPages.jsx";
import { LichBanPage, PhanCongDonViPage, ViecNhoCaNhanPage } from "./pages/PhanCongPages.jsx";
import DeXuatKienNghiPage from "./pages/DeXuatKienNghiPage.jsx";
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
  loadFirebaseStore,
  saveFirebaseStoreDiff,
  subscribeFirebaseMeta,
} from "./api/firebaseDb.js";

const SESSION_TK_KEY = "qlycongtac_mta_tk_id";

function getSavedTkId() {
  try {
    const v = Number(localStorage.getItem(SESSION_TK_KEY));
    return Number.isFinite(v) && v > 0 ? v : 1;
  } catch {
    return 1;
  }
}

export default function App() {
  const [state, setState] = useState(() => ({
    ...createInitialStore(),
    currentTaiKhoanId: getSavedTkId(),
  }));
  const [activePage, setActivePage] = useState("kehoach");
  const [sysModal, setSysModal] = useState(null);
  const [alertState, setAlertState] = useState(null);
  const lastLocalWriteRef = useRef(null);
  const currentTkRef = useRef(state.currentTaiKhoanId);

  useEffect(() => {
    currentTkRef.current = state.currentTaiKhoanId;
  }, [state.currentTaiKhoanId]);

  useEffect(() => {
    let cancelled = false;
    let initialDone = false;
    async function syncFromFirebase() {
      try {
        const remoteState = await loadFirebaseStore(currentTkRef.current || getSavedTkId());
        if (!cancelled && remoteState) {
          setState(remoteState);
        }
      } catch (err) {
        console.error("Firebase Firestore load error:", err);
      } finally {
        initialDone = true;
      }
    }
    syncFromFirebase();

    const unsub = subscribeFirebaseMeta((remoteUpdatedAt) => {
      if (!initialDone) return;
      if (lastLocalWriteRef.current && remoteUpdatedAt === lastLocalWriteRef.current) {
        return;
      }
      syncFromFirebase();
    });

    return () => {
      cancelled = true;
      unsub();
    };
  }, []);

  useEffect(() => {
    try {
      localStorage.setItem(SESSION_TK_KEY, String(state.currentTaiKhoanId || 1));
    } catch {
      // Ignore storage errors
    }
  }, [state.currentTaiKhoanId]);

  const showAlert = (kind, title, message, onConfirm = null) => {
    setAlertState({ kind, title, message, onConfirm });
  };

  const runAction = async (actionName, ...args) => {
    const fn = RepoActions[actionName];
    if (!fn) return { ok: false, message: "Thao tác không hợp lệ." };
    const { nextState, res } = fn(state, ...args);
    if (res.ok && nextState !== state) {
      setState(nextState);
      try {
        const writtenAt = await saveFirebaseStoreDiff(state, nextState);
        if (writtenAt) lastLocalWriteRef.current = writtenAt;
      } catch (err) {
        console.error("Firebase Firestore save error:", err);
        showAlert("warning", "Lỗi đồng bộ Firebase", "Thao tác đã lưu tạm trên trình duyệt nhưng chưa đồng bộ lên Firebase: " + (err?.message || err));
      }
    }
    return res;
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
      case "dexuat": return <DeXuatKienNghiPage key={pageKey} {...common} />;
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
        onLogout={() => setSysModal("login")}
        onOpenGuide={() => setSysModal("guide")}
        onOpenAbout={() => setSysModal("about")}
        onSelectPage={setActivePage}
      />

      <div className="body-wrapper">
        <SidebarTree activePage={activePage} onSelectPage={setActivePage} />
        {renderPage()}
      </div>

      <StatusFooterBar
        accountName={tk?.tenDangNhap}
        personName={qn?.hoTen}
      />

      {sysModal === "login" && (
        <LoginModal
          state={state}
          onClose={() => setSysModal(null)}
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
