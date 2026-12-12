#ifndef PET_H
#define PET_H

#include <string>
using namespace std;

struct PetInfo {
    int id;
    string nama;
    string jenis;
    int hunger;
    int happiness;
    int energy;
};

struct ActivityInfo {
    string aktivitas;
};

struct ActivityNode {
    ActivityInfo info;
    ActivityNode *next;
};

struct PetNode {
    PetInfo info;
    ActivityNode *firstActivity;
    PetNode *next;
};

struct ListPet {
    PetNode *first;
};

void createList(ListPet &L);
PetNode* allocatePet(PetInfo data);
ActivityNode* allocateActivity(ActivityInfo data);
void insertPet(ListPet &L, PetNode *P);
PetNode* findPet(ListPet L, int id);
void insertActivityHistory(PetNode *P, const string &aktivitas);
void showAllPets(ListPet L);
void showPetHistory(PetNode *P);
void updatePetStatus(PetNode *P, const string &aktivitas);
void deleteAllPets(ListPet &L);

PetNode* findMostHungryPet(ListPet L);
PetNode* findSaddestPet(ListPet L);
PetNode* findSleepiestPet(ListPet L);

#endif
