#ifndef QUEUE_H
#define QUEUE_H

#include <string>
using namespace std;

// Node Queue
struct QueueNode {
    int idPet;
    string aktivitas;
    QueueNode *next;
};

// Struktur Queue
struct Queue {
    QueueNode *front;
    QueueNode *rear;
};

// Primitive Queue
void createQueue(Queue &Q);
bool isEmpty(Queue Q);
void enqueue(Queue &Q, int idPet, string aktivitas);
void dequeue(Queue &Q);
void printQueue(Queue Q);

// Fitur tambahan
void removeActivitiesForPet(Queue &Q, int idPet);

#endif
