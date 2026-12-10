#ifndef PET_H
#define PET_H

#include <string>
using namespace std;

// Data Pet
struct PetInfo {
    int id;
    string nama;
    string jenis;
    int hunger;      // 0 = tidak lapar, 100 = sangat lapar
    int happiness;   // 0 = sangat sedih, 100 = sangat bahagia
    int energy;      // 0 = kehabisan energi, 100 = energi penuh
};

// Data aktivitas yang sudah selesai
struct ActivityInfo {
    string aktivitas;
};

// Child node: riwayat aktivitas
struct ActivityNode {
    ActivityInfo info;
    ActivityNode *next;
};

// Parent node: Pet
struct PetNode {
    PetInfo info;
    ActivityNode *firstActivity;
    PetNode *next;
};

// Multi Linked List
struct ListPet {
    PetNode *first;
};

// Operasi dasar MLL
void createList(ListPet &L);
PetNode* allocatePet(PetInfo data);
ActivityNode* allocateActivity(ActivityInfo data);
void insertPet(ListPet &L, PetNode *P);
PetNode* findPet(ListPet L, int id);
void insertActivityHistory(PetNode *P, const string &aktivitas);
void deletePet(ListPet &L, int id);
void deleteAllPets(ListPet &L);

// Fitur MLL
int clampStatus(int nilai);
void showAllPets(ListPet L);
void showPetHistory(PetNode *P);
void updatePetStatus(PetNode *P, const string &aktivitas);

// Smart Pet Care (satu kali traversal)
void findCarePriority(ListPet L, PetNode *&hungry, PetNode *&saddest, PetNode *&sleepiest);
void showSmartPetCare(ListPet L);

#endif
