import React from "react";

export function ModalDialog({ title, wide = false, onClose, children, footer }) {
  return (
    <div className="modal-backdrop" role="dialog" aria-modal="true">
      <div className={`modal-window ${wide ? "wide" : ""}`}>
        <div className="modal-titlebar">
          <span>{title}</span>
          <button type="button" className="modal-close-x" onClick={onClose} aria-label="Đóng">
            ✕
          </button>
        </div>
        <div className="modal-body">{children}</div>
        {footer && <div className="modal-footer">{footer}</div>}
      </div>
    </div>
  );
}

export function MessageDialog({ alertState, onClose, onConfirm }) {
  if (!alertState) return null;
  const { kind = "info", title, message } = alertState;
  return (
    <ModalDialog
      title={title}
      onClose={onClose}
      footer={
        kind === "confirm" ? (
          <>
            <button type="button" className="btn-primary" onClick={onConfirm}>
              <img src="/icons/check_green.png" alt="" className="btn-icon" /> Đồng ý
            </button>
            <button type="button" className="btn-action" onClick={onClose}>
              Hủy bỏ
            </button>
          </>
        ) : (
          <button type="button" className="btn-primary" onClick={onClose}>
            Đóng
          </button>
        )
      }
    >
      <div className={kind === "warning" ? "warn-banner" : "info-banner"}>{message}</div>
    </ModalDialog>
  );
}
