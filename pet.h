#ifndef PET_H
#define PET_H

#include <string>
using namespace std;

// Data Pet
struct PetInfo {
    int id;
    string nama;
    string jenis;
    int hunger;
    int happiness;
    int energy;
};

// Data aktivitas
struct ActivityInfo {
    string aktivitas;
};

// Node aktivitas (child)
struct ActivityNode {
    ActivityInfo info;
    ActivityNode *next;
};

// Node Pet (parent)
struct PetNode {
    PetInfo info;
    ActivityNode *firstActivity;
    PetNode *next;
};

// MLL
struct ListPet {
    PetNode *first;
};

// Primitive MLL
void createList(ListPet &L);
PetNode* allocatePet(PetInfo data);
ActivityNode* allocateActivity(ActivityInfo data);
void insertPet(ListPet &L, PetNode *P);
PetNode* findPet(ListPet L, int id);
void deletePet(ListPet &L, int id);
void insertActivityHistory(PetNode *P, string aktivitas);

// Fitur MLL
void showAllPets(ListPet L);
void showPetHistory(PetNode *P);
void updatePetStatus(PetNode *P, string aktivitas);

#endif
