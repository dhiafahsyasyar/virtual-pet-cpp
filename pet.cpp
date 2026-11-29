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

void updatePetStatus(PetNode *P, const string &aktivitas) {
    if (P == NULL) return;

    if (aktivitas == "Feed") {
        P->info.hunger -= 25;
        if (P->info.hunger < 0) P->info.hunger = 0;
        cout << P->info.nama << " sudah diberi makan!\n";
    } else if (aktivitas == "Play") {
        P->info.happiness += 20;
        P->info.energy -= 15;

        if (P->info.happiness > 100) P->info.happiness = 100;
        if (P->info.energy < 0) P->info.energy = 0;

        cout << P->info.nama << " sudah bermain!\n";
    } else if (aktivitas == "Sleep") {
        P->info.energy += 30;
        if (P->info.energy > 100) P->info.energy = 100;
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

PetNode* findMostHungryPet(ListPet L) {
    PetNode *P = L.first;
    PetNode *best = NULL;

    while (P != NULL) {
        if (best == NULL || P->info.hunger > best->info.hunger) {
            best = P;
        }
        P = P->next;
    }
    return best;
}

PetNode* findSaddestPet(ListPet L) {
    PetNode *P = L.first;
    PetNode *best = NULL;

    while (P != NULL) {
        if (best == NULL || P->info.happiness < best->info.happiness) {
            best = P;
        }
        P = P->next;
    }
    return best;
}

PetNode* findSleepiestPet(ListPet L) {
    PetNode *P = L.first;
    PetNode *best = NULL;

    while (P != NULL) {
        if (best == NULL || P->info.energy < best->info.energy) {
            best = P;
        }
        P = P->next;
    }
    return best;
}

void deleteAllPets(ListPet &L) {
    while (L.first != NULL) {
        PetNode *P = L.first;
        L.first = P->next;

        ActivityNode *A = P->firstActivity;
        while (A != NULL) {
            ActivityNode *temp = A;
            A = A->next;
            delete temp;
        }

        delete P;
    }
}
