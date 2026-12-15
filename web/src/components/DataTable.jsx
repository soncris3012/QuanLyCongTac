import React from "react";

export default function DataTable({
  columns,
  rows,
  hasCheckbox = true,
  checkedKeys = [],
  onToggleCheck,
  selectedKey = null,
  onSelectRow,
  onDoubleClickRow,
  rowKey,
  emptyText = "Không có dữ liệu phù hợp.",
}) {
  return (
    <div className="table-scroll">
      <table className="qt-table">
        <thead>
          <tr>
            {hasCheckbox && <th className="col-check">☐</th>}
            {columns.map((col, idx) => (
              <th key={idx} style={col.width ? { width: col.width } : undefined}>
                {col.label}
              </th>
            ))}
          </tr>
        </thead>
        <tbody>
          {rows.length === 0 ? (
            <tr>
              <td colSpan={columns.length + (hasCheckbox ? 1 : 0)} className="empty-row">
                {emptyText}
              </td>
            </tr>
          ) : (
            rows.map((row, rIdx) => {
              const k = rowKey ? rowKey(row, rIdx) : rIdx;
              const isSelected = selectedKey != null && selectedKey === k;
              const isChecked = checkedKeys.includes(k);
              return (
                <tr
                  key={k}
                  className={isSelected ? "selected" : ""}
                  onClick={() => onSelectRow && onSelectRow(row, k)}
                  onDoubleClick={() => onDoubleClickRow && onDoubleClickRow(row, k)}
                >
                  {hasCheckbox && (
                    <td
                      className="col-check"
                      onClick={(e) => {
                        e.stopPropagation();
                        onSelectRow && onSelectRow(row, k);
                      }}
                    >
                      <input
                        type="checkbox"
                        checked={isChecked}
                        onChange={() => onToggleCheck && onToggleCheck(k, row)}
                        style={{ cursor: "pointer" }}
                      />
                    </td>
                  )}
                  {columns.map((col, cIdx) => {
                    const cls = [
                      col.align === "center" ? "td-center" : "",
                      col.className ? (typeof col.className === "function" ? col.className(row) : col.className) : "",
                    ]
                      .filter(Boolean)
                      .join(" ");
                    return (
                      <td key={cIdx} className={cls}>
                        {col.render ? col.render(row, rIdx) : row[col.key]}
                      </td>
                    );
                  })}
                </tr>
              );
            })
          )}
        </tbody>
      </table>
    </div>
  );
}
