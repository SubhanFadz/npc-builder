# Living World — Procedural NPC Builder

![Profil anatomi NPC](docs/references/npc_anatomy_v021_profiles.png)

Living World NPC Builder adalah generator karakter manusia pixel art berbasis C++20 dengan studio preview Godot 4. Karakter dibuat secara prosedural dan deterministik dari seed. Proyek ini merupakan fondasi untuk world simulation bertema medieval yang direncanakan memiliki berbagai ras, peradaban, politik, dan sejarah.

Saat ini proyek berfokus pada **generator dan tampilan NPC manusia**. Simulasi populasi, keluarga, kerajaan, politik, bahasa, dan sejarah masih merupakan visi pengembangan.

## Status saat ini

Branch `0.4.1` mencakup generator anatomi, wajah dan rambut modular, equipment medieval, kingdom livery, serta pertumbuhan dan penuaan visual awal. Simulasi dunia masih dalam pengembangan.

Fitur wajah dan rambut modular dari `v0.3.4.3` sudah digabungkan ke branch ini.

![Contoh warna kerajaan pada pakaian dan armor](docs/references/kingdom_livery.png)

## Fitur

- **Karakter prosedural** dengan seed, warna kulit dan rambut, anatomi, massa tubuh, otot, tinggi, postur, serta bentuk dada yang dapat diatur di preview.
- **Preset tubuh** Custom, Slim, Average, Heavy, dan Muscular, serta pilihan Male dan Female pada preview.
- **Animasi dan arah** Idle, Walk, Run, Attack, Fall, Swim, dengan tampilan depan, belakang, kanan, dan kiri.
- **Kondisi fisik** berupa luka dan amputasi bertingkat. Preview menyediakan kontrol amputasi lengan dan kaki kiri.
- **Profil karakter** yang memisahkan anatomi, tampilan, kondisi fisik, dan informasi generasi. Profil dapat divalidasi dan diserialisasi. C++ core menyediakan C API dan terhubung ke Godot melalui GDExtension.
- **Umur dan pertumbuhan visual awal** dengan slider usia 1–100, tahap balita hingga lansia, rambut beruban dan detail kerutan. Lihat [catatan penuaan](docs/update-feature/v0.4.1/README.md) untuk batasan dan format profil.
- **Equipment medieval** dengan enam desain pada masing-masing slot shirt, pants, armor, dan boots. Setiap item digambar sebagai layer prosedural mengikuti karakter dan pose.
- **Kingdom livery** untuk mengatur warna kain, aksen, logam, pola, dan lambang pada shirt dan armor. Preview menyediakan empat palet contoh serta warna kustom.
- **Aset referensi** berupa katalog 24 item dan 96 PNG transparan, masing-masing item dalam empat arah.

### Equipment dan livery

Pilih tab **Equipment** di panel kanan untuk mengatur shirt, armor, dan **Kingdom livery**. Tab **Face & Hair** memuat kontrol wajah dan rambut. Pilih pants dan boots pada panel kontrol kiri. Pilihan **Original colors** memakai warna bawaan item, sedangkan pilihan kerajaan dan **Custom** memungkinkan warna dan lambang diubah.

PNG di [`godot/assets/equipment/`](godot/assets/equipment/) adalah gambar referensi item utuh saat dipakai oleh karakter default dalam pose idle. Preview menghasilkan layer sesuai karakter dan pose saat ini. Sistem inventory, item jatuh, durability, dan varian rusak belum diimplementasikan. Cakupan pakaian dan urutan gambar pada beberapa pose, terutama tampak samping dan animasi jatuh, masih perlu penyempurnaan.

Pilihan equipment dan livery saat ini hanya digunakan saat runtime dan **belum disimpan oleh serialisasi CharacterProfile** maupun diekspos melalui C API. Rincian API dan katalog tersedia di [catatan equipment](docs/update-feature/v0.3.4.2/README.md).

## Build dan jalankan

### Persyaratan

- Compiler yang mendukung C++20, misalnya GCC 13.
- CMake 3.20 atau lebih baru dan Git.
- Godot 4. Proyek sudah pernah dicoba dengan Godot 4.4.1 di WSL; konfigurasi proyek mencantumkan fitur 4.7.
- Submodule `godot-cpp` yang sudah diinisialisasi.

### Linux dan WSL

Dari root repositori, jalankan:

```bash
git submodule update --init --recursive
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j2
ctest --test-dir build --output-on-failure
```

Build pertama dapat memakan waktu karena `godot-cpp` mengompilasi banyak file. Hasil ekstensi Linux ditempatkan di `godot/bin/libnpc_builder_extension.so`.

Saat pertama kali menjalankan proyek, buka Godot Editor sekali agar proyek dan GDExtension terdeteksi. Ganti `godot` dengan path ke executable Godot jika belum ada di `PATH`.

```bash
godot --editor --path godot
```

Setelah editor selesai mengimpor proyek, jalankan preview:

```bash
godot --path godot
```

Jika menggunakan executable lokal yang sebelumnya diunduh ke `.tools`, perintahnya adalah:

```bash
./.tools/Godot_v4.4.1-stable_linux.x86_64 --path godot
```

