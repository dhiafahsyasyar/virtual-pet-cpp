# Virtual Pet Game 
Virtual Pet Game merupakan permainan simulasi hewan peliharaan berbasis konsol (CLI) menggunakan bahasa C++. Pada permainan ini, pemain dapat memelihara pet dengan melakukan aktivitas seperti memberi makan (*feed*), bermain (*play*), dan tidur (*sleep*). Setiap aktivitas akan memengaruhi kondisi pet dan akan dicatat dalam riwayat aktivitasnya.

---

## Deskripsi & Implementasi Struktur Data

Aplikasi ini menggunakan dua struktur data utama yang saling terhubung:

### 1. Data Pet & Activity History — Menggunakan struktur data nonlinear *Multi Linked List* (`pet.h`, `pet.cpp`)

Yang digunakan untuk menyimpan data pet beserta riwayat aktivitas yang pernah dilakukan.

- **Data Pet:** ID, nama, jenis pet, hunger, happiness, dan energy.
- **Data Activity:** Menyimpan riwayat aktivitas yang dilakukan oleh pet.
- **Operasi:** Menambah pet, menampilkan pet, mencari pet, menghapus pet, dan menampilkan riwayat aktivitas.
- Setiap pet memiliki linked list tersendiri untuk menyimpan riwayat aktivitasnya.

### 2. Activity Queue — Menggunakan struktur data linear *Queue* (`queue.h`, `queue.cpp`)

Yang digunakan untuk mengelola antrean aktivitas pet yang akan diproses nantinya. Kami menggunakan prinsip *First In, First Out* (FIFO).

- **Data Queue:** ID pet dan jenis aktivitas.
- **Operasi:** Menambahkan aktivitas ke antrean (*enqueue*), menampilkan antrean, dan memproses aktivitas (*dequeue*).
- Aktivitas yang dimasukkan lebih dahulu akan diproses lebih dahulu, kemudian kondisi pet akan diperbarui dan aktivitasnya disimpan ke dalam riwayat.

---

## Mekanik Game

Game ini mengadaptasi mekanik perawatan hewan peliharaan dari game virtual pet seperti Pou.

- **Feed:** Mengurangi hunger pet.
- **Play:** Menambah happiness dan mengurangi energy.
- **Sleep:** Menambah energy.
- Kondisi pet akan berubah sesuai aktivitas yang dilakukan.

---

## Struktur Direktori Proyek

```text
VirtualPet/
├── main.cpp       # Menu utama dan integrasi program
├── pet.h         # Deklarasi struktur data pet dan activity history
├── pet.cpp       # Implementasi Multi Linked List dan pengelolaan pet
├── queue.h      # Deklarasi struktur data Queue aktivitas
├── queue.cpp    # Implementasi Queue dan pengelolaan antrean aktivitas
└── README.md    # Dokumentasi proyek
```

---

## Anggota Kelompok
1. dhiafah syasya 103052500036
2. cherya sefti rizkyana 103052500086
3. marsha deviana widodo 103052500073
