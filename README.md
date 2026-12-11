**PROJECT BIG CHALLENGE – KELOMPOK 10**

Deskripsi Program
Program ini merupakan aplikasi pengolah teks berbasis bahasa C yang digunakan untuk membaca file teks, membersihkan data, menghitung frekuensi kata, mengelompokkan kata berdasarkan abjad, serta mengurutkan dan mencari kata.

Program juga menyediakan fitur penyimpanan dan pembacaan data menggunakan file biner (`.bin`).

 Fitur Program
1. Membaca data dari file teks.
2. Membersihkan teks dari karakter yang tidak diperlukan.
3. Mengubah seluruh kata menjadi huruf kecil.
4. Mengabaikan kata yang memiliki panjang kurang dari 4 karakter.
5. Mengelompokkan kata berdasarkan abjad A-Z.
6. Mengurutkan kata berdasarkan frekuensi.
7. Menyimpan data ke dalam file biner.
8. Membaca kembali data dari file biner.
9. Menampilkan N kata pertama dari setiap abjad.
10. Mencari kata beserta frekuensi dan peringkatnya.

 Struktur File

```text
Project/
│
├── main.c
├── parser.c
├── parser.h
├── cleaner.c
├── cleaner.h
├── sorting.c
├── sorting.h
├── wordlist.h
├── binwrite.c
├── binwrite.h
├── binread.c
├── binread.h
├── display.c
├── display.h
└── Data-25K.txt
```

 1. Kompilasi dan Menjalankan Program di Windows

A. Persiapan
Pastikan sudah menginstal:
- Visual Studio Code.
- GCC Compiler melalui MSYS2 (MinGW-w64 UCRT64).
- Ekstensi C/C++ pada VS Code.

Pastikan GCC sudah dapat digunakan melalui terminal dengan perintah:

```bash
gcc --version
```

 B. Membuka Terminal
1. Buka folder project melalui VS Code.
2. Pilih "menu Terminal".
3. Klik "New Terminal".
4. Pastikan terminal berada di direktori folder project.

 C. Kompilasi Program

Jalankan perintah berikut pada terminal:

```bash
gcc main.c parser.c cleaner.c sorting.c binwrite.c binread.c display.c -o program.exe
```

Perintah tersebut digunakan untuk menggabungkan seluruh file sumber C menjadi satu program executable Windows.

 D. Menjalankan Program

Setelah proses kompilasi berhasil, jalankan:

```bash
.\program.exe
```

Masukkan nama file teks ketika diminta, misalnya:

```text
Data-25K.txt
```

 2. Kompilasi dan Menjalankan Program di Linux

 A. Persiapan

Pastikan GCC sudah terinstal.

Untuk Ubuntu atau Debian, gunakan perintah:

```bash
sudo apt update
sudo apt install build-essential
```

Periksa instalasi GCC:

```bash
gcc --version
```

 B. Membuka Terminal

Buka terminal Linux, kemudian masuk ke direktori project menggunakan:

```bash
cd nama_folder_project
```

 C. Kompilasi Program

Jalankan perintah:

```bash
gcc main.c parser.c cleaner.c sorting.c binwrite.c binread.c display.c -o program
```
 D. Menjalankan Program

Gunakan perintah:

```bash
./program
```

Masukkan nama file teks ketika program meminta input.

 3. Penggunaan Program

Setelah program berhasil dijalankan, pengguna akan diminta memasukkan nama file teks yang akan diproses.

Selanjutnya, program akan menampilkan menu utama:

```text
================ MENU UTAMA ================
1. Simpan ke File Binari
2. Tampilkan N Kata Pertama Tiap Abjad
3. Cari Kata (Frekuensi & Peringkat)
4. Keluar
============================================
```

Keterangan menu:

- Menu 1: Menyimpan seluruh data kata ke dalam file biner.
- Menu 2: Menampilkan sejumlah kata pertama pada setiap kelompok abjad sesuai jumlah yang dimasukkan pengguna (1–20).
- Menu 3: Mencari kata dan menampilkan frekuensi serta peringkatnya.
- Menu 4: Mengakhiri program.

 4. Catatan Penting

1. Seluruh file `.c` dan `.h` harus berada dalam direktori project yang sesuai.
2. File teks input harus tersedia dan dapat diakses oleh program.
3. Nama file input dimasukkan sesuai nama file beserta ekstensinya.
4. Kompilasi harus dilakukan dengan menyertakan seluruh file sumber yang dibutuhkan.
5. File biner digunakan untuk menyimpan dan membaca kembali data yang telah diproses.

 5. Troubleshooting

Jika muncul error `gcc is not recognized`:

Pastikan GCC sudah terinstal dan direktori compiler sudah ditambahkan ke PATH Windows.

Jika muncul error `No such file or directory`:

Pastikan terminal berada pada direktori project dan nama file sudah benar.

Jika muncul error `undefined reference`:

Pastikan seluruh file `.c` yang dibutuhkan sudah disertakan dalam perintah kompilasi.

Jika file input tidak ditemukan:

Pastikan file teks berada pada direktori kerja program atau masukkan path file yang benar.

---

Project Big Challenge – Pemrograman Kelompok 10
