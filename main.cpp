#include <iostream>
#include <limits>
#include <string>
#include <cstdlib>
#include <ctime>
#include "pet.h"
#include "queue.h"

using namespace std;

int inputAngka() {
    int angka;
    while (!(cin >> angka)) {
        cout << "  Input harus berupa angka. Coba lagi: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return angka;
}

void printLogo() {
    cout << "\n";
    cout << "       /\\_/\\\\       _   _ _____ ____  _____ ____  \n";
    cout << "      ( o.o )      | | | | ____|  _ \\| ____|_   _| \n";
    cout << "       > ^ <       | |_| |  _| | |_) |  _|   | |   \n";
    cout << "      /| <3 |\\      |  _  | |___|  _ <| |___  | |   \n";
    cout << "     (_|___|_)     |_| |_|_____|_| \\_\\_____| |_|   \n";
    cout << "          ~ ~ ~  TAKE CARE, SHARE THE LOVE  ~ ~ ~\n";
    cout << "             ~<3~<3~ VIRTUAL PET ~<3~<3~\n\n";
}

void printSection(const string &judul) {
    cout << "\n  ~<3~<3~ " << judul << " ~<3~<3~\n";
}

void addPet(ListPet &L) {
    int jumlah;
    printSection("TAMBAH SAHABAT BARU");
    cout << "  Mau menambahkan berapa Pet? ";
    jumlah = inputAngka();

    if (jumlah <= 0) {
        cout << "  Jumlah Pet harus lebih dari 0.\n";
        return;
    }

    for (int i = 1; i <= jumlah; i++) {
        bool berhasil = false;
        while (!berhasil) {
            PetInfo data;
            cout << "\n  --- Data Pet " << i << " dari " << jumlah << " ---\n";
            cout << "  Masukkan ID Pet (angka positif): ";
            data.id = inputAngka();

            if (data.id <= 0) {
                cout << "  ID harus lebih besar dari 0. Ulangi data Pet ini.\n";
                continue;
            }
            if (findPet(L, data.id) != NULL) {
                cout << "  ID sudah digunakan. Gunakan ID lain.\n";
                continue;
            }

            cout << "  Masukkan nama Pet : ";
            getline(cin, data.nama);
            if (data.nama.empty()) {
                cout << "  Nama tidak boleh kosong. Ulangi data Pet ini.\n";
                continue;
            }

            cout << "  Masukkan jenis Pet: ";
            getline(cin, data.jenis);
            if (data.jenis.empty()) {
                cout << "  Jenis tidak boleh kosong. Ulangi data Pet ini.\n";
                continue;
            }

            // Status awal dibuat acak agar setiap Pet memiliki kondisi berbeda.
            data.hunger = rand() % 81 + 20;
            data.happiness = rand() % 81 + 20;
            data.energy = rand() % 81 + 20;

            insertPet(L, allocatePet(data));
            cout << "  <3 " << data.nama << " berhasil bergabung!\n";
            berhasil = true;
        }
    }
    cout << "\n  Selesai! " << jumlah << " Pet berhasil ditambahkan. <3\n";
}

void addActivity(ListPet L, Queue &Q) {
    if (L.first == NULL) {
        cout << "\n  Tambahkan Pet terlebih dahulu.\n";
        return;
    }

    int id, pilihan;
    string aktivitas;
    showAllPets(L);
    cout << "\n  Masukkan ID Pet: ";
    id = inputAngka();

    PetNode *P = findPet(L, id);
    if (P == NULL) {
        cout << "  Pet tidak ditemukan.\n";
        return;
    }

    printSection("PILIH AKTIVITAS");
    cout << "  1. Feed  - Beri makan\n";
    cout << "  2. Play  - Ajak bermain\n";
    cout << "  3. Sleep - Ajak tidur\n";
    cout << "  Pilihan: ";
    pilihan = inputAngka();

    if (pilihan == 1) aktivitas = "Feed";
    else if (pilihan == 2) aktivitas = "Play";
    else if (pilihan == 3) aktivitas = "Sleep";
    else {
        cout << "  Pilihan aktivitas tidak valid.\n";
        return;
    }

    enqueue(Q, id, aktivitas);
    cout << "  <3 " << aktivitas << " untuk " << P->info.nama
         << " masuk ke antrean!\n";
}

void processActivity(ListPet L, Queue &Q) {
    if (isEmpty(Q)) {
        cout << "\n  Antrean aktivitas kosong.\n";
        return;
    }

    int idPet;
    string aktivitas;
    dequeue(Q, idPet, aktivitas);
    PetNode *P = findPet(L, idPet);

    if (P == NULL) {
        cout << "  Pet tidak ditemukan. Aktivitas dilewati.\n";
        return;
    }

    printSection("MEMPROSES AKTIVITAS");
    cout << "  " << aktivitas << " untuk " << P->info.nama << "...\n";
    updatePetStatus(P, aktivitas);
    insertActivityHistory(P, aktivitas);

    cout << "\n  ~ Status terbaru " << P->info.nama << " ~\n";
    cout << "  Hunger    : " << P->info.hunger << "/100\n";
    cout << "  Happiness : " << P->info.happiness << "/100\n";
    cout << "  Energy    : " << P->info.energy << "/100\n";
    cout << "  Aktivitas selesai dan masuk ke riwayat. <3\n";
}

void manageActivity(ListPet L, Queue &Q) {
    int pilihan;
    do {
        printSection("MANAGE ACTIVITY");
        cout << "  1. Add Activity to Queue\n";
        cout << "  2. View Activity Queue\n";
        cout << "  3. Process Activity\n";
        cout << "  0. Back to Main Menu\n";
        cout << "  ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n";
        cout << "  Choose: ";
        pilihan = inputAngka();

        if (pilihan == 1) addActivity(L, Q);
        else if (pilihan == 2) printQueue(Q);
        else if (pilihan == 3) processActivity(L, Q);
        else if (pilihan != 0) cout << "  Pilihan tidak valid.\n";
    } while (pilihan != 0);
}

void viewPetHistory(ListPet L) {
    if (L.first == NULL) {
        cout << "\n  Belum ada Pet.\n";
        return;
    }
    int id;
    showAllPets(L);
    cout << "\n  Masukkan ID Pet untuk melihat riwayat: ";
    id = inputAngka();
    showPetHistory(findPet(L, id));
}

void smartPetCare(ListPet L, Queue &Q) {
    if (L.first == NULL) {
        cout << "\n  Belum ada Pet. Tambahkan Pet terlebih dahulu.\n";
        return;
    }

    int pilihan, keputusan, id;
    string aktivitas;
    PetNode *recommended = NULL;
    PetNode *selected = NULL;

    printSection("SMART PET CARE");
    cout << "  1. Feed the Hungriest Pet\n";
    cout << "  2. Play with the Saddest Pet\n";
    cout << "  3. Sleep for the Tiredest Pet\n";
    cout << "  0. Back\n";
    cout << "  Choose: ";
    pilihan = inputAngka();

    if (pilihan == 1) {
        recommended = findMostHungryPet(L);
        aktivitas = "Feed";
        cout << "\n  [REKOMENDASI] Pet paling lapar: " << recommended->info.nama
             << " (Hunger: " << recommended->info.hunger << "/100)\n";
    } else if (pilihan == 2) {
        recommended = findSaddestPet(L);
        aktivitas = "Play";
        cout << "\n  [REKOMENDASI] Pet paling sedih: " << recommended->info.nama
             << " (Happiness: " << recommended->info.happiness << "/100)\n";
    } else if (pilihan == 3) {
        recommended = findSleepiestPet(L);
        aktivitas = "Sleep";
        cout << "\n  [REKOMENDASI] Pet paling lelah: " << recommended->info.nama
             << " (Energy: " << recommended->info.energy << "/100)\n";
    } else if (pilihan == 0) return;
    else {
        cout << "  Pilihan tidak valid.\n";
        return;
    }

    cout << "\n  1. Use Recommendation\n";
    cout << "  2. Choose Another Pet\n";
    cout << "  0. Cancel\n";
    cout << "  Choose: ";
    keputusan = inputAngka();

    if (keputusan == 1) selected = recommended;
    else if (keputusan == 2) {
        showAllPets(L);
        cout << "\n  Masukkan ID Pet pilihan: ";
        id = inputAngka();
        selected = findPet(L, id);
        if (selected == NULL) {
            cout << "  Pet tidak ditemukan. Aktivitas dibatalkan.\n";
            return;
        }
    } else {
        cout << "  Aktivitas dibatalkan.\n";
        return;
    }

    enqueue(Q, selected->info.id, aktivitas);
    cout << "\n  <3 " << aktivitas << " untuk " << selected->info.nama
         << " berhasil ditambahkan ke Queue!\n";
}

int main() {
    ListPet L;
    Queue Q;
    createList(L);
    createQueue(Q);
    srand(static_cast<unsigned int>(time(NULL)));

    int pilihan;
    do {
        printLogo();
        cout << "       . . . . . MAIN MENU . . . . .\n";
        cout << "       1. Add Pet\n";
        cout << "       2. View All Pets\n";
        cout << "       3. Manage Activity\n";
        cout << "       4. View Pet Activity History\n";
        cout << "       5. Smart Pet Care\n";
        cout << "       0. Exit\n";
        cout << "       ~<3~<3~<3~<3~<3~<3~<3~<3~\n";
        cout << "       Choose: ";
        pilihan = inputAngka();

        if (pilihan == 1) addPet(L);
        else if (pilihan == 2) showAllPets(L);
        else if (pilihan == 3) manageActivity(L, Q);
        else if (pilihan == 4) viewPetHistory(L);
        else if (pilihan == 5) smartPetCare(L, Q);
        else if (pilihan == 0) {
            cout << "\n       <3 Thank you for taking care of your pets! <3\n";
            cout << "       ~~~~~~~~~ SEE YOU AGAIN ~~~~~~~~~\n";
        } else {
            cout << "\n  Pilihan tidak valid. Silakan coba lagi.\n";
        }
    } while (pilihan != 0);

    clearQueue(Q);
    deleteAllPets(L);
    return 0;
}
