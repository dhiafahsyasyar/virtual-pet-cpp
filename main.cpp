#include <iostream>
#include <limits>
#include "pet.h"
#include "queue.h"

using namespace std;

// Input angka
int inputAngka() {
    int angka;

    while (!(cin >> angka)) {
        cout << "Input harus berupa angka. Coba lagi: ";

        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    return angka;
}

// Menambahkan Pet
void addPet(ListPet &L) {
    PetInfo data;

    cout << "\n===== TAMBAH PET =====\n";

    cout << "Masukkan ID Pet: ";
    data.id = inputAngka();

    if (findPet(L, data.id) != NULL) {
        cout << "\nID Pet sudah digunakan.\n";
        return;
    }

    cout << "Masukkan nama Pet: ";
    getline(cin, data.nama);

    cout << "Masukkan jenis Pet: ";
    getline(cin, data.jenis);

    data.hunger = 50;
    data.happiness = 50;
    data.energy = 50;

    PetNode *P = allocatePet(data);
    insertPet(L, P);

    cout << "\nPet berhasil ditambahkan!\n";
}

// Menambahkan aktivitas ke Queue
void addActivity(ListPet L, Queue &Q) {
    int id;
    int pilihan;
    string aktivitas;

    cout << "\n===== TAMBAH AKTIVITAS =====\n";

    if (L.first == NULL) {
        cout << "Belum ada Pet. Tambahkan Pet terlebih dahulu.\n";
        return;
    }

    showAllPets(L);

    cout << "\nMasukkan ID Pet: ";
    id = inputAngka();

    PetNode *P = findPet(L, id);

    if (P == NULL) {
        cout << "\nPet tidak ditemukan.\n";
        return;
    }

    cout << "\nPilih aktivitas:\n";
    cout << "1. Feed\n";
    cout << "2. Play\n";
    cout << "3. Sleep\n";
    cout << "Pilihan: ";

    pilihan = inputAngka();

    if (pilihan == 1) {
        aktivitas = "Feed";
    } else if (pilihan == 2) {
        aktivitas = "Play";
    } else if (pilihan == 3) {
        aktivitas = "Sleep";
    } else {
        cout << "\nPilihan aktivitas tidak valid.\n";
        return;
    }

    enqueue(Q, id, aktivitas);

    cout << "\nAktivitas berhasil masuk ke antrean!\n";
}

// Memproses aktivitas dari Queue
void processActivity(ListPet L, Queue &Q) {
    if (isEmpty(Q)) {
        cout << "\nTidak ada aktivitas yang dapat diproses.\n";
        return;
    }

    int id;
    string aktivitas;

    // Mengambil dan menghapus antrean paling depan (FIFO)
    dequeue(Q, id, aktivitas);

    // Validasi ulang idPet saat diproses
    PetNode *pet = findPet(L, id);

    if (pet == NULL) {
        cout << "\nPet tidak ditemukan. Aktivitas dibatalkan.\n";
        return;
    }

    cout << "\n===== MEMPROSES AKTIVITAS =====\n";

    cout << "Pet       : " << pet->info.nama << endl;
    cout << "Aktivitas : " << aktivitas << endl;

    updatePetStatus(pet, aktivitas);

    // Menambahkan aktivitas ke riwayat MLL
    insertActivityHistory(pet, aktivitas);

    cout << "\nStatus Pet berhasil diperbarui!\n";

    cout << "\nHunger    : " << pet->info.hunger;
    cout << "\nHappiness : " << pet->info.happiness;
    cout << "\nEnergy    : " << pet->info.energy << endl;
}

// Menghapus Pet
void removePet(ListPet &L, Queue &Q) {
    int id;

    if (L.first == NULL) {
        cout << "\nBelum ada Pet.\n";
        return;
    }

    showAllPets(L);

    cout << "\nMasukkan ID Pet yang ingin dihapus: ";
    id = inputAngka();

    if (findPet(L, id) == NULL) {
        cout << "\nPet tidak ditemukan.\n";
        return;
    }

    // Hapus antrean milik Pet tersebut
    removeActivitiesForPet(Q, id);

    // Hapus Pet beserta riwayatnya
    deletePet(L, id);

    cout << "\nPet berhasil dihapus beserta riwayat dan antreannya.\n";
}

// Menu utama
int main() {
    ListPet L;
    Queue Q;

    createList(L);
    createQueue(Q);

    int pilihan;

    do {
        cout << "\n================================\n";
        cout << "          VIRTUAL PET           \n";
        cout << "================================\n";

        cout << "1. Add Pet\n";
        cout << "2. View All Pets\n";
        cout << "3. Add Activity to Queue\n";
        cout << "4. View Activity Queue\n";
        cout << "5. Process Activity\n";
        cout << "6. View Pet Activity History\n";
        cout << "7. Delete Pet\n";
        cout << "8. Smart Pet Care\n";
        cout << "0. Exit\n";

        cout << "================================\n";
        cout << "Choose Menu: ";

        pilihan = inputAngka();

        if (pilihan == 1) {
            addPet(L);
        }

        else if (pilihan == 2) {
            showAllPets(L);
        }

        else if (pilihan == 3) {
            addActivity(L, Q);
        }

        else if (pilihan == 4) {
            printQueue(Q);
        }

        else if (pilihan == 5) {
            processActivity(L, Q);
        }

        else if (pilihan == 6) {
            int id;

            cout << "\nMasukkan ID Pet: ";
            id = inputAngka();

            PetNode *P = findPet(L, id);
            showPetHistory(P);
        }

        else if (pilihan == 7) {
            removePet(L, Q);
        }

        else if (pilihan == 8) {
            showSmartPetCare(L);
        }

        else if (pilihan == 0) {
            cout << "\nTerima kasih sudah bermain!\n";
        }

        else {
            cout << "\nPilihan tidak valid. Silakan coba lagi.\n";
        }

    } while (pilihan != 0);

    // Membersihkan sisa data sebelum program selesai
    clearQueue(Q);
    deleteAllPets(L);

    return 0;
}
