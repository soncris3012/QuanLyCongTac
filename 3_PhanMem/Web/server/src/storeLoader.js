function pad2(n) {
  return String(n).padStart(2, "0");
}

function fmtDateUtc(val) {
  if (!val) return null;
  if (val instanceof Date) {
    return `${val.getUTCFullYear()}-${pad2(val.getUTCMonth() + 1)}-${pad2(val.getUTCDate())}`;
  }
  return String(val).slice(0, 10);
}

function fmtDtUtc(val) {
  if (!val) return null;
  if (val instanceof Date) {
    return `${fmtDateUtc(val)}T${pad2(val.getUTCHours())}:${pad2(val.getUTCMinutes())}`;
  }
  return String(val).replace(" ", "T").slice(0, 16);
}

function fmtTimeUtc(val) {
  if (!val) return "";
  if (val instanceof Date) {
    return `${pad2(val.getUTCHours())}:${pad2(val.getUTCMinutes())}`;
  }
  return String(val).slice(0, 5);
}

function maxPlusOne(rows, key) {
  let max = 0;
  for (const r of rows) {
    const v = Number(r[key]) || 0;
    if (v > max) max = v;
  }
  return max + 1;
}

export async function loadFullStore(pool, currentTaiKhoanId = 1, systemDate = "2026-12-10") {
  const q = (text) => pool.request().query(text).then((r) => r.recordset);

  const [
    capBacRows,
    chucVuRows,
    mucRows,
    chucNangRows,
    donViRows,
    quanNhanRows,
    qtDvRows,
    taiKhoanRows,
    capQuyenRows,
    keHoachRows,
    mauRows,
    lichRows,
    congViecRows,
    pcdvRows,
    trienKhaiRows,
    viecNhoRows,
    pccnRows,
    lichBanRows,
    hoSoRows,
    lichSuDuyetRows,
    bcttRows,
    tgttRows,
    dgttRows,
    nxcnRows,
    bccnRows,
    dgcnRows,
    nhatKyRows,
    saoLuuRows,
  ] = await Promise.all([
    q("SELECT MaCapBac, TenCapBac FROM dbo.CapBac ORDER BY MaCapBac"),
    q("SELECT MaChucVu, TenChucVu FROM dbo.ChucVu ORDER BY MaChucVu"),
    q("SELECT MaMuc, TenMuc FROM dbo.MucDanhGia ORDER BY MaMuc"),
    q("SELECT MaChucNang, TenChucNang FROM dbo.ChucNang ORDER BY MaChucNang"),
    q("SELECT MaDonVi, KyHieu, TenDonVi, CapDonVi, MaDonViCha, HoatDong FROM dbo.DonVi ORDER BY MaDonVi"),
    q("SELECT MaQuanNhan, SoHieu, HoTen, MaCapBac, MaChucVu, HoatDong FROM dbo.QuanNhan ORDER BY MaQuanNhan"),
    q("SELECT MaQuanNhan, TuLuc, MaDonVi, DenLuc FROM dbo.QuaTrinhDonVi ORDER BY MaQuanNhan, TuLuc"),
    q("SELECT MaTaiKhoan, MaQuanNhan, TenDangNhap, MatKhauBam, Khoa FROM dbo.TaiKhoan ORDER BY MaTaiKhoan"),
    q("SELECT MaTaiKhoan, MaChucNang, MaDonViPhamVi, BaoGomCapDuoi FROM dbo.CapQuyen ORDER BY MaTaiKhoan, MaChucNang, MaDonViPhamVi"),
    q("SELECT MaKeHoach, SoKeHoach, TenKeHoach, NoiDung, MaDonViLap, MaNguoiLap, BatDau, KetThuc, NhapLuc FROM dbo.KeHoach ORDER BY MaKeHoach"),
    q("SELECT MaMau, TenMau, NoiDungMau, CheDoDanhGia FROM dbo.MauCongViec ORDER BY MaMau"),
    q("SELECT MaLich, MaMau, MaDonVi, ThuTrongTuan, GioBatDau, GioKetThuc, TuNgay, DenNgay, HoatDong FROM dbo.LichDinhKy ORDER BY MaLich"),
    q("SELECT MaCongViec, SoCongViec, MaKeHoach, MaDonViQuanLy, TenCongViec, NoiDung, Loai, MaLich, NgayLich, CheDoDanhGia, BatDau, KetThuc, PhatSinhLuc, MaNguoiNhap, NhapLuc FROM dbo.CongViec ORDER BY MaCongViec"),
    q("SELECT MaCongViec, MaDonVi, VaiTro, MaDonViGiao, NoiDungPhanViec, MaNguoiPhuTrach, GiaoLuc FROM dbo.PhanCongDonVi ORDER BY MaCongViec, MaDonVi"),
    q("SELECT MaKeHoach, MaCongViecGoc, MaDonViNhan FROM dbo.TrienKhai ORDER BY MaKeHoach"),
    q("SELECT MaViecNho, MaCongViec, MaDonVi, MaViecNhoCha, TenViecNho, NoiDung, BatDau, KetThuc, MaNguoiTao, TaoLuc FROM dbo.ViecNho ORDER BY MaViecNho"),
    q("SELECT MaViecNho, MaQuanNhan, GiaoLuc FROM dbo.PhanCongCaNhan ORDER BY MaViecNho, MaQuanNhan"),
    q("SELECT MaLichBan, MaQuanNhan, BatDau, KetThuc, LoaiBan, LyDo, MaNguoiNhap, NhapLuc FROM dbo.LichBan ORDER BY MaLichBan"),
    q("SELECT MaHoSo, MaKeHoach, MaCongViec, MaNguoiTrinh, MaDonViNhanDau, TrinhLuc FROM dbo.HoSoDeXuat ORDER BY MaHoSo"),
    q("SELECT MaHoSo, SoBuoc, MaNguoiXuLy, MaDonViXuLy, HanhDong, MaDonViNhan, ThoiDiem, YKien FROM dbo.LichSuDuyet ORDER BY MaHoSo, SoBuoc"),
    q("SELECT MaBaoCao, MaCongViec, MaDonVi, LanBaoCao, ThucTeLuc, KetQua, LyDo, NoiDung, MaNguoiNhap, NhapLuc FROM dbo.BaoCaoTapThe ORDER BY MaBaoCao"),
    q("SELECT MaBaoCao, MaQuanNhan, TrangThai, LyDo FROM dbo.ThamGiaThucTe ORDER BY MaBaoCao, MaQuanNhan"),
    q("SELECT MaDanhGia, MaBaoCao, MaDonViDanhGia, LanDanhGia, HoanThanh, MaMuc, LyDo, NhanXet, MaNguoiDanhGia, DanhGiaLuc FROM dbo.DanhGiaTapThe ORDER BY MaDanhGia"),
    q("SELECT MaNhanXet, MaBaoCao, MaQuanNhan, Loai, NoiDung, MaNguoiNhanXet, NhanXetLuc FROM dbo.NhanXetCaNhan ORDER BY MaNhanXet"),
    q("SELECT MaBaoCaoCaNhan, MaViecNho, MaQuanNhan, LanBaoCao, KetQua, LyDo, NoiDung, ThucTeLuc, MaNguoiNhap, NhapLuc FROM dbo.BaoCaoCaNhan ORDER BY MaBaoCaoCaNhan"),
    q("SELECT MaDanhGiaCaNhan, MaBaoCaoCaNhan, MaDonViDanhGia, LanDanhGia, HoanThanh, MaMuc, LyDo, NhanXet, MaNguoiDanhGia, DanhGiaLuc FROM dbo.DanhGiaCaNhan ORDER BY MaDanhGiaCaNhan"),
    q("SELECT MaNhatKy, MaTaiKhoan, ThoiDiem, LoaiThaoTac, DoiTuong, MaDoiTuong, ChiTiet FROM dbo.NhatKyThaoTac ORDER BY MaNhatKy"),
    q("SELECT MaLan, MaTaiKhoan, Loai, BatDau, KetThuc, ThanhCong, ViTriTep, MaKiemTra FROM dbo.LichSuSaoLuu ORDER BY MaLan"),
  ]);

  let deXuatRows = [];
  let lichSuDeXuatRows = [];
  try {
    [deXuatRows, lichSuDeXuatRows] = await Promise.all([
      q("SELECT MaDeXuat, MaDonViDeXuat, MaNguoiDeXuat, MaDonViNhan, NoiDungDeXuat, ThoiDiemDeXuat, TrangThai, MaNguoiXuLy, ThoiDiemXuLy, YKienXuLy FROM dexuat.DeXuatKienNghi ORDER BY MaDeXuat"),
      q("SELECT MaLichSu, MaDeXuat, SoBuoc, MaDonViXuLy, MaNguoiXuLy, HanhDong, ThoiDiem, YKien FROM dexuat.LichSuXuLyDeXuat ORDER BY MaLichSu"),
    ]);
  } catch {
    deXuatRows = [];
    lichSuDeXuatRows = [];
  }

  const capBacs = capBacRows.map((r) => ({ maCapBac: r.MaCapBac, tenCapBac: r.TenCapBac }));
  const chucVus = chucVuRows.map((r) => ({ maChucVu: r.MaChucVu, tenChucVu: r.TenChucVu }));
  const mucDanhGias = mucRows.map((r) => ({ maMuc: r.MaMuc, tenMuc: r.TenMuc }));
  const chucNangs = chucNangRows.map((r) => ({ maChucNang: r.MaChucNang, tenChucNang: r.TenChucNang }));
  const donVis = donViRows.map((r) => ({
    maDonVi: r.MaDonVi,
    kyHieu: r.KyHieu,
    tenDonVi: r.TenDonVi,
    capDonVi: r.CapDonVi,
    maDonViCha: r.MaDonViCha ?? null,
    hoatDong: Boolean(r.HoatDong),
  }));
  const quanNhans = quanNhanRows.map((r) => ({
    maQuanNhan: r.MaQuanNhan,
    soHieu: r.SoHieu,
    hoTen: r.HoTen,
    maCapBac: r.MaCapBac,
    maChucVu: r.MaChucVu,
    hoatDong: Boolean(r.HoatDong),
  }));
  const quaTrinhDonVis = qtDvRows.map((r) => ({
    maQuanNhan: r.MaQuanNhan,
    tuLuc: fmtDtUtc(r.TuLuc),
    maDonVi: r.MaDonVi,
    denLuc: fmtDtUtc(r.DenLuc),
  }));
  const taiKhoans = taiKhoanRows.map((r) => ({
    maTaiKhoan: r.MaTaiKhoan,
    maQuanNhan: r.MaQuanNhan,
    tenDangNhap: r.TenDangNhap,
    matKhauBam: r.MatKhauBam,
    khoa: Boolean(r.Khoa),
  }));
  const capQuyens = capQuyenRows.map((r) => ({
    maTaiKhoan: r.MaTaiKhoan,
    maChucNang: r.MaChucNang,
    maDonViPhamVi: r.MaDonViPhamVi,
    baoGomCapDuoi: Boolean(r.BaoGomCapDuoi),
  }));
  const keHoachs = keHoachRows.map((r) => ({
    maKeHoach: r.MaKeHoach,
    soKeHoach: r.SoKeHoach,
    tenKeHoach: r.TenKeHoach,
    noiDung: r.NoiDung || "",
    maDonViLap: r.MaDonViLap,
    maNguoiLap: r.MaNguoiLap,
    batDau: fmtDtUtc(r.BatDau),
    ketThuc: fmtDtUtc(r.KetThuc),
    nhapLuc: fmtDtUtc(r.NhapLuc),
  }));
  const mauCongViecs = mauRows.map((r) => ({
    maMau: r.MaMau,
    tenMau: r.TenMau,
    noiDungMau: r.NoiDungMau,
    cheDoDanhGia: r.CheDoDanhGia,
  }));
  const lichDinhKys = lichRows.map((r) => ({
    maLich: r.MaLich,
    maMau: r.MaMau,
    maDonVi: r.MaDonVi,
    thuTrongTuan: Number(r.ThuTrongTuan),
    gioBatDau: fmtTimeUtc(r.GioBatDau),
    gioKetThuc: fmtTimeUtc(r.GioKetThuc),
    tuNgay: fmtDateUtc(r.TuNgay),
    denNgay: fmtDateUtc(r.DenNgay),
    hoatDong: Boolean(r.HoatDong),
  }));
  const congViecs = congViecRows.map((r) => ({
    maCongViec: r.MaCongViec,
    soCongViec: r.SoCongViec,
    maKeHoach: r.MaKeHoach ?? null,
    maDonViQuanLy: r.MaDonViQuanLy,
    tenCongViec: r.TenCongViec,
    noiDung: r.NoiDung || "",
    loai: r.Loai,
    maLich: r.MaLich ?? null,
    ngayLich: fmtDateUtc(r.NgayLich),
    cheDoDanhGia: r.CheDoDanhGia,
    batDau: fmtDtUtc(r.BatDau),
    ketThuc: fmtDtUtc(r.KetThuc),
    phatSinhLuc: fmtDtUtc(r.PhatSinhLuc),
    maNguoiNhap: r.MaNguoiNhap,
    nhapLuc: fmtDtUtc(r.NhapLuc),
  }));
  const phanCongDonVis = pcdvRows.map((r) => ({
    maCongViec: r.MaCongViec,
    maDonVi: r.MaDonVi,
    vaiTro: r.VaiTro,
    maDonViGiao: r.MaDonViGiao ?? null,
    noiDungPhanViec: r.NoiDungPhanViec,
    maNguoiPhuTrach: r.MaNguoiPhuTrach ?? null,
    giaoLuc: fmtDtUtc(r.GiaoLuc),
  }));
  const trienKhais = trienKhaiRows.map((r) => ({
    maKeHoach: r.MaKeHoach,
    maCongViecGoc: r.MaCongViecGoc,
    maDonViNhan: r.MaDonViNhan,
  }));
  const viecNhos = viecNhoRows.map((r) => ({
    maViecNho: r.MaViecNho,
    maCongViec: r.MaCongViec,
    maDonVi: r.MaDonVi,
    maViecNhoCha: r.MaViecNhoCha ?? null,
    tenViecNho: r.TenViecNho,
    noiDung: r.NoiDung || "",
    batDau: fmtDtUtc(r.BatDau),
    ketThuc: fmtDtUtc(r.KetThuc),
    maNguoiTao: r.MaNguoiTao,
    taoLuc: fmtDtUtc(r.TaoLuc),
  }));
  const phanCongCaNhans = pccnRows.map((r) => ({
    maViecNho: r.MaViecNho,
    maQuanNhan: r.MaQuanNhan,
    giaoLuc: fmtDtUtc(r.GiaoLuc),
  }));
  const lichBans = lichBanRows.map((r) => ({
    maLichBan: Number(r.MaLichBan),
    maQuanNhan: r.MaQuanNhan,
    batDau: fmtDtUtc(r.BatDau),
    ketThuc: fmtDtUtc(r.KetThuc),
    loaiBan: r.LoaiBan,
    lyDo: r.LyDo,
    maNguoiNhap: r.MaNguoiNhap,
    nhapLuc: fmtDtUtc(r.NhapLuc),
  }));
  const hoSoDeXuats = hoSoRows.map((r) => ({
    maHoSo: Number(r.MaHoSo),
    maKeHoach: r.MaKeHoach ?? null,
    maCongViec: r.MaCongViec ?? null,
    maNguoiTrinh: r.MaNguoiTrinh,
    maDonViNhanDau: r.MaDonViNhanDau,
    trinhLuc: fmtDtUtc(r.TrinhLuc),
  }));
  const lichSuDuyets = lichSuDuyetRows.map((r) => ({
    maHoSo: Number(r.MaHoSo),
    soBuoc: r.SoBuoc,
    maNguoiXuLy: r.MaNguoiXuLy,
    maDonViXuLy: r.MaDonViXuLy,
    hanhDong: r.HanhDong,
    maDonViNhan: r.MaDonViNhan ?? null,
    thoiDiem: fmtDtUtc(r.ThoiDiem),
    yKien: r.YKien || "",
  }));
  const baoCaoTapThes = bcttRows.map((r) => ({
    maBaoCao: Number(r.MaBaoCao),
    maCongViec: r.MaCongViec,
    maDonVi: r.MaDonVi,
    lanBaoCao: r.LanBaoCao,
    thucTeLuc: fmtDtUtc(r.ThucTeLuc),
    ketQua: r.KetQua,
    lyDo: r.LyDo || "",
    noiDung: r.NoiDung || "",
    maNguoiNhap: r.MaNguoiNhap,
    nhapLuc: fmtDtUtc(r.NhapLuc),
  }));
  const thamGiaThucTes = tgttRows.map((r) => ({
    maBaoCao: Number(r.MaBaoCao),
    maQuanNhan: r.MaQuanNhan,
    trangThai: r.TrangThai,
    lyDo: r.LyDo || "",
  }));
  const danhGiaTapThes = dgttRows.map((r) => ({
    maDanhGia: Number(r.MaDanhGia),
    maBaoCao: Number(r.MaBaoCao),
    maDonViDanhGia: r.MaDonViDanhGia,
    lanDanhGia: r.LanDanhGia,
    hoanThanh: Boolean(r.HoanThanh),
    maMuc: r.MaMuc ?? null,
    lyDo: r.LyDo || "",
    nhanXet: r.NhanXet || "",
    maNguoiDanhGia: r.MaNguoiDanhGia,
    danhGiaLuc: fmtDtUtc(r.DanhGiaLuc),
  }));
  const nhanXetCaNhans = nxcnRows.map((r) => ({
    maNhanXet: Number(r.MaNhanXet),
    maBaoCao: Number(r.MaBaoCao),
    maQuanNhan: r.MaQuanNhan,
    loai: r.Loai,
    noiDung: r.NoiDung,
    maNguoiNhanXet: r.MaNguoiNhanXet,
    nhanXetLuc: fmtDtUtc(r.NhanXetLuc),
  }));
  const baoCaoCaNhans = bccnRows.map((r) => ({
    maBaoCaoCaNhan: Number(r.MaBaoCaoCaNhan),
    maViecNho: r.MaViecNho,
    maQuanNhan: r.MaQuanNhan,
    lanBaoCao: r.LanBaoCao,
    ketQua: r.KetQua,
    lyDo: r.LyDo || "",
    noiDung: r.NoiDung || "",
    thucTeLuc: fmtDtUtc(r.ThucTeLuc),
    maNguoiNhap: r.MaNguoiNhap,
    nhapLuc: fmtDtUtc(r.NhapLuc),
  }));
  const danhGiaCaNhans = dgcnRows.map((r) => ({
    maDanhGiaCaNhan: Number(r.MaDanhGiaCaNhan),
    maBaoCaoCaNhan: Number(r.MaBaoCaoCaNhan),
    maDonViDanhGia: r.MaDonViDanhGia,
    lanDanhGia: r.LanDanhGia,
    hoanThanh: Boolean(r.HoanThanh),
    maMuc: r.MaMuc ?? null,
    lyDo: r.LyDo || "",
    nhanXet: r.NhanXet || "",
    maNguoiDanhGia: r.MaNguoiDanhGia,
    danhGiaLuc: fmtDtUtc(r.DanhGiaLuc),
  }));
  const nhatKys = nhatKyRows.map((r) => ({
    maNhatKy: Number(r.MaNhatKy),
    maTaiKhoan: r.MaTaiKhoan ?? null,
    thoiDiem: fmtDtUtc(r.ThoiDiem),
    loaiThaoTac: r.LoaiThaoTac,
    doiTuong: r.DoiTuong,
    maDoiTuong: r.MaDoiTuong,
    chiTiet: r.ChiTiet || "",
  }));
  const lichSuSaoLuus = saoLuuRows.map((r) => ({
    maLan: Number(r.MaLan),
    maTaiKhoan: r.MaTaiKhoan ?? null,
    loai: r.Loai,
    batDau: fmtDtUtc(r.BatDau),
    ketThuc: fmtDtUtc(r.KetThuc),
    thanhCong: r.ThanhCong == null ? null : Boolean(r.ThanhCong),
    viTriTep: r.ViTriTep,
    maKiemTra: r.MaKiemTra || "",
  }));

  const resolvedTkId = taiKhoans.some((t) => t.maTaiKhoan === currentTaiKhoanId)
    ? currentTaiKhoanId
    : (taiKhoans.find((t) => !t.khoa)?.maTaiKhoan || taiKhoans[0]?.maTaiKhoan || 1);

  return {
    systemDate,
    currentTaiKhoanId: resolvedTkId,
    seq: {
      capBac: maxPlusOne(capBacs, "maCapBac"),
      chucVu: maxPlusOne(chucVus, "maChucVu"),
      donVi: maxPlusOne(donVis, "maDonVi"),
      quanNhan: maxPlusOne(quanNhans, "maQuanNhan"),
      taiKhoan: maxPlusOne(taiKhoans, "maTaiKhoan"),
      keHoach: maxPlusOne(keHoachs, "maKeHoach"),
      mau: maxPlusOne(mauCongViecs, "maMau"),
      lich: maxPlusOne(lichDinhKys, "maLich"),
      congViec: maxPlusOne(congViecs, "maCongViec"),
      viecNho: maxPlusOne(viecNhos, "maViecNho"),
      lichBan: maxPlusOne(lichBans, "maLichBan"),
      hoSo: maxPlusOne(hoSoDeXuats, "maHoSo"),
      baoCaoTT: maxPlusOne(baoCaoTapThes, "maBaoCao"),
      mucDanhGia: maxPlusOne(mucDanhGias, "maMuc"),
      danhGiaTT: maxPlusOne(danhGiaTapThes, "maDanhGia"),
      nhanXetCN: maxPlusOne(nhanXetCaNhans, "maNhanXet"),
      baoCaoCN: maxPlusOne(baoCaoCaNhans, "maBaoCaoCaNhan"),
      danhGiaCN: maxPlusOne(danhGiaCaNhans, "maDanhGiaCaNhan"),
      nhatKy: maxPlusOne(nhatKys, "maNhatKy"),
      saoLuu: maxPlusOne(lichSuSaoLuus, "maLan"),
      deXuat: maxPlusOne(deXuatRows, "MaDeXuat"),
      lichSuDeXuat: maxPlusOne(lichSuDeXuatRows, "MaLichSu"),
    },
    capBacs,
    chucVus,
    mucDanhGias,
    chucNangs,
    donVis,
    quanNhans,
    quaTrinhDonVis,
    taiKhoans,
    capQuyens,
    keHoachs,
    mauCongViecs,
    lichDinhKys,
    congViecs,
    phanCongDonVis,
    trienKhais,
    viecNhos,
    phanCongCaNhans,
    lichBans,
    hoSoDeXuats,
    lichSuDuyets,
    baoCaoTapThes,
    thamGiaThucTes,
    danhGiaTapThes,
    nhanXetCaNhans,
    baoCaoCaNhans,
    danhGiaCaNhans,
    nhatKys,
    lichSuSaoLuus,
    deXuatKienNghis: deXuatRows.map((r) => ({
      maDeXuat: Number(r.MaDeXuat),
      maDonViDeXuat: r.MaDonViDeXuat,
      maNguoiDeXuat: r.MaNguoiDeXuat,
      maDonViNhan: r.MaDonViNhan,
      noiDungDeXuat: r.NoiDungDeXuat,
      thoiDiemDeXuat: fmtIso(r.ThoiDiemDeXuat),
      trangThai: r.TrangThai,
      maNguoiXuLy: r.MaNguoiXuLy ?? null,
      thoiDiemXuLy: fmtIso(r.ThoiDiemXuLy),
      yKienXuLy: r.YKienXuLy || "",
    })),
    lichSuXuLyDeXuats: lichSuDeXuatRows.map((r) => ({
      maLichSu: Number(r.MaLichSu),
      maDeXuat: Number(r.MaDeXuat),
      soBuoc: r.SoBuoc,
      maDonViXuLy: r.MaDonViXuLy,
      maNguoiXuLy: r.MaNguoiXuLy,
      hanhDong: r.HanhDong,
      thoiDiem: fmtIso(r.ThoiDiem),
      yKien: r.YKien || "",
    })),
  };
}
