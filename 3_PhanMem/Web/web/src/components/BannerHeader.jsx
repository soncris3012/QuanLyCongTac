import React from "react";
import { fmtDate } from "../data/mockRepository.js";

export default function BannerHeader({ unitName, systemDate }) {
  return (
    <header className="banner-frame">
      <div className="banner-left">
        <img src="/logo.png" alt="Học viện Kỹ thuật Quân sự" className="banner-logo" />
        <div className="banner-titles">
          <div className="banner-academy">HỌC VIỆN KỸ THUẬT QUÂN SỰ</div>
          <div className="banner-main-title">QUẢN LÝ CÔNG TÁC - TIỂU ĐOÀN 1</div>
        </div>
      </div>
      <div className="banner-right">
        <div className="banner-sub">HỆ THỐNG CHỈ HUY - QUẢN LÝ CÔNG TÁC</div>
        <div className="banner-unit">{unitName}</div>
        <div className="banner-date">Ngày {fmtDate(systemDate)}</div>
      </div>
    </header>
  );
}
