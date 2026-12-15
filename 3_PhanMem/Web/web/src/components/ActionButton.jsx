import React from "react";

export default function ActionButton({
  icon,
  children,
  onClick,
  disabled = false,
  variant = "action",
  type = "button",
}) {
  const cls =
    variant === "primary"
      ? "btn-primary"
      : variant === "danger"
      ? "btn-danger"
      : variant === "search"
      ? "btn-search"
      : "btn-action";

  return (
    <button type={type} className={cls} onClick={onClick} disabled={disabled}>
      {icon && <img src={icon} alt="" className="btn-icon" />}
      <span>{children}</span>
    </button>
  );
}
