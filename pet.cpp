#include "pet.h"
#include <iostream>
using namespace std;

// Membuat list kosong
void createList(ListPet &L) {
    L.first = NULL;
}

// Membuat node Pet
PetNode* allocatePet(PetInfo data) {
    PetNode *P = new PetNode;

    P->info = data;
    P->firstActivity = NULL;
    P->next = NULL;

    return P;
}

// Membuat node aktivitas
ActivityNode* allocateActivity(ActivityInfo data) {
    ActivityNode *P = new ActivityNode;

    P->info = data;
    P->next = NULL;

    return P;
}

// Menambahkan Pet ke MLL
void insertPet(ListPet &L, PetNode *P) {
    if (L.first == NULL) {
        L.first = P;
    } else {
        PetNode *Q = L.first;

        while (Q->next != NULL) {
            Q = Q->next;
        }

        Q->next = P;
    }
}

// Mencari Pet berdasarkan ID
PetNode* findPet(ListPet L, int id) {
    PetNode *P = L.first;

    while (P != NULL) {
        if (P->info.id == id) {
            return P;
        }

        P = P->next;
    }

    return NULL;
}

// Menambahkan riwayat aktivitas ke child list
void insertActivityHistory(PetNode *P, string aktivitas) {
    if (P == NULL) {
        return;
    }

    ActivityInfo data;
    data.aktivitas = aktivitas;

    ActivityNode *Q = allocateActivity(data);

    if (P->firstActivity == NULL) {
        P->firstActivity = Q;
    } else {
        ActivityNode *R = P->firstActivity;

        while (R->next != NULL) {
            R = R->next;
        }

        R->next = Q;
    }
}

// Memperbarui status Pet
void updatePetStatus(PetNode *P, string aktivitas) {
    if (P == NULL) {
        return;
    }

    if (aktivitas == "Feed") {
        P->info.hunger -= 25;

        if (P->info.hunger < 0) {
            P->info.hunger = 0;
        }

        cout << P->info.nama << " sudah diberi makan!\n";
    }

    else if (aktivitas == "Play") {
        P->info.happiness += 20;
        P->info.energy -= 15;

        if (P->info.happiness > 100) {
            P->info.happiness = 100;
        }

        if (P->info.energy < 0) {
            P->info.energy = 0;
        }

        cout << P->info.nama << " sudah bermain!\n";
    }

    else if (aktivitas == "Sleep") {
        P->info.energy += 30;

        if (P->info.energy > 100) {
            P->info.energy = 100;
        }

        cout << P->info.nama << " sudah tidur!\n";
    }
}

// Menampilkan seluruh Pet
void showAllPets(ListPet L) {
    PetNode *P = L.first;

    if (P == NULL) {
        cout << "\nBelum ada Pet.\n";
        return;
    }

    cout << "\n========== DAFTAR PET ==========\n";

    while (P != NULL) {
        cout << "\nID        : " << P->info.id;
        cout << "\nNama      : " << P->info.nama;
        cout << "\nJenis     : " << P->info.jenis;
        cout << "\nHunger    : " << P->info.hunger;
        cout << "\nHappiness : " << P->info.happiness;
        cout << "\nEnergy    : " << P->info.energy;
        cout << "\n-------------------------------\n";

        P = P->next;
    }
}

// Menampilkan riwayat aktivitas Pet
void showPetHistory(PetNode *P) {
    if (P == NULL) {
        cout << "\nPet tidak ditemukan.\n";
        return;
    }

    ActivityNode *Q = P->firstActivity;

    cout << "\n===== RIWAYAT AKTIVITAS =====\n";
    cout << "Nama Pet: " << P->info.nama << endl;

    if (Q == NULL) {
        cout << "Belum ada riwayat aktivitas.\n";
        return;
    }

    int nomor = 1;

    while (Q != NULL) {
        cout << nomor << ". " << Q->info.aktivitas << endl;

        Q = Q->next;
        nomor++;
    }
}

// Menghapus Pet dari MLL
void deletePet(ListPet &L, int id) {
    PetNode *P = L.first;
    PetNode *prev = NULL;

    while (P != NULL && P->info.id != id) {
        prev = P;
        P = P->next;
    }

    if (P == NULL) {
        cout << "\nPet tidak ditemukan.\n";
        return;
    }

    if (prev == NULL) {
        L.first = P->next;
    } else {
        prev->next = P->next;
    }

    // Menghapus seluruh child activity
    ActivityNode *Q = P->firstActivity;

    while (Q != NULL) {
        ActivityNode *temp = Q;
        Q = Q->next;
        delete temp;
    }

    delete P;

    cout << "\nPet berhasil dihapus.\n";
}
