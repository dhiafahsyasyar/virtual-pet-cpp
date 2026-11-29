#include "queue.h"
#include <iostream>
using namespace std;

void createQueue(Queue &Q) {
    Q.front = NULL;
    Q.rear = NULL;
}

bool isEmpty(Queue Q) {
    return Q.front == NULL;
}

void enqueue(Queue &Q, int idPet, const string &aktivitas) {
    QueueNode *P = new QueueNode;
    P->idPet = idPet;
    P->aktivitas = aktivitas;
    P->next = NULL;

    if (isEmpty(Q)) {
        Q.front = P;
        Q.rear = P;
    } else {
        Q.rear->next = P;
        Q.rear = P;
    }
}

bool dequeue(Queue &Q, int &idPet, string &aktivitas) {
    if (isEmpty(Q)) return false;

    QueueNode *P = Q.front;
    idPet = P->idPet;
    aktivitas = P->aktivitas;

    Q.front = Q.front->next;
    if (Q.front == NULL) {
        Q.rear = NULL;
    }

    delete P;
    return true;
}

void printQueue(Queue Q) {
    if (isEmpty(Q)) {
        cout << "\nAntrean aktivitas kosong.\n";
        return;
    }

    QueueNode *P = Q.front;
    int nomor = 1;

    cout << "\n======= ANTREAN AKTIVITAS (FIFO) =======\n";
    while (P != NULL) {
        cout << nomor << ". ID Pet: " << P->idPet
             << " | Aktivitas: " << P->aktivitas << '\n';
        P = P->next;
        nomor++;
    }
}

void clearQueue(Queue &Q) {
    int idPet;
    string aktivitas;

    while (dequeue(Q, idPet, aktivitas)) {
        // Menghapus seluruh node antrean.
    }
}
