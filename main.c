#include <stdio.h>

#define QUEUESIZE 5

// Cola circular con arreglo
int queue[QUEUESIZE];
int front = 0;                 // índice del primer elemento
int rear  = 0;                 // índice donde se inserta el siguiente
int count = 0;                 // número de elementos actuales

int isEmpty(void) { return count == 0; }
int isFull(void)  { return count == QUEUESIZE; }

void enqueue(int val) {
    queue[rear] = val;         // agregar al final lógico
    rear = (rear + 1) % QUEUESIZE;
    count++;
}

int dequeue(void) {
    int val = queue[front];    // tomar del frente lógico
    front = (front + 1) % QUEUESIZE;
    count--;
    return val;
}

void printQueue(void) {
    printf("\nQueue: ");
    if (isEmpty()) {
        printf("(empty)\n");
        return;
    }
    // recorrer "count" elementos desde front, haciendo wrap con módulo
    for (int i = 0; i < count; i++) {
        int idx = (front + i) % QUEUESIZE;
        printf("%d ", queue[idx]);
    }
    printf("\n");
}

int main(void) {
    int opcion;
    printf("Cola circular de %d enteros (FIFO)\n", QUEUESIZE);

    do {
        printf("\nMenu:\n");
        printf("1) Enqueue (insertar)\n");
        printf("2) Dequeue (retirar)\n");
        printf("3) Mostrar cola\n");
        printf("0) Salir\n");
        printf("Opcion: ");
        if (scanf("%d", &opcion) != 1) return 0;

        if (opcion == 1) {
            if (isFull()) {
                printf("La cola esta LLENA. No se puede insertar.\n");
            } else {
                int x;
                printf("Ingresa el entero a encolar: ");
                if (scanf("%d", &x) != 1) return 0;
                enqueue(x);
                printQueue(); // Mostrar contenido actual de la cola
            }
        } else if (opcion == 2) {
            if (isEmpty()) {
                printf("La cola esta VACIA. No se puede retirar.\n");
            } else {
                int val = dequeue();
                printf("Elemento retirado: %d\n", val);
                printQueue(); // Mostrar contenido actual de la cola
            }
        } else if (opcion == 3) {
            printQueue();
        } else if (opcion == 0) {
            printf("Saliendo...\n");
        } else {
            printf("Opcion no valida.\n");
        }
    } while (opcion != 0);

    return 0;
}
