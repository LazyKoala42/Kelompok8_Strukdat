# To The Moon - Kamus Kripto, Saham & Finansial (Kelompok 8)

Aplikasi desktop **Kamus Gimmick Dwibahasa (English <-> Indonesia)** bertema kripto, saham, dan keuangan,
dibangun dengan **C++17**, **SDL2**, dan **Dear ImGui** untuk Tugas Besar Praktikum Struktur Data.
Struktur data utama: **Custom Hash Map** buatan sendiri (tanpa `std::map` / `std::unordered_map`).

## Anggota Kelompok 8
| No | Nama Lengkap | NIM | Fokus |
| :---: | :--- | :---: | :--- |
| 1 | Trio Fitrada | `11251002` | Custom HashMap & Rehashing |
| 2 | Christian Ricardo | `11251020` | Polimorfisme Easter Egg |
| 3 | Jerypa Raya | `11251032` | Desain UI & Trading Theme |
| 4 | Ahmad Nur Farizi | `11251048` | Dataset Kamus & File I/O |
| 5 | Felix Christian Wijaya | `11251072` | Hash Visualizer & Unit Test |

---

## Struktur Folder
```
Kelompok8_Strukdat-main/
|-- assets/                 Gambar meme PNG (dimuat dengan stb_image)
|   |-- meme_pucuk.png
|   `-- meme_sideways.png
|-- data/
|   `-- kamus_crypto.txt    46 istilah (English | Indonesia | kategori | arti | contoh | gimmick)
|-- include/
|   |-- HashMap.hpp         Custom Hash Map: FNV-1a, separate chaining, rehash prima, remove
|   |-- Dictionary.hpp      Kamus dua arah (2 hash map yang dijaga konsisten)
|   |-- EasterEgg.hpp       Abstract class / interface gimmick
|   |-- CryptoEasterEggs.hpp 10 class gimmick (turunan EasterEgg)
|   |-- SoundFX.hpp         Efek suara sintetis via SDL_QueueAudio (tanpa file .wav)
|   `-- ThemeHelper.hpp     Tema warna trading terminal
|-- libs/                   Dear ImGui + stb_image (pustaka pihak ketiga)
|-- src/main.cpp            GUI, registry gimmick, pemuatan kamus
|-- tests/
|   |-- test_hashmap.cpp      Unit test hash map + validasi file kamus
|   `-- benchmark_hashmap.cpp Benchmark insert/search 100 - 50.000 data
|-- tools/cli_kamus.cpp     Kamus versi terminal (cari, autocomplete, tambah, hapus, statistik)
|-- build.bat / run.bat / test.bat / tools.bat   Script Windows (MSYS2 UCRT64)
|-- Makefile                Linux / macOS
`-- CMakeLists.txt          Cross-platform
```

---

## Struktur Data: Custom Hash Map (`include/HashMap.hpp`)
- **Node**: `HashNode { key, displayKey, translation, category, description, example, EasterEgg* gimmick, HashNode* next }`.
- **Fungsi hash**: FNV-1a 64-bit pada key yang sudah di-*lowercase* (pencarian *case-insensitive*),
  lalu `hash % capacity`.
- **Collision handling**: *Separate Chaining* dengan linked list buatan sendiri (node baru disisipkan di kepala chain).
- **Dynamic rehashing**: sebelum insert, jika `(count + 1) / capacity > 0.75`, kapasitas dinaikkan ke
  **bilangan prima berikutnya setelah 2x kapasitas** (11 -> 23 -> 47 -> 97), lalu semua node lama dipindah
  ke bucket barunya **tanpa alokasi ulang** (hanya pointer `next` yang disambung ulang).
- **Statistik**: `getMaxChainLength()` (rantai terpanjang), `getEmptyBucketCount()`, dan `getAllEntries()`
  untuk analisis distribusi hash (tampil di Visualizer GUI, CLI, dan benchmark).
- **Remove**: mencari node di chain, menyambungkan `prev->next` (atau kepala bucket) ke `node->next`, lalu `delete`.
- **Memori**: destruktor memanggil `clear()` (menghapus semua node) lalu `delete[] buckets`. Copy constructor
  dihapus untuk mencegah *double free*. Objek `EasterEgg` dimiliki terpisah oleh `GimmickRegistry` karena satu
  objek dipakai bersama oleh banyak kata dan kedua arah kamus.
- **Kamus dua arah** (`include/Dictionary.hpp`): `enToId` dan `idToEn`. Jika sebuah pasangan diubah lewat form,
  key lama di arah sebaliknya dihapus agar tidak ada data basi.

## Polimorfisme Easter Egg
`main.cpp` hanya memegang `EasterEgg*` dan memanggil fungsi virtual `onTrigger()`, `renderUI()`, `getName()`,
dan `getScreenShake()`, tanpa rantai `if-else` per jenis gimmick. Gimmick meme memakai **inheritance bertingkat**:
`EasterEgg` -> `MemeImageEgg` (memuat PNG) -> `TopBuyerMemeEgg` / `SidewaysMemeEgg` (override `drawOverlay()`).

| Tag data | Class | Jenis efek |
| :--- | :--- | :--- |
| `rocket` | `MoonshotRocketEgg` | Hitung mundur 3-2-1, roket meluncur ke bulan, suara peluncuran |
| `coin` | `CoinWalletEgg` | Koin jatuh masuk dompet, saldo bertambah, suara koin |
| `crash` | `SupportBreakdownEgg` | Candlestick menembus garis support + **guncangan layar** |
| `panic` | `PanicTerminalEgg` | Log terminal panik bergulir + jarum Fear & Greed |
| `whale` | `WhaleSonarEgg` | Radar sonar menandai beberapa WHALE + tekstur pixel-art SDL buatan sendiri |
| `diamond` | `DiamondHandsEgg` | Harga anjlok + godaan jual, berlian tetap digenggam, lalu harga pulih |
| `meme_pucuk` | `TopBuyerMemeEgg` | **Gambar PNG** "Top Buyer" + animasi panah, keringat, titik harga, persen rugi |
| `meme_sideways` | `SidewaysMemeEgg` | **Gambar PNG** "Sideways" + animasi Zzz, jarum jam, titik harga, hitungan hari |
| `scam` | `ScamShieldEgg` | Sirene + guncangan + checklist 2L interaktif + animasi skema piramida runtuh |
| `compound` | `CompoundGrowthEgg` | **Kalkulator interaktif** bunga majemuk + grafik batang |

---

## Cheat Sheet Kata Kunci
Pencarian bebas huruf besar/kecil. Kolom **English** dicari di mode *English -> Indonesia*,
kolom **Indonesia** dicari di mode *Indonesia -> English*. Gimmick muncul dari kedua arah.

| English | Indonesia | Gimmick |
| :--- | :--- | :--- |
| Moonshot | Lonjakan Ekstrem | rocket |
| All-Time High | Rekor Tertinggi | rocket |
| Halving | Pemangkasan Imbalan | rocket |
| Breakout | Tembus Resistance | rocket |
| Parabolic | Naik Vertikal | rocket |
| Profit | Cuan | coin |
| Dividend | Dividen | coin |
| Airdrop | Koin Gratis | coin |
| Passive Income | Pendapatan Pasif | coin |
| Staking | Penguncian Koin | coin |
| Cut Loss | Jual Rugi | crash |
| Bagholder | Nyangkut | crash |
| Liquidation | Likuidasi | crash |
| Pump and Dump | Goreng Saham | crash |
| Dump | Anjlok | crash |
| Flash Crash | Kejatuhan Kilat | crash |
| Delisting | Dihapus dari Bursa | crash |
| Paper Hands | Mental Kerupuk | panic |
| Panic Selling | Jual Panik | panic |
| Stop Loss | Batas Rugi | panic |
| Volatility | Volatilitas | panic |
| Leverage | Daya Ungkit | panic |
| Whale | Paus Pasar | whale |
| Market Maker | Bandar | whale |
| Gas Fee | Biaya Gas | whale |
| Cold Wallet | Dompet Dingin | whale |
| Blockchain | Rantai Blok | whale |
| Diamond Hands | Tangan Berlian | diamond |
| Buy the Dip | Serok Bawah | diamond |
| Long Term Investing | Investasi Jangka Panjang | diamond |
| Top Buyer | Beli di Pucuk | meme_pucuk |
| Overtrading | Kebanyakan Transaksi | meme_pucuk |
| Sideways | Harga Datar | meme_sideways |
| Consolidation | Konsolidasi | meme_sideways |
| Ponzi Scheme | Skema Ponzi | scam |
| Fake Investment | Investasi Bodong | scam |
| Phishing | Tautan Palsu | scam |
| Illegal Trading Bot | Robot Trading Ilegal | scam |
| Do Your Own Research | Riset Mandiri | scam |
| Compound Interest | Bunga Majemuk | compound |
| Dollar Cost Averaging | Cicil Rutin | compound |
| Emergency Fund | Dana Darurat | compound |
| Inflation | Inflasi | compound |
| Portfolio | Portofolio | - |
| Initial Public Offering | Penawaran Umum Perdana | - |
| Mutual Fund | Reksa Dana | - |

## Tab di GUI
1. **Kamus & Easter Egg**: cari dua arah, autocomplete, riwayat, tambah istilah, **hapus istilah** (2x klik untuk konfirmasi).
2. **Daftar Istilah**: tabel seluruh istilah dari `getAllEntries()` + filter + statistik kedua hash map; klik baris untuk membukanya.
3. **Hash Map Visualizer**: isi setiap bucket, load factor, collision, rehash, rantai terpanjang, bucket kosong.
4. **Benchmark O(1)**: jalankan benchmark Hash Map vs pencarian linear langsung dari GUI (tabel + grafik skala log).
5. **Tim Kelompok 8 & Panduan**.

## Fitur Bonus
- **Autocomplete** saran kata saat mengetik (awalan diprioritaskan, lalu substring).
- **Hash Map Visualizer**: jumlah elemen, kapasitas prima, collision, jumlah rehash, load factor, isi linked
  list setiap bucket, dan penguji indeks hash `FNV-1a(kata) % kapasitas`.
- **Benchmark** (`tests/benchmark_hashmap.cpp`): mengukur waktu insert & search untuk 100 s.d. 50.000 data;
  waktu per pencarian relatif konstan (bukti O(1) rata-rata).
- **Kamus versi CLI** (`tools/cli_kamus.cpp`): versi terminal untuk demo cari 2 arah, tambah, hapus, dan statistik.
- **Form tambah istilah** saat runtime untuk mendemokan dynamic rehashing di depan asisten.
- Tombol **`<->`** untuk menukar arah sekaligus mencari terjemahan hasil terakhir, serta saran otomatis
  "tukar arah" jika kata ternyata ada di arah sebaliknya.

---

## Cara Build & Menjalankan

### Windows (MSYS2 UCRT64) - disarankan
1. Install MSYS2 dari https://www.msys2.org (lokasi bebas, contoh `C:\msys64` atau `D:\msys2`).
2. Buka terminal **MSYS2 UCRT64**, jalankan:
   ```bash
   pacman -Syu
   pacman -S mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-SDL2
   ```
3. Buka folder proyek di VS Code (**File -> Open Folder**), buka terminal (**Ctrl + `**), lalu:
   ```powershell
   .\build.bat          # compile (lokasi MSYS2 dicari otomatis)
   .\bin\kamus_app.exe  # jalankan dari ROOT proyek agar data\ & assets\ terbaca
   .\test.bat           # unit test hash map (opsional)
   .\tools.bat          # compile benchmark + kamus CLI, lalu jalankan benchmark
   .\bin\cli_kamus.exe  # kamus versi terminal
   ```
   Warning `array subscript ... outside array bounds` dari `libs\imgui\imgui.cpp` aman diabaikan
   (berasal dari pustaka ImGui, bukan kode kelompok).
   Jika MSYS2 ada di lokasi tidak umum: `$env:MSYS_UCRT="F:\lokasi\msys64\ucrt64"; .\build.bat`

### Linux / macOS (Makefile)
```bash
sudo apt install g++ make libsdl2-dev    # atau: brew install sdl2
make          # build
make run      # jalankan
make test     # unit test
make benchmark  # benchmark hash map
make cli      # kamus versi terminal
```

### CMake (cross-platform)
```bash
mkdir build && cd build
cmake ..
cmake --build .
./kamus_app          # folder data/ & assets/ otomatis disalin ke folder build
ctest                # unit test
./benchmark_hashmap  # benchmark
./cli_kamus          # kamus versi terminal (jalankan dari root proyek)
```
