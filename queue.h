#ifndef QUEUE_H
#define QUEUE_H

#include <string>
using namespace std;

// Node Queue untuk aktivitas yang belum diproses
struct QueueNode {
    int idPet;
    string aktivitas;
    QueueNode *next;
};

// Queue dengan prinsip FIFO
struct Queue {
    QueueNode *front;
    QueueNode *rear;
};

void createQueue(Queue &Q);
bool isEmpty(Queue Q);
void enqueue(Queue &Q, int idPet, const string &aktivitas);
bool dequeue(Queue &Q, int &idPet, string &aktivitas);
void printQueue(Queue Q);
void removeActivitiesForPet(Queue &Q, int idPet);
void clearQueue(Queue &Q);

#endif
