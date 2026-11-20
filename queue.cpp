#include "queue.h"
#include <iostream>
using namespace std;

// Membuat Queue kosong
void createQueue(Queue &Q) {
    Q.front = NULL;
    Q.rear = NULL;
}

// Mengecek apakah Queue kosong
bool isEmpty(Queue Q) {
    return Q.front == NULL;
}

// Menambahkan aktivitas ke Queue
void enqueue(Queue &Q, int idPet, string aktivitas) {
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

// Menghapus aktivitas paling depan
void dequeue(Queue &Q) {
    if (isEmpty(Q)) {
        cout << "\nAntrean aktivitas kosong.\n";
        return;
    }

    QueueNode *P = Q.front;

    Q.front = Q.front->next;

    if (Q.front == NULL) {
        Q.rear = NULL;
    }

    delete P;
}

// Menampilkan seluruh antrean
void printQueue(Queue Q) {
    if (isEmpty(Q)) {
        cout << "\nAntrean aktivitas kosong.\n";
        return;
    }

    QueueNode *P = Q.front;

    cout << "\n===== ANTREAN AKTIVITAS =====\n";

    int nomor = 1;

    while (P != NULL) {
        cout << nomor << ". ID Pet: " << P->idPet;
        cout << " | Aktivitas: " << P->aktivitas << endl;

        P = P->next;
        nomor++;
    }
}

// Menghapus aktivitas yang berkaitan dengan Pet tertentu
void removeActivitiesForPet(Queue &Q, int idPet) {
    QueueNode *P = Q.front;
    QueueNode *prev = NULL;

    while (P != NULL) {
        if (P->idPet == idPet) {
            QueueNode *temp = P;

            if (prev == NULL) {
                Q.front = P->next;
            } else {
                prev->next = P->next;
            }

            P = P->next;

            if (temp == Q.rear) {
                Q.rear = prev;
            }

            delete temp;
        } else {
            prev = P;
            P = P->next;
        }
    }

    if (Q.front == NULL) {
        Q.rear = NULL;
    }
}
