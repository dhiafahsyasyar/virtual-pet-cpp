#include "pet.h"
#include <iostream>
using namespace std;

void createList(ListPet &L) {
    L.first = NULL;
}

PetNode* allocatePet(PetInfo data) {
    PetNode *P = new PetNode;
    P->info = data;
    P->firstActivity = NULL;
    P->next = NULL;
    return P;
}

ActivityNode* allocateActivity(ActivityInfo data) {
    ActivityNode *P = new ActivityNode;
    P->info = data;
    P->next = NULL;
    return P;
}

void insertPet(ListPet &L, PetNode *P) {
    if (L.first == NULL) {
        L.first = P;
        return;
    }

    PetNode *Q = L.first;
    while (Q->next != NULL) {
        Q = Q->next;
    }
    Q->next = P;
}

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

void insertActivityHistory(PetNode *P, const string &aktivitas) {
    if (P == NULL) return;

    ActivityInfo data;
    data.aktivitas = aktivitas;

    ActivityNode *N = allocateActivity(data);

    if (P->firstActivity == NULL) {
        P->firstActivity = N;
        return;
    }

    ActivityNode *Q = P->firstActivity;
    while (Q->next != NULL) {
        Q = Q->next;
    }
    Q->next = N;
}

int clampStatus(int nilai) {
    int hasil = nilai;
    if (hasil < 0) {
        hasil = 0;
    } else if (hasil > 100) {
        hasil = 100;
    }
    return hasil;
}

void updatePetStatus(PetNode *P, const string &aktivitas) {
    if (P == NULL) return;

    if (aktivitas == "Feed") {
        P->info.hunger = clampStatus(P->info.hunger - 25);
        cout << P->info.nama << " sudah diberi makan!\n";
    } else if (aktivitas == "Play") {
        P->info.happiness = clampStatus(P->info.happiness + 20);
        P->info.energy = clampStatus(P->info.energy - 15);
        cout << P->info.nama << " sudah bermain!\n";
    } else if (aktivitas == "Sleep") {
        P->info.energy = clampStatus(P->info.energy + 30);
        cout << P->info.nama << " sudah tidur!\n";
    }
}

void showAllPets(ListPet L) {
    PetNode *P = L.first;

    if (P == NULL) {
        cout << "\nBelum ada Pet yang terdaftar.\n";
        return;
    }

    cout << "\n============== DAFTAR PET ==============\n";
    while (P != NULL) {
        cout << "ID        : " << P->info.id << '\n';
        cout << "Nama      : " << P->info.nama << '\n';
        cout << "Jenis     : " << P->info.jenis << '\n';
        cout << "Hunger    : " << P->info.hunger << "/100\n";
        cout << "Happiness : " << P->info.happiness << "/100\n";
        cout << "Energy    : " << P->info.energy << "/100\n";
        cout << "----------------------------------------\n";
        P = P->next;
    }
}

void showPetHistory(PetNode *P) {
    if (P == NULL) {
        cout << "\nPet tidak ditemukan.\n";
        return;
    }

    cout << "\n======= RIWAYAT AKTIVITAS =======\n";
    cout << "Pet: " << P->info.nama << '\n';

    ActivityNode *Q = P->firstActivity;
    if (Q == NULL) {
        cout << "Belum ada aktivitas yang selesai dilakukan.\n";
        return;
    }

    int nomor = 1;
    while (Q != NULL) {
        cout << nomor << ". " << Q->info.aktivitas << '\n';
        Q = Q->next;
        nomor++;
    }
}

// Satu traversal untuk mencari pet paling lapar, paling sedih, dan paling mengantuk
void findCarePriority(ListPet L, PetNode *&hungry, PetNode *&saddest, PetNode *&sleepiest) {
    hungry = NULL;
    saddest = NULL;
    sleepiest = NULL;

    PetNode *P = L.first;
    while (P != NULL) {
        if (hungry == NULL || P->info.hunger > hungry->info.hunger) {
            hungry = P;
        }
        if (saddest == NULL || P->info.happiness < saddest->info.happiness) {
            saddest = P;
        }
        if (sleepiest == NULL || P->info.energy < sleepiest->info.energy) {
            sleepiest = P;
        }
        P = P->next;
    }
}

void showSmartPetCare(ListPet L) {
    PetNode *hungry;
    PetNode *saddest;
    PetNode *sleepiest;

    findCarePriority(L, hungry, saddest, sleepiest);

    if (hungry == NULL) {
        cout << "\nBelum ada Pet yang terdaftar.\n";
        return;
    }

    cout << "\n======= SMART PET CARE =======\n";
    cout << "Paling lapar     : " << hungry->info.nama
         << " (Hunger " << hungry->info.hunger << ") -> saran: Feed\n";
    cout << "Paling sedih     : " << saddest->info.nama
         << " (Happiness " << saddest->info.happiness << ") -> saran: Play\n";
    cout << "Paling mengantuk : " << sleepiest->info.nama
         << " (Energy " << sleepiest->info.energy << ") -> saran: Sleep\n";
}

// Membebaskan seluruh riwayat aktivitas (child list) milik satu Pet
static void deleteActivities(PetNode *P) {
    ActivityNode *A = P->firstActivity;
    while (A != NULL) {
        ActivityNode *temp = A;
        A = A->next;
        delete temp;
    }
    P->firstActivity = NULL;
}

// Menghapus satu Pet beserta seluruh riwayatnya
void deletePet(ListPet &L, int id) {
    PetNode *prev = NULL;
    PetNode *P = L.first;

    while (P != NULL && P->info.id != id) {
        prev = P;
        P = P->next;
    }

    if (P != NULL) {
        if (prev == NULL) {
            L.first = P->next;
        } else {
            prev->next = P->next;
        }
        deleteActivities(P);
        delete P;
    }
}

void deleteAllPets(ListPet &L) {
    while (L.first != NULL) {
        PetNode *P = L.first;
        L.first = P->next;
        deleteActivities(P);
        delete P;
    }
}
