import { initializeApp, getApps, getApp } from "firebase/app";
import { doc, getDoc, getFirestore, onSnapshot, writeBatch } from "firebase/firestore";
import { createInitialStore } from "../data/mockRepository.js";

const firebaseConfig = {
  apiKey: "AIzaSyC1XcDpFZEMys-g5JuXvDgXVRtGz2aDSOE",
  authDomain: "qlycongtac-d1-mta.firebaseapp.com",
  projectId: "qlycongtac-d1-mta",
  storageBucket: "qlycongtac-d1-mta.firebasestorage.app",
  messagingSenderId: "145995487068",
  appId: "1:145995487068:web:e2becd07a1ef6e84ef9399",
};

const app = getApps().length ? getApp() : initializeApp(firebaseConfig);
export const db = getFirestore(app);

const COLLECTION_NAME = "qlycongtac_db";
const SCHEMA_VERSION = 3;

export const TABLE_KEYS = [
  "capBacs",
  "chucVus",
  "chucNangs",
  "mucDanhGias",
  "donVis",
  "quanNhans",
  "quaTrinhDonVis",
  "taiKhoans",
  "capQuyens",
  "mauCongViecs",
  "lichDinhKys",
  "keHoachs",
  "trienKhais",
  "congViecs",
  "hoSoDeXuats",
  "lichSuDuyets",
  "phanCongDonVis",
  "viecNhos",
  "phanCongCaNhans",
  "lichBans",
  "baoCaoTapThes",
  "thamGiaThucTes",
  "nhanXetCaNhans",
  "danhGiaTapThes",
  "baoCaoCaNhans",
  "danhGiaCaNhans",
  "nhatKys",
  "lichSuSaoLuus",
  "deXuatKienNghis",
  "lichSuXuLyDeXuats",
];

function sanitizeForFirestore(val) {
  if (val === undefined) return null;
  if (val === null || typeof val !== "object") return val;
  if (Array.isArray(val)) return val.map(sanitizeForFirestore);
  const out = {};
  for (const [k, v] of Object.entries(val)) {
    out[k] = v === undefined ? null : sanitizeForFirestore(v);
  }
  return out;
}

export async function writeFullStoreToFirebase(store) {
  const now = new Date().toISOString();
  const batch = writeBatch(db);
  batch.set(doc(db, COLLECTION_NAME, "meta"), {
    seq: sanitizeForFirestore(store.seq),
    systemDate: store.systemDate || "2026-12-10",
    schemaVersion: SCHEMA_VERSION,
    updatedAt: now,
  });
  for (const key of TABLE_KEYS) {
    batch.set(doc(db, COLLECTION_NAME, key), {
      rows: sanitizeForFirestore(Array.isArray(store[key]) ? store[key] : []),
      updatedAt: now,
    });
  }
  await batch.commit();
}

export async function loadFirebaseStore(savedTkId = 1) {
  const metaSnap = await getDoc(doc(db, COLLECTION_NAME, "meta"));
  if (!metaSnap.exists()) {
    const seed = createInitialStore();
    await writeFullStoreToFirebase(seed);
    return { ...seed, currentTaiKhoanId: savedTkId || seed.currentTaiKhoanId };
  }

  const meta = metaSnap.data();
  const snaps = await Promise.all(
    TABLE_KEYS.map((key) => getDoc(doc(db, COLLECTION_NAME, key)))
  );

  const fallback = createInitialStore();
  const store = {
    systemDate: meta.systemDate || fallback.systemDate,
    currentTaiKhoanId: savedTkId || 1,
    seq: { ...fallback.seq, ...(meta.seq || {}) },
  };

  TABLE_KEYS.forEach((key, idx) => {
    const snap = snaps[idx];
    store[key] = snap.exists() && Array.isArray(snap.data()?.rows)
      ? snap.data().rows
      : fallback[key];
  });

  if ((meta.schemaVersion || 0) < SCHEMA_VERSION) {
    for (const tk of fallback.taiKhoans) {
      if (!store.taiKhoans.some((t) => t.tenDangNhap === tk.tenDangNhap)) {
        store.taiKhoans.push(tk);
      }
    }
    store.seq.taiKhoan = Math.max(store.seq.taiKhoan || 1, ...store.taiKhoans.map((t) => t.maTaiKhoan + 1));
    if (!store.deXuatKienNghis?.length) store.deXuatKienNghis = fallback.deXuatKienNghis;
    if (!store.lichSuXuLyDeXuats?.length) store.lichSuXuLyDeXuats = fallback.lichSuXuLyDeXuats;
    await writeFullStoreToFirebase(store);
  }

  if (!store.taiKhoans.some((t) => t.maTaiKhoan === store.currentTaiKhoanId)) {
    store.currentTaiKhoanId = store.taiKhoans[0]?.maTaiKhoan || 1;
  }
  return store;
}

export async function saveFirebaseStoreDiff(prevState, nextState) {
  const now = new Date().toISOString();
  const batch = writeBatch(db);
  let writes = 0;

  for (const key of TABLE_KEYS) {
    const prevRows = prevState?.[key];
    const nextRows = nextState?.[key];
    if (!prevState || prevRows !== nextRows) {
      if (!prevState || JSON.stringify(prevRows) !== JSON.stringify(nextRows)) {
        batch.set(doc(db, COLLECTION_NAME, key), {
          rows: sanitizeForFirestore(Array.isArray(nextRows) ? nextRows : []),
          updatedAt: now,
        });
        writes++;
      }
    }
  }

  const metaChanged =
    !prevState ||
    JSON.stringify(prevState.seq) !== JSON.stringify(nextState.seq) ||
    prevState.systemDate !== nextState.systemDate;

  if (writes > 0 || metaChanged) {
    batch.set(doc(db, COLLECTION_NAME, "meta"), {
      seq: sanitizeForFirestore(nextState.seq),
      systemDate: nextState.systemDate || "2026-12-10",
      schemaVersion: SCHEMA_VERSION,
      updatedAt: now,
    });
    writes++;
    await batch.commit();
    return now;
  }
  return null;
}

export function subscribeFirebaseMeta(onMetaChange) {
  return onSnapshot(
    doc(db, COLLECTION_NAME, "meta"),
    (snap) => {
      if (!snap.exists()) return;
      const data = snap.data();
      if (data?.updatedAt) {
        onMetaChange(data.updatedAt);
      }
    },
    (err) => {
      console.error("Firebase Firestore subscribe error:", err);
    }
  );
}
