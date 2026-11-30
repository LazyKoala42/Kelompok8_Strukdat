# 🚀 To The Moon — Kamus Kripto, Saham & Finansial (Kelompok 8)

Aplikasi desktop **Kamus Gimmick Dwibahasa (Kripto/EN ⇄ Indonesia)** menggunakan bahasa **C++17**, **SDL2**, dan **Dear ImGui** untuk memenuhi **Tugas Besar Praktikum Struktur Data**.

## 👥 Anggota Kelompok 8
| No | Nama Lengkap | NIM |
| :---: | :--- | :---: |
| 1 | Trio Fitrada | `11251002` |
| 2 | Christian Ricardo | `11251020` |
| 3 | Jerypa Raya | `11251032` |
| 4 | Ahmad Nur Farizi | `11251048` |
| 5 | Felix Christian Wijaya | `11251072` |

---

## 🧠 Struktur Data & Arsitektur
- **Custom Hash Map (`include/HashMap.hpp`)**: Dibangun dari nol tanpa `std::unordered_map` / `std::map`.
  - **Fungsi Hash**: FNV-1a 64-bit pada key yang dinormalisasi huruf kecil (*case-insensitive*).
  - **Collision Handling**: *Separate Chaining* menggunakan *Custom Linked List* (`HashNode* next`).
  - **Dynamic Rehashing**: Otomatis menggandakan kapasitas tabel ke bilangan prima berikutnya saat *load factor* $\alpha > 0.75$.
  - **Manajemen Memori**: Destruktor membersihkan seluruh `HashNode` dan array `buckets` (`delete` / `delete[]`).
- **Polimorfisme OOP (`include/EasterEgg.hpp` & `include/CryptoEasterEggs.hpp`)**:
  - Interface abstrak `EasterEgg` diimplementasikan menjadi 5 class visual interaktif:
    1. `RocketMoonEgg` — Animasi roket meluncur ke bulan + langit berbintang.
    2. `MoneyRainEgg` — Animasi hujan koin emas & uang kertas + efek suara *Ka-ching!*.
    3. `CrashChartEgg` — Grafik *candlestick* merah terjun bebas saat aset anjlok.
    4. `MarginAlarmEgg` — Terminal peringatan volatilitas + meteran *Fear & Greed*.
    5. `WhaleRadarEgg` — Radar sonar laut pelacak transaksi paus (*Whale Alert*).
- **Fitur Bonus**:
  - **Autocomplete** saran kata real-time saat mengetik.
  - **Hash Map Bucket Visualizer** pada tab kedua untuk memantau kapasitas prima, jumlah collision, rehash count, load factor, dan isi linked list tiap bucket secara langsung.
  - **Form Tambah Istilah Baru** saat runtime untuk mendemonstrasikan *Dynamic Rehashing* langsung di depan asisten.

---

## 🔑 Cheat Sheet Kata Kunci & Gimmick

| Kata Kunci (Kripto/EN) | Terjemahan Indonesia | Efek Easter Egg |
| :--- | :--- | :--- |
| `To The Moon` / `All-Time High` / `Halving` / `Terbang Tinggi` | Harga Naik Meroket Tajam, dll. | **RocketMoonEgg** (Roket ke bulan) |
| `Diamond Hands` / `Airdrop` / `Blue Chip` / `Dividen` / `Cuan` | Mental Baja Tahan Aset, dll. | **MoneyRainEgg** (Hujan uang + Ka-ching!) |
| `Cut Loss` / `Nyangkut` / `Liquidated` / `Pump and Dump` / `Bagholder` / `Anjlok` | Jual Rugi Batasi Kerugian, dll. | **CrashChartEgg** (Grafik candlestick crash) |
| `Paper Hands` / `Serok Bawah` / `Scalping` / `Stop Loss` | Panik Jual Saat Harga Turun, dll. | **MarginAlarmEgg** (Alarm & Fear/Greed meter) |
| `Whale` / `Gas Fee` / `Paus Pasar` / `Riset Mandiri` / `Cicil Rutin` | Pemodal Raksasa Penggerak Pasar, dll. | **WhaleRadarEgg** (Sonar radar paus) |

*(Pencarian bersifat **case-insensitive** dan mendukung mode dua arah **Kripto/EN ⇄ Indonesia**.)*

---

## 🛠️ Cara Kompilasi & Menjalankan

### 1. Windows (MSYS2 UCRT64)
Jalankan script `build.bat` atau perintah berikut:
```bat
build.bat
bin\kamus_app.exe
```

### 2. Linux / macOS (Makefile)
```bash
make
make run
```

### 3. CMake (Cross-Platform)
```bash
mkdir build && cd build
cmake ..
cmake --build .
./kamus_app   # atau kamus_app.exe di Windows
```
