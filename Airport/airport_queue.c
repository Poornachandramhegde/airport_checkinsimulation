#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>  // For sleep()

#define NAME_LEN   50
#define FLIGHT_LEN 10

/* ------------ Data Types ------------ */

typedef enum {
    ECONOMY = 0,
    BUSINESS = 1,
    FIRST = 2
} TravelClass;

typedef struct Passenger {
    int id;
    char name[NAME_LEN];
    char flight[FLIGHT_LEN];
    TravelClass tclass;
    int baggage_count;
    int service_time;
    struct Passenger *next;
} Passenger;

typedef struct {
    Passenger *front;
    Passenger *rear;
} Queue;

/* ------------ Queue Helpers ------------ */

void init_queue(Queue *q) {
    q->front = q->rear = NULL;
}

int is_empty(const Queue *q) {
    return q->front == NULL;
}

const char *class_to_string(TravelClass c) {
    switch (c) {
        case FIRST:    return "First";
        case BUSINESS: return "Business";
        default:       return "Economy";
    }
}

void delay_3_seconds() {
    sleep(3);
}

/* ------------ Input Helpers ------------ */

TravelClass read_class_from_user(void) {
    int choice;
    printf("Travel Class:\n");
    printf("  1. Economy\n");
    printf("  2. Business\n");
    printf("  3. First\n");
    printf("Enter choice: ");
    scanf("%d", &choice);

    switch (choice) {
        case 3: return FIRST;
        case 2: return BUSINESS;
        default: return ECONOMY;
    }
}

Passenger *create_passenger_from_input(int id) {
    Passenger *p = (Passenger *)malloc(sizeof(Passenger));
    if (!p) {
        fprintf(stderr, "Memory allocation failed.\n");
        exit(EXIT_FAILURE);
    }

    p->id = id;

    printf("Enter Name: ");
    scanf(" %49[^\n]", p->name);

    printf("Enter Flight No: ");
    scanf(" %9s", p->flight);

    p->tclass = read_class_from_user();

    printf("Enter Baggage Count: ");
    scanf("%d", &p->baggage_count);

    printf("Enter Expected Service Time (minutes): ");
    scanf("%d", &p->service_time);

    p->next = NULL;
    return p;
}

/* ------------ Enqueue / Dequeue ------------ */

int passenger_exists(Queue *q, int id) {
    Passenger *temp = q->front;
    while (temp != NULL) {
        if (temp->id == id)
            return 1;
        temp = temp->next;
    }
    return 0;
}

// Normal enqueue
void enqueue_normal(Queue *q, Passenger *p) {
    p->next = NULL;
    if (is_empty(q)) {
        q->front = q->rear = p;
    } else {
        q->rear->next = p;
        q->rear = p;
    }
}

// Priority enqueue (First > Business > Economy)
void enqueue_priority(Queue *q, Passenger *p) {
    if (is_empty(q)) {
        q->front = q->rear = p;
        p->next = NULL;
        return;
    }

    Passenger *prev = NULL, *curr = q->front;

    while (curr && curr->tclass >= p->tclass) {
        prev = curr;
        curr = curr->next;
    }

    if (!prev) {
        p->next = q->front;
        q->front = p;
    } else {
        prev->next = p;
        p->next = curr;
    }

    if (!curr)
        q->rear = p;
}

Passenger *dequeue_front(Queue *q) {
    if (is_empty(q)) {
        printf("\nQueue is empty.\n");
        return NULL;
    }

    Passenger *p = q->front;
    q->front = q->front->next;
    if (!q->front)
        q->rear = NULL;

    p->next = NULL;
    return p;
}

/* ------------ New Features ------------ */

void show_next_passenger(Queue *q) {
    if (is_empty(q)) {
        printf("\nQueue is empty.\n");
        return;
    }
    Passenger *p = q->front;
    printf("\nNext Passenger to be Served:\n");
    printf("ID: %d, Name: %s, Flight: %s, Class: %s\n",
           p->id, p->name, p->flight, class_to_string(p->tclass));
}

void display_class_counts(Queue *q) {
    int eco = 0, bus = 0, fst = 0;

    Passenger *temp = q->front;
    while (temp) {
        if (temp->tclass == FIRST) fst++;
        else if (temp->tclass == BUSINESS) bus++;
        else eco++;
        temp = temp->next;
    }

    printf("\n--- Passenger Count by Class ---\n");
    printf("Economy : %d\n", eco);
    printf("Business: %d\n", bus);
    printf("First   : %d\n", fst);
}

/* ------------ Display ------------ */

void display_queue(const Queue *q) {
    if (is_empty(q)) {
        printf("\n[Queue is empty]\n");
        return;
    }

    printf("\nCurrent Queue:\n");
    printf("ID   Name                 Flight   Class     Bags  Service\n");
    printf("----------------------------------------------------------\n");

    Passenger *curr = q->front;
    while (curr) {
        printf("%-4d %-20s %-8s %-9s %-5d %-5d\n",
            curr->id, curr->name,
            curr->flight, class_to_string(curr->tclass),
            curr->baggage_count, curr->service_time);
        curr = curr->next;
    }
}

/* ------------ UI ------------ */

void print_menu(void) {
    printf("\n===== Airport Check-In Queue System =====\n");
    printf("1. Normal Enqueue\n");
    printf("2. Priority Enqueue\n");
    printf("3. Display Queue\n");
    printf("4. Show Next Passenger\n");
    printf("5. Display Class Count\n");
    printf("6. Dequeue & Serve\n");
    printf("0. Exit\n");
    printf("Choose an option: ");
}

/* ------------ main ------------ */

int main(void) {
    Queue q;
    init_queue(&q);

    int choice;

    do {
        print_menu();
        scanf("%d", &choice);

        switch (choice) {

            case 1:
            case 2: {
                int id;
                printf("\nEnter Passenger ID: ");
                scanf("%d", &id);

                if (passenger_exists(&q, id)) {
                    printf("\nPassenger already exists — cannot add.\n");
                    delay_3_seconds();
                    break;
                }

                Passenger *p = create_passenger_from_input(id);

                if (choice == 1)
                    enqueue_normal(&q, p);
                else
                    enqueue_priority(&q, p);

                printf("\nPassenger added successfully!\n");
                delay_3_seconds();
                break;
            }

            case 3:
                display_queue(&q);
                delay_3_seconds();
                break;

            case 4:
                show_next_passenger(&q);
                delay_3_seconds();
                break;

            case 5:
                display_class_counts(&q);
                delay_3_seconds();
                break;

            case 6: {
                Passenger *p = dequeue_front(&q);
                if (p) {
                    printf("\nServing Passenger:\n");
                    printf("ID: %d, Name: %s, Class: %s\n",
                           p->id, p->name, class_to_string(p->tclass));
                    free(p);
                }
                delay_3_seconds();
                break;
            }

            case 0:
                printf("\nExiting program...\n");
                break;

            default:
                printf("Invalid option. Try again.\n");
        }

    } while (choice != 0);

    return 0;
}