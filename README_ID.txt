DYNAMIC SNOW SA64 — PROYEK BUILD ARM64
====================================

Target build:
- GTA San Andreas Android 2.10 (64-bit)
- AML plugin
- arm64-v8a
- C++17
- Output: libDynamicSnowSA64.so

Isi proyek ini menggabungkan:
- Header game AML PSDK dari aml-psdk-main.zip
- Header dan implementasi dasar AML dari AndroidModLoader-main.zip
- Source penjadwal cuaca Dynamic Snow
- Android.mk / Application.mk
- GitHub Actions workflow untuk build cloud dengan Android NDK

BUILD CLOUD VIA GITHUB (bisa dibantu dari browser HP):
1. Buat repository GitHub baru milikmu.
2. Unggah isi folder proyek ini ke repository, pertahankan struktur folder.
3. Buka tab Actions pada repository.
4. Jalankan workflow "Build Dynamic Snow SA64" melalui Run workflow.
5. Jika sukses, unduh artifact "DynamicSnowSA64-arm64".
6. Di dalam artifact terdapat libDynamicSnowSA64.so.

CATATAN PENTING:
File .so hasil workflow hanya akan membuktikan source ini terkompilasi dan
tertaut untuk ARM64. Source saat ini masih prototipe penjadwal cuaca acak;
renderer partikel salju belum diimplementasikan. Karena itu file hasil build
belum boleh dianggap sebagai mod salju visual yang siap dipasang.
Uji di game dan validasi runtime masih diperlukan.
