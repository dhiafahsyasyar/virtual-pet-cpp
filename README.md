# Virtual Pet Game

Virtual Pet Game adalah permainan simulasi hewan peliharaan berbasis konsol (CLI) dalam bahasa C++. Pemain merawat pet dengan aktivitas *feed*, *play*, dan *sleep*. Setiap aktivitas masuk antrean (FIFO), diproses satu per satu, mengubah kondisi pet, lalu dicatat ke riwayat pet.

**Repositori:** https://github.com/dhiafahsyasyar/virtual-pet-cpp

## Struktur Data

| Struktur | Berkas | Fungsi |
|---|---|---|
| Multi Linked List (nonlinier) | `pet.h`, `pet.cpp` | Parent `PetNode` (data pet) menunjuk ke child list `ActivityNode` (riwayat aktivitas) |
| Queue (linier, FIFO) | `queue.h`, `queue.cpp` | Antrean aktivitas yang menunggu diproses (`idPet` + aktivitas) |

Queue hanya menyimpan ID pet, sehingga saat aktivitas diproses pet dicari ulang dengan `findPet`. Saat pet dihapus, `removeActivitiesForPet` membuang aktivitasnya dari antrean.

## Mekanik

| Aktivitas | Hunger | Happiness | Energy |
|---|---|---|---|
| Feed | -25 | - | - |
| Play | - | +20 | -15 |
| Sleep | - | - | +30 |

Semua status dibatasi 0 sampai 100 oleh `clampStatus`. Pet baru dimulai dengan 50/50/50.

## Menu

1. Add Pet
2. View All Pets
3. Add Activity to Queue
4. View Activity Queue
5. Process Activity
6. View Pet Activity History
7. Delete Pet
8. Smart Pet Care (pet paling lapar, sedih, dan mengantuk dalam satu traversal)
0. Exit

## Kompilasi

```
g++ -std=c++11 -o VirtualPet main.cpp pet.cpp queue.cpp
```

## Struktur Direktori

```text
VirtualPet/
├── main.cpp    # Menu utama dan integrasi program
├── pet.h       # Tipe bentukan dan deklarasi Multi Linked List
├── pet.cpp     # Implementasi Multi Linked List, status pet, Smart Pet Care
├── queue.h     # Tipe bentukan dan deklarasi Queue
├── queue.cpp   # Implementasi Queue dan pembersihan antrean
└── README.md   # Dokumentasi proyek
```

## Anggota dan Kontribusi

| Anggota | NIM | Kontribusi |
|---|---|---|
| Dhiafah Syasya Fristi Ramadhani | 103052500036 | pet.h, pet.cpp (Multi Linked List, status pet, Smart Pet Care), README |
| Cherya Sefti Rizkyana | 103052500086 | queue.h, queue.cpp (Queue FIFO, removeActivitiesForPet, clearQueue) |
| Marsha Deviana Widodo | 103052500073 | main.cpp (menu, validasi input, integrasi), pengujian |
