BasElearn - Electronics Learning System
=======================================

FITUR UTAMA
1. Linear Search: mencari modul berdasarkan nama komponen.
2. Bubble Sort: mengurutkan daftar modul berdasarkan abjad A-Z.
3. Membuka halaman modul dan referensi YouTube di browser.

DAFTAR MODUL
Resistor, Kapasitor, Induktor, Dioda, Transistor, LED, dan IC.

CARA MENJALANKAN DI WINDOWS
1. Ekstrak folder BasElearn.
2. Buka terminal/Command Prompt di dalam folder BasElearn.
3. Compile dengan perintah:
   gcc main.c -o BasElearn.exe
4. Jalankan:
   .\BasElearn.exe

Pastikan folder 'modul' berada satu folder dengan main.c dan program dijalankan
dari folder utama BasElearn agar halaman HTML dapat ditemukan.

CONTOH PENCARIAN
Pilih menu 1, lalu ketik: Transistor
Program memeriksa nama modul satu per satu menggunakan Linear Search.

CONTOH PENGURUTAN
Pilih menu 2. Program mengurutkan nama modul A-Z menggunakan Bubble Sort.
