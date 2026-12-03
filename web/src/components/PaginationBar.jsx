import React from "react";

export default function PaginationBar({
  totalRecords,
  currentPage,
  pageSize,
  onPageChange,
  onPageSizeChange,
}) {
  const totalPages = Math.max(1, Math.ceil(totalRecords / pageSize));
  const safePage = Math.min(Math.max(1, currentPage), totalPages);

  const maxButtons = 7;
  let startP = Math.max(1, safePage - Math.floor(maxButtons / 2));
  const endP = Math.min(totalPages, startP + maxButtons - 1);
  if (endP - startP + 1 < maxButtons) {
    startP = Math.max(1, endP - maxButtons + 1);
  }
  const pages = [];
  for (let p = startP; p <= endP; p++) pages.push(p);

  return (
    <div className="pagination-bar">
      <div className="pagination-left">
        <span className="pagination-info">
          Trang {safePage} trên {totalPages} ({totalRecords} bản ghi)
        </span>
        <button
          type="button"
          className="page-nav-btn"
          disabled={safePage <= 1}
          onClick={() => onPageChange(safePage - 1)}
        >
          « Trước
        </button>
        {pages.map((p) => (
          <button
            key={p}
            type="button"
            className={`page-num-btn ${p === safePage ? "active" : ""}`}
            onClick={() => onPageChange(p)}
          >
            {p}
          </button>
        ))}
        <button
          type="button"
          className="page-nav-btn"
          disabled={safePage >= totalPages}
          onClick={() => onPageChange(safePage + 1)}
        >
          Sau »
        </button>
      </div>
      <div className="pagination-right">
        <span>Số bản ghi trên một trang:</span>
        <select
          className="qt-select"
          value={pageSize}
          onChange={(e) => onPageSizeChange(Number(e.target.value))}
          style={{ width: 66 }}
        >
          <option value={20}>20</option>
          <option value={50}>50</option>
          <option value={100}>100</option>
        </select>
      </div>
    </div>
  );
}
