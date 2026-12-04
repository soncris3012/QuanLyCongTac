import React, { useEffect, useState } from "react";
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
import HoSoDuyetPage from "./pages/HoSoDuyetPage.jsx";
import { BaoCaoCaNhanPage, BaoCaoTapThePage } from "./pages/BaoCaoPages.jsx";
import { DanhGiaCaNhanPage, DanhGiaTapThePage } from "./pages/DanhGiaPages.jsx";
import { DanhMucPage, DonViPage, QuanNhanPage } from "./pages/ToChucPages.jsx";
import { NhatKyPage, SaoLuuPage, TaiKhoanPage } from "./pages/QuanTriPages.jsx";
import {
  RepoActions,
  createInitialStore,
  currentDisplayName,
  currentQuanNhan,
  currentTaiKhoan,
} from "./data/mockRepository.js";

const STORAGE_KEY = "qlycongtac_mta_store_v1";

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

export default function App() {
  const [state, setState] = useState(loadStore);
  const [activePage, setActivePage] = useState("kehoach");
  const [sysModal, setSysModal] = useState(null);
  const [alertState, setAlertState] = useState(null);

  useEffect(() => {
    try {
      localStorage.setItem(STORAGE_KEY, JSON.stringify(state));
    } catch {
      // Ignore quota exceeded
    }
  }, [state]);

  const runAction = (actionName, ...args) => {
    const fn = RepoActions[actionName];
    if (!fn) return { ok: false, message: "Thao tác không hợp lệ." };
    const { nextState, res } = fn(state, ...args);
    if (res.ok && nextState !== state) {
      setState(nextState);
    }
    return res;
  };

  const showAlert = (kind, title, message, onConfirm = null) => {
    setAlertState({ kind, title, message, onConfirm });
  };

  const tk = currentTaiKhoan(state);
  const qn = currentQuanNhan(state);
  const unitName = currentDisplayName(state);

  const renderPage = () => {
    const common = { state, runAction, showAlert };
    switch (activePage) {
      case "kehoach": return <KeHoachPage {...common} />;
      case "congviec": return <CongViecPage {...common} />;
      case "maucongviec": return <MauCongViecPage {...common} />;
      case "lichdinhky": return <LichDinhKyPage {...common} />;
      case "phancongdonvi": return <PhanCongDonViPage {...common} />;
      case "viecnho": return <ViecNhoCaNhanPage {...common} />;
      case "lichban": return <LichBanPage {...common} />;
      case "hosoduyet": return <HoSoDuyetPage {...common} />;
      case "baocaotapthe": return <BaoCaoTapThePage {...common} />;
      case "baocaocanhan": return <BaoCaoCaNhanPage {...common} />;
      case "danhgiatapthe": return <DanhGiaTapThePage {...common} />;
      case "danhgiacanhan": return <DanhGiaCaNhanPage {...common} />;
      case "donvi": return <DonViPage {...common} />;
      case "quannhan": return <QuanNhanPage {...common} />;
      case "danhmuc": return <DanhMucPage {...common} />;
      case "taikhoan": return <TaiKhoanPage {...common} />;
      case "nhatky": return <NhatKyPage {...common} />;
      case "saoluu": return <SaoLuuPage {...common} />;
      default: return <KeHoachPage {...common} />;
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
        onResetData={() => {
          showAlert("confirm", "Khôi phục dữ liệu mẫu", "Đặt lại toàn bộ dữ liệu về trạng thái ban đầu của Tiểu đoàn 1?", () => {
            localStorage.removeItem(STORAGE_KEY);
            setState(createInitialStore());
            setActivePage("kehoach");
          });
        }}
      />

      <div className="body-wrapper">
        <SidebarTree activePage={activePage} onSelectPage={setActivePage} />
        {renderPage()}
      </div>

      <StatusFooterBar accountName={tk?.tenDangNhap} personName={qn?.hoTen} />

      {sysModal === "login" && (
        <LoginModal
          state={state}
          onClose={() => setSysModal(null)}
          onLogin={(user, pass) => {
            const res = runAction("dangNhap", user, pass);
            if (res.ok) setSysModal(null);
            return res;
          }}
        />
      )}
      {sysModal === "password" && (
        <DoiMatKhauModal
          onClose={() => setSysModal(null)}
          onSubmit={(oldP, newP) => {
            const res = runAction("doiMatKhau", oldP, newP);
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
