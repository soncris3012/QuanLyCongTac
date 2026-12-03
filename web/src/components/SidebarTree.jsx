import React, { useState } from "react";

export const NAV_GROUPS = [
  {
    id: "kehoach",
    label: "Kế hoạch",
    icon: "/icons/folder_plan.png",
    items: [
      { key: "kehoach", label: "Kế hoạch công tác", icon: "/icons/page_plan.png" },
      { key: "congviec", label: "Công việc", icon: "/icons/task_doc.png" },
      { key: "maucongviec", label: "Mẫu công việc", icon: "/icons/template.png" },
      { key: "lichdinhky", label: "Lịch định kỳ", icon: "/icons/calendar.png" },
    ],
  },
  {
    id: "phancong",
    label: "Phân công",
    icon: "/icons/assign.png",
    items: [
      { key: "phancongdonvi", label: "Phân công đơn vị", icon: "/icons/dept_task.png" },
      { key: "viecnho", label: "Việc nhỏ & phân công cá nhân", icon: "/icons/person_task.png" },
      { key: "lichban", label: "Lịch bận quân nhân", icon: "/icons/clock_busy.png" },
    ],
  },
  {
    id: "hosoduyet",
    label: "Hồ sơ duyệt",
    icon: "/icons/dossier.png",
    items: [
      { key: "hosoduyet", label: "Hồ sơ đề xuất & phê duyệt", icon: "/icons/send.png" },
    ],
  },
  {
    id: "baocao",
    label: "Báo cáo",
    icon: "/icons/report_group.png",
    items: [
      { key: "baocaotapthe", label: "Báo cáo tập thể", icon: "/icons/report_group.png" },
      { key: "baocaocanhan", label: "Báo cáo cá nhân", icon: "/icons/report_person.png" },
    ],
  },
  {
    id: "danhgia",
    label: "Đánh giá",
    icon: "/icons/star_eval.png",
    items: [
      { key: "danhgiatapthe", label: "Đánh giá tập thể", icon: "/icons/check_green.png" },
      { key: "danhgiacanhan", label: "Đánh giá cá nhân", icon: "/icons/star_eval.png" },
    ],
  },
  {
    id: "tochuc",
    label: "Tổ chức",
    icon: "/icons/org_tree.png",
    items: [
      { key: "donvi", label: "Đơn vị", icon: "/icons/org_tree.png" },
      { key: "quannhan", label: "Quân nhân & quá trình công tác", icon: "/icons/users.png" },
      { key: "danhmuc", label: "Danh mục (Cấp bậc, Chức vụ, Mức đánh giá)", icon: "/icons/catalog.png" },
    ],
  },
  {
    id: "quantri",
    label: "Quản trị",
    icon: "/icons/shield_key.png",
    items: [
      { key: "taikhoan", label: "Tài khoản & phân quyền", icon: "/icons/shield_key.png" },
      { key: "nhatky", label: "Nhật ký thao tác", icon: "/icons/log.png" },
      { key: "saoluu", label: "Lịch sử sao lưu", icon: "/icons/backup.png" },
    ],
  },
];

export default function SidebarTree({ activePage, onSelectPage }) {
  const [expanded, setExpanded] = useState({ kehoach: true });

  const toggleGroup = (id) => {
    setExpanded((prev) => ({ ...prev, [id]: !prev[id] }));
  };

  return (
    <aside className="sidebar-panel" aria-label="Điều hướng nghiệp vụ">
      {NAV_GROUPS.map((g) => {
        const isOpen = Boolean(expanded[g.id]);
        return (
          <div key={g.id}>
            <button
              type="button"
              className="sidebar-group-btn"
              onClick={() => toggleGroup(g.id)}
            >
              <span className="sidebar-arrow">{isOpen ? "▼" : "▶"}</span>
              <img src={g.icon} alt="" className="sidebar-icon" />
              <span>{g.label}</span>
            </button>
            {isOpen && (
              <div className="sidebar-children">
                {g.items.map((item) => (
                  <button
                    key={item.key}
                    type="button"
                    className={`sidebar-leaf-btn ${activePage === item.key ? "active" : ""}`}
                    onClick={() => onSelectPage(item.key)}
                    title={item.label}
                  >
                    <img src={item.icon} alt="" className="sidebar-icon" />
                    <span className="sidebar-leaf-label">{item.label}</span>
                  </button>
                ))}
              </div>
            )}
          </div>
        );
      })}
    </aside>
  );
}
