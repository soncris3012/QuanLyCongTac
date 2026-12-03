import React, { useEffect, useRef, useState } from "react";

export default function TopMenuBar({ onSwitchAccount, onChangePass, onLogout, onOpenGuide, onOpenAbout, onResetData }) {
  const [openMenu, setOpenMenu] = useState(null);
  const barRef = useRef(null);

  useEffect(() => {
    const handleOutside = (e) => {
      if (barRef.current && !barRef.current.contains(e.target)) {
        setOpenMenu(null);
      }
    };
    document.addEventListener("mousedown", handleOutside);
    return () => document.removeEventListener("mousedown", handleOutside);
  }, []);

  const runAction = (fn) => {
    setOpenMenu(null);
    fn();
  };

  return (
    <nav className="top-menubar" ref={barRef}>
      <div className="menubar-items">
        <div className="menubar-item-wrap">
          <button
            type="button"
            className={`menubar-trigger ${openMenu === "sys" ? "open" : ""}`}
            onClick={() => setOpenMenu(openMenu === "sys" ? null : "sys")}
          >
            Hệ thống
          </button>
          {openMenu === "sys" && (
            <div className="menubar-dropdown">
              <button type="button" className="menubar-action" onClick={() => runAction(onSwitchAccount)}>
                <img src="/icons/users.png" alt="" /> Chuyển tài khoản...
              </button>
              <button type="button" className="menubar-action" onClick={() => runAction(onChangePass)}>
                <img src="/icons/shield_key.png" alt="" /> Đổi mật khẩu
              </button>
              <div className="menubar-sep" />
              <button type="button" className="menubar-action" onClick={() => runAction(onLogout)}>
                <img src="/icons/go.png" alt="" /> Đăng xuất
              </button>
              <div className="menubar-sep" />
              <button type="button" className="menubar-action" onClick={() => runAction(onResetData)}>
                <img src="/icons/generate.png" alt="" /> Khôi phục dữ liệu ban đầu
              </button>
            </div>
          )}
        </div>

        <div className="menubar-item-wrap">
          <button
            type="button"
            className={`menubar-trigger ${openMenu === "help" ? "open" : ""}`}
            onClick={() => setOpenMenu(openMenu === "help" ? null : "help")}
          >
            Trợ giúp
          </button>
          {openMenu === "help" && (
            <div className="menubar-dropdown">
              <button type="button" className="menubar-action" onClick={() => runAction(onOpenGuide)}>
                <img src="/icons/page_plan.png" alt="" /> Hướng dẫn nghiệp vụ
              </button>
              <div className="menubar-sep" />
              <button type="button" className="menubar-action" onClick={() => runAction(onOpenAbout)}>
                <img src="/icons/info.png" alt="" /> Giới thiệu
              </button>
            </div>
          )}
        </div>
      </div>
    </nav>
  );
}