Apabila kontrol tampil tetapi NPC tidak terlihat, pastikan ekstensi telah ter-build, buka proyek sekali melalui editor, lalu tutup dan jalankan ulang preview. Di WSL, tampilan grafis memerlukan dukungan aplikasi GUI Windows seperti WSLg.

### Windows

Inisialisasi submodule, lalu build menggunakan compiler Windows yang mendukung C++20:

```powershell
git submodule update --init --recursive
cmake -S . -B build
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
```

Buka folder `godot/` sebagai proyek di Godot dan jalankan scene utama. Godot Windows memerlukan ekstensi DLL yang dibangun untuk Windows. File `.so` hasil build Linux tidak dapat digunakan oleh executable Windows.

## Pengujian dan aset

CTest menjalankan sembilan target untuk generator, hasil acuan, C API, serialisasi, profil, geometri, transisi, dan equipment. Matriks hasil acuan saat ini berisi 7.884 kasus.

Untuk memeriksa integrasi Godot secara headless setelah build dan impor proyek:

```bash
godot --headless --path godot --script res://scripts/smoke_test_profile.gd
godot --headless --path godot --script res://scripts/smoke_test_equipment_assets.gd
godot --headless --path godot --script res://scripts/smoke_test_livery.gd
```

Tes profil sengaja mencoba profil tidak valid dan dapat mencetak pesan error penolakan yang diharapkan. Periksa hasil akhir dan exit code untuk menentukan apakah tes lulus.

Untuk membuat ulang 96 PNG referensi equipment:

```bash
godot --headless --path godot --script res://scripts/export_equipment_assets.gd
```

Perintah tersebut menimpa PNG referensi yang ada. Detail profil referensi dan identitas item tercatat di [katalog equipment](godot/assets/equipment/catalog.json).

## Struktur proyek

```text
core/              Generator C++, profil, geometri, serialisasi, dan C API
extension/         Adapter Godot GDExtension dan submodule godot-cpp
godot/scenes/      Scene preview
godot/scripts/    Kontrol preview, bridge, ekspor aset, dan smoke test
godot/assets/      Katalog dan sprite referensi equipment
tests/             Pengujian C++ dan matriks hasil acuan
docs/              Kebutuhan, audit, catatan fitur, dan referensi gambar
```

## Arah pengembangan

- Menyempurnakan wajah, rambut modular, anatomi, dan tampilan equipment di seluruh pose.
- Mengembangkan item sebagai objek yang dapat disimpan, dilepas, jatuh, dan mengalami kerusakan.
- Mengembangkan fondasi identitas dan hubungan NPC untuk keluarga, generasi, serta ras lain.
- Mengembangkan simulasi masyarakat, kerajaan, politik, bahasa, dan sejarah secara bertahap.

Detail arah pengembangan dapat berubah seiring pengujian dan keputusan desain.

## Lisensi

Bagian dari proyek **Living World Simulation Engine**.

### v0.3.4.3 — Wajah dan rambut modular

![Delapan potongan rambut dari empat arah](docs/references/npc_faces_v0343.png)

Tab **Face & Hair** di sisi kanan menampilkan potongan sprite yang sedang
dirender. Pilih rambut, poni, kumis atau janggut, bentuk dan jarak mata, hidung,
mulut, ekspresi, serta warna rambut, mata dan kulit. **Restore face from seed**
mengembalikan tampilan wajah awal tanpa mengganti anatomi atau perlengkapan.

Profil baru dari `generate_profile_from_seed` menggunakan `generator_version = 3`.
Profil versi 1 dan 2 serta `generate_from_seed` tetap memakai renderer lama.
Versi 3 memakai byte `appearance.hair_style` dengan rumus
`cut + 8 * fringe + 32 * beard`. C++ menyediakan `HairModules::pack` dan
`unpack`. Pilihan mengikuti urutan menu mulai dari nol. Poni tidak terlihat
pada kepala botak. Pembaca lama yang membatasi ID rambut sampai 3 perlu
diperbarui untuk membaca seluruh profil baru.

Jalankan `godot --headless --path godot --script res://scripts/smoke_test_face.gd`
untuk memeriksa kontrol, penyimpanan profil, dan pemulihan dari seed.

#### Preset Female

![Perbandingan delapan seed sebelum dan sesudah](docs/references/female_faces_v0343.png)

Baris pertama menampilkan wajah lama untuk seed 12345–12352. Empat baris
berikutnya menampilkan preset baru dari depan, belakang, kanan dan kiri.
Pilihan Female tetap aktif saat mengganti seed. Pengaturan wajah kedua preset
disimpan terpisah selama mengedit seed yang sama. Slider Chest Curve hanya
mengubah geometri.

Gunakan `generate_female_profile(seed, npc_id)` di C++ atau Godot untuk
menghasilkan profil versi generator 4. Versi ini memakai 12 potongan rambut
dengan rumus `cut + 12 * (fringe + 4 * beard)`. Berikan versi generator pada
`HairModules::pack` dan `unpack`. Generator memilih potongan 2–11 tanpa
kumis atau janggut secara otomatis. Semua pilihan tersedia di panel.

Profil versi generator 4 atau profil dengan override chest_curve bukan nol
disimpan dalam format 7 bersama umur dan chest_curve. Profil lama dengan format 5 serta kedua variasi format 6 tetap dapat dibaca. Pembaca lama perlu diperbarui untuk membaca format 7.
