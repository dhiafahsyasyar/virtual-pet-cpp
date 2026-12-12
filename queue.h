#ifndef QUEUE_H
#define QUEUE_H

#include <string>
using namespace std;

struct QueueNode {
    int idPet;
    string aktivitas;
    QueueNode *next;
};

struct Queue {
    QueueNode *front;
    QueueNode *rear;
};

void createQueue(Queue &Q);
bool isEmpty(Queue Q);
void enqueue(Queue &Q, int idPet, const string &aktivitas);
bool dequeue(Queue &Q, int &idPet, string &aktivitas);
void printQueue(Queue Q);
void clearQueue(Queue &Q);

#endif
