import { useMemo, useState } from "react";

export function usePagination(items, initialSize = 20) {
  const [page, setPage] = useState(1);
  const [pageSize, setPageSize] = useState(initialSize);

  const total = items.length;
  const totalPages = Math.max(1, Math.ceil(total / pageSize));
  const safePage = Math.min(Math.max(1, page), totalPages);

  const slice = useMemo(() => {
    const start = (safePage - 1) * pageSize;
    return items.slice(start, start + pageSize);
  }, [items, safePage, pageSize]);

  return {
    page: safePage,
    pageSize,
    total,
    slice,
    setPage,
    setPageSize: (sz) => {
      setPageSize(sz);
      setPage(1);
    },
    resetPage: () => setPage(1),
  };
}
