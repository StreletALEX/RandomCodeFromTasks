#ifndef QUEUE_H
#define QUEUE_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "data_types.h"

// simple queue
typedef struct SimpleQNode
{
    Equipment data;
    struct SimpleQNode *next;
} SimpleQNode;
typedef struct
{
    SimpleQNode *front;
    SimpleQNode *rear;
    int count;
} SimpleQueue;

SimpleQueue *createSimpleQueue(void)
{
    SimpleQueue *q = (SimpleQueue *)malloc(sizeof(SimpleQueue));
    if (q)
    {
        q->front = q->rear = NULL;
        q->count = 0;
    }
    return q;
}
int isSimpleQEmpty(SimpleQueue *q) { return (q == NULL || q->front == NULL); }
int enqueueSimple(SimpleQueue *q, Equipment data)
{
    if (!q)
        return -1;
    SimpleQNode *nn = (SimpleQNode *)malloc(sizeof(SimpleQNode));
    if (!nn)
        return -1;
    nn->data = data;
    nn->next = NULL;
    if (isSimpleQEmpty(q))
        q->front = q->rear = nn;
    else
    {
        q->rear->next = nn;
        q->rear = nn;
    }
    q->count++;
    return 1;
}
Equipment dequeueSimple(SimpleQueue *q)
{
    Equipment emptyEq = {"", "", "", "", {0, 0, 0}, 0, ""};
    if (!q || isSimpleQEmpty(q))
        return emptyEq;
    SimpleQNode *temp = q->front;
    Equipment data = temp->data;
    q->front = q->front->next;
    if (q->front == NULL)
        q->rear = NULL;
    free(temp);
    q->count--;
    return data;
}
Equipment *peekSimpleQ(SimpleQueue *q, int pos)
{
    if (!q || pos < 1 || pos > q->count)
        return NULL;
    SimpleQNode *c = q->front;
    for (int i = 1; i < pos; i++)
        c = c->next;
    return &(c->data);
}
SimpleQNode *searchSimpleQ(SimpleQueue *q, char *rn)
{
    if (!q || isSimpleQEmpty(q))
        return NULL;
    SimpleQNode *c = q->front;
    int p = 1;
    while (c)
    {
        if (compareByRegNumber(c->data, rn))
        {
            printf("Found at position %d\n", p);
            return c;
        }
        c = c->next;
        p++;
    }
    printf("Element not found!\n");
    return NULL;
}
int deleteSimpleQByPos(SimpleQueue *q, int pos)
{
    if (!q || pos < 1 || pos > q->count)
        return -1;
    if (pos == 1)
    {
        dequeueSimple(q);
        return 1;
    }
    SimpleQNode *prev = q->front;
    for (int i = 1; i < pos - 1; i++)
        prev = prev->next;
    SimpleQNode *del = prev->next;
    prev->next = del->next;
    if (del == q->rear)
        q->rear = prev;
    free(del);
    q->count--;
    return 1;
}
int deleteSimpleQByVal(SimpleQueue *q, char *rn)
{
    if (!q || isSimpleQEmpty(q))
        return -1;
    if (compareByRegNumber(q->front->data, rn))
    {
        dequeueSimple(q);
        return 1;
    }
    SimpleQNode *prev = q->front, *c = q->front->next;
    while (c)
    {
        if (compareByRegNumber(c->data, rn))
        {
            prev->next = c->next;
            if (c == q->rear)
                q->rear = prev;
            free(c);
            q->count--;
            return 1;
        }
        prev = c;
        c = c->next;
    }
    printf("Element not found!\n");
    return -1;
}
void traverseSimpleQ(SimpleQueue *q)
{
    if (!q || isSimpleQEmpty(q))
    {
        printf("Queue is empty!\n");
        return;
    }
    printf("\n=== SIMPLE QUEUE (Front to Rear) ===\n");
    printf("| %-10s | %-8s | %-10s | %-8s | %-12s | %-3s | %-15s |\n", "Reg Num", "Type", "Brand", "Color", "Inspection", "Type", "Owner");
    printf("-----------------------------------------------------------------------------------\n");
    SimpleQNode *c = q->front;
    int p = 1;
    while (c)
    {
        printf("[%d] | %-10s | %-8s | %-10s | %-8s | %02d-%02d-%04d | %-3d | %-15s |\n", p, c->data.regNumber, c->data.type, c->data.brand, c->data.color, c->data.lastInspection.day, c->data.lastInspection.month, c->data.lastInspection.year, c->data.ownerType, c->data.ownerInfo);
        c = c->next;
        p++;
    }
    printf("Total elements: %d\n", q->count);
}
void freeSimpleQ(SimpleQueue *q)
{
    if (q)
    {
        while (!isSimpleQEmpty(q))
            dequeueSimple(q);
        free(q);
    }
}

// DOUBLE ENDED QUEUE
typedef struct DEQNode
{
    Equipment data;
    struct DEQNode *next;
    struct DEQNode *prev;
} DEQNode;
typedef struct
{
    DEQNode *front;
    DEQNode *rear;
    int count;
} DoubleEndedQueue;
DoubleEndedQueue *createDEQueue(void)
{
    DoubleEndedQueue *q = (DoubleEndedQueue *)malloc(sizeof(DoubleEndedQueue));
    if (q)
    {
        q->front = q->rear = NULL;
        q->count = 0;
    }
    return q;
}
int isDEQEmpty(DoubleEndedQueue *q) { return (q == NULL || q->front == NULL); }
int insertFrontDEQ(DoubleEndedQueue *q, Equipment data)
{
    if (!q)
        return -1;
    DEQNode *nn = (DEQNode *)malloc(sizeof(DEQNode));
    if (!nn)
        return -1;
    nn->data = data;
    nn->prev = NULL;
    nn->next = q->front;
    if (isDEQEmpty(q))
        q->rear = nn;
    else
        q->front->prev = nn;
    q->front = nn;
    q->count++;
    return 1;
}
int insertRearDEQ(DoubleEndedQueue *q, Equipment data)
{
    if (!q)
        return -1;
    DEQNode *nn = (DEQNode *)malloc(sizeof(DEQNode));
    if (!nn)
        return -1;
    nn->data = data;
    nn->next = NULL;
    nn->prev = q->rear;
    if (isDEQEmpty(q))
        q->front = nn;
    else
        q->rear->next = nn;
    q->rear = nn;
    q->count++;
    return 1;
}
Equipment deleteFrontDEQ(DoubleEndedQueue *q)
{
    Equipment emptyEq = {"", "", "", "", {0, 0, 0}, 0, ""};
    if (!q || isDEQEmpty(q))
        return emptyEq;
    DEQNode *temp = q->front;
    Equipment data = temp->data;
    q->front = q->front->next;
    if (q->front == NULL)
        q->rear = NULL;
    else
        q->front->prev = NULL;
    free(temp);
    q->count--;
    return data;
}
Equipment deleteRearDEQ(DoubleEndedQueue *q)
{
    Equipment emptyEq = {"", "", "", "", {0, 0, 0}, 0, ""};
    if (!q || isDEQEmpty(q))
        return emptyEq;
    DEQNode *temp = q->rear;
    Equipment data = temp->data;
    q->rear = q->rear->prev;
    if (q->rear == NULL)
        q->front = NULL;
    else
        q->rear->next = NULL;
    free(temp);
    q->count--;
    return data;
}
Equipment *peekDEQ(DoubleEndedQueue *q, int pos)
{
    if (!q || pos < 1 || pos > q->count)
        return NULL;
    DEQNode *c = q->front;
    for (int i = 1; i < pos; i++)
        c = c->next;
    return &(c->data);
}
DEQNode *searchDEQ(DoubleEndedQueue *q, char *rn)
{
    if (!q || isDEQEmpty(q))
        return NULL;
    DEQNode *c = q->front;
    int p = 1;
    while (c)
    {
        if (compareByRegNumber(c->data, rn))
        {
            printf("Found at position %d\n", p);
            return c;
        }
        c = c->next;
        p++;
    }
    printf("Element not found!\n");
    return NULL;
}
int deleteDEQByPos(DoubleEndedQueue *q, int pos)
{
    if (!q || pos < 1 || pos > q->count)
        return -1;
    if (pos == 1)
    {
        deleteFrontDEQ(q);
        return 1;
    }
    if (pos == q->count)
    {
        deleteRearDEQ(q);
        return 1;
    }
    DEQNode *c = q->front;
    for (int i = 1; i < pos; i++)
        c = c->next;
    c->prev->next = c->next;
    c->next->prev = c->prev;
    free(c);
    q->count--;
    return 1;
}
int deleteDEQByVal(DoubleEndedQueue *q, char *rn)
{
    if (!q || isDEQEmpty(q))
        return -1;
    DEQNode *c = q->front;
    while (c)
    {
        if (compareByRegNumber(c->data, rn))
        {
            if (c == q->front)
                deleteFrontDEQ(q);
            else if (c == q->rear)
                deleteRearDEQ(q);
            else
            {
                c->prev->next = c->next;
                c->next->prev = c->prev;
                free(c);
                q->count--;
            }
            return 1;
        }
        c = c->next;
    }
    printf("Element not found!\n");
    return -1;
}
void traverseDEQ(DoubleEndedQueue *q)
{
    if (!q || isDEQEmpty(q))
    {
        printf("Queue is empty!\n");
        return;
    }
    printf("\n=== DOUBLE ENDED QUEUE ===\n");
    printf("| %-10s | %-8s | %-10s | %-8s | %-12s | %-15s |\n", "Reg Num", "Type", "Brand", "Color", "Inspection", "Owner");
    printf("-----------------------------------------------------------------------\n");
    DEQNode *c = q->front;
    int p = 1;
    while (c)
    {
        printf("[%d] ", p);
        displayEquipment(c->data);
        c = c->next;
        p++;
    }
    printf("Total elements: %d\n", q->count);
}
void freeDEQ(DoubleEndedQueue *q)
{
    if (q)
    {
        while (!isDEQEmpty(q))
            deleteFrontDEQ(q);
        free(q);
    }
}

// circular queeu
typedef struct CircularQNode
{
    Equipment data;
    struct CircularQNode *next;
} CircularQNode;
typedef struct
{
    CircularQNode *rear;
    int count;
} CircularQueue;
CircularQueue *createCircularQueue(void)
{
    CircularQueue *q = (CircularQueue *)malloc(sizeof(CircularQueue));
    if (q)
    {
        q->rear = NULL;
        q->count = 0;
    }
    return q;
}
int isCircularQEmpty(CircularQueue *q) { return (q == NULL || q->rear == NULL); }
int enqueueCircular(CircularQueue *q, Equipment data)
{
    if (!q)
        return -1;
    CircularQNode *nn = (CircularQNode *)malloc(sizeof(CircularQNode));
    if (!nn)
        return -1;
    nn->data = data;
    if (isCircularQEmpty(q))
    {
        nn->next = nn;
        q->rear = nn;
    }
    else
    {
        nn->next = q->rear->next;
        q->rear->next = nn;
        q->rear = nn;
    }
    q->count++;
    return 1;
}
Equipment dequeueCircular(CircularQueue *q)
{
    Equipment emptyEq = {"", "", "", "", {0, 0, 0}, 0, ""};
    if (!q || isCircularQEmpty(q))
        return emptyEq;
    CircularQNode *front = q->rear->next;
    Equipment data = front->data;
    if (q->rear == front)
        q->rear = NULL;
    else
        q->rear->next = front->next;
    free(front);
    q->count--;
    return data;
}
Equipment *peekCircularQ(CircularQueue *q, int pos)
{
    if (!q || pos < 1 || pos > q->count)
        return NULL;
    CircularQNode *c = q->rear->next;
    for (int i = 1; i < pos; i++)
        c = c->next;
    return &(c->data);
}
CircularQNode *searchCircularQ(CircularQueue *q, char *rn)
{
    if (!q || isCircularQEmpty(q))
        return NULL;
    CircularQNode *c = q->rear->next;
    int p = 1;
    do
    {
        if (compareByRegNumber(c->data, rn))
        {
            printf("Found at position %d\n", p);
            return c;
        }
        c = c->next;
        p++;
    } while (c != q->rear->next);
    printf("Element not found!\n");
    return NULL;
}
int deleteCircularQByPos(CircularQueue *q, int pos)
{
    if (!q || pos < 1 || pos > q->count)
        return -1;
    if (pos == 1)
    {
        dequeueCircular(q);
        return 1;
    }
    CircularQNode *prev = q->rear->next;
    for (int i = 1; i < pos - 1; i++)
        prev = prev->next;
    CircularQNode *del = prev->next;
    prev->next = del->next;
    if (del == q->rear)
        q->rear = prev;
    free(del);
    q->count--;
    return 1;
}
int deleteCircularQByVal(CircularQueue *q, char *rn)
{
    if (!q || isCircularQEmpty(q))
        return -1;
    CircularQNode *c = q->rear->next, *prev = q->rear;
    do
    {
        if (compareByRegNumber(c->data, rn))
        {
            prev->next = c->next;
            if (c == q->rear)
                q->rear = prev;
            free(c);
            q->count--;
            return 1;
        }
        prev = c;
        c = c->next;
    } while (c != q->rear->next);
    printf("Element not found!\n");
    return -1;
}
void traverseCircularQ(CircularQueue *q)
{
    if (!q || isCircularQEmpty(q))
    {
        printf("Queue is empty!\n");
        return;
    }
    printf("\n=== CIRCULAR QUEUE ===\n");
    printf("| %-10s | %-8s | %-10s | %-8s | %-12s | %-15s |\n", "Reg Num", "Type", "Brand", "Color", "Inspection", "Owner");
    printf("-----------------------------------------------------------------------\n");
    CircularQNode *c = q->rear->next;
    int p = 1;
    do
    {
        printf("[%d] ", p);
        displayEquipment(c->data);
        c = c->next;
        p++;
    } while (c != q->rear->next);
    printf("Total elements: %d (Circular)\n", q->count);
}
void freeCircularQ(CircularQueue *q)
{
    if (q)
    {
        while (!isCircularQEmpty(q))
            dequeueCircular(q);
        free(q);
    }
}

// priority queue
typedef struct PriorityQNode
{
    Equipment data;
    int priority;
    struct PriorityQNode *next;
} PriorityQNode;
typedef struct
{
    PriorityQNode *front;
    int count;
} PriorityQueue;

PriorityQueue *createPriorityQueue(void)
{
    PriorityQueue *q = (PriorityQueue *)malloc(sizeof(PriorityQueue));
    if (q)
    {
        q->front = NULL;
        q->count = 0;
    }
    return q;
}
int isPriorityQEmpty(PriorityQueue *q) { return (q == NULL || q->front == NULL); }

int calculateDatePriority(Date d) { return d.year * 10000 + d.month * 100 + d.day; }

int enqueuePriority(PriorityQueue *q, Equipment data)
{
    if (!q)
        return -1;

    if (data.ownerType != 2)
    {
        return -1; // Silently reject
    }

    PriorityQNode *nn = (PriorityQNode *)malloc(sizeof(PriorityQNode));
    if (!nn)
        return -1;

    nn->data = data;
    nn->priority = calculateDatePriority(data.lastInspection);
    nn->next = NULL;
    // display sort
    if (isPriorityQEmpty(q) || nn->priority < q->front->priority)
    {
        nn->next = q->front;
        q->front = nn;
    }
    else
    {
        PriorityQNode *c = q->front; // sort
        while (c->next && c->next->priority <= nn->priority)
            c = c->next;
        nn->next = c->next;
        c->next = nn;
    }
    q->count++;
    return 1;
}

Equipment dequeuePriority(PriorityQueue *q)
{
    Equipment emptyEq = {"", "", "", "", {0, 0, 0}, 0, ""};
    if (!q || isPriorityQEmpty(q))
        return emptyEq;
    PriorityQNode *temp = q->front;
    Equipment data = temp->data;
    q->front = q->front->next;
    free(temp);
    q->count--;
    return data;
}
Equipment *peekPriorityQ(PriorityQueue *q, int pos)
{
    if (!q || pos < 1 || pos > q->count)
        return NULL;
    PriorityQNode *c = q->front;
    for (int i = 1; i < pos; i++)
        c = c->next;
    return &(c->data);
}
PriorityQNode *searchPriorityQ(PriorityQueue *q, char *rn)
{
    if (!q || isPriorityQEmpty(q))
        return NULL;
    PriorityQNode *c = q->front;
    int p = 1;
    while (c)
    {
        if (compareByRegNumber(c->data, rn))
        {
            printf("Found at position %d (Inspection: %02d-%02d-%04d)\n", p, c->data.lastInspection.day, c->data.lastInspection.month, c->data.lastInspection.year);
            return c;
        }
        c = c->next;
        p++;
    }
    printf("Element not found!\n");
    return NULL;
}
int deletePriorityQByPos(PriorityQueue *q, int pos)
{
    if (!q || pos < 1 || pos > q->count)
        return -1;
    if (pos == 1)
    {
        dequeuePriority(q);
        return 1;
    }
    PriorityQNode *prev = q->front;
    for (int i = 1; i < pos - 1; i++)
        prev = prev->next;
    PriorityQNode *del = prev->next;
    prev->next = del->next;
    free(del);
    q->count--;
    return 1;
}
int deletePriorityQByVal(PriorityQueue *q, char *rn)
{
    if (!q || isPriorityQEmpty(q))
        return -1;
    if (compareByRegNumber(q->front->data, rn))
    {
        dequeuePriority(q);
        return 1;
    }
    PriorityQNode *prev = q->front, *c = q->front->next;
    while (c)
    {
        if (compareByRegNumber(c->data, rn))
        {
            prev->next = c->next;
            free(c);
            q->count--;
            return 1;
        }
        prev = c;
        c = c->next;
    }
    printf("Element not found!\n");
    return -1;
}

void traversePriorityQ(PriorityQueue *q)
{
    if (!q || isPriorityQEmpty(q))
    {
        printf("Queue is empty!\n");
        return;
    }
    printf("\n=== PRIORITY QUEUE (Juridical Persons Only - Sorted by Oldest Date) ===\n");
    printf("| %-10s | %-8s | %-10s | %-8s | %-15s | %-15s |\n", "Reg Num", "Type", "Brand", "Color", "Inspection Date", "Company Name");
    printf("-----------------------------------------------------------------------------------------\n");
    PriorityQNode *c = q->front;
    int p = 1;
    while (c)
    {
        printf("[%d] | %-10s | %-8s | %-10s | %-8s | %02d-%02d-%04d     | %-15s |\n",
               p, c->data.regNumber, c->data.type, c->data.brand, c->data.color,
               c->data.lastInspection.day, c->data.lastInspection.month, c->data.lastInspection.year, c->data.ownerInfo);
        c = c->next;
        p++;
    }
    printf("Total companies: %d\n", q->count);
}
void freePriorityQ(PriorityQueue *q)
{
    if (q)
    {
        while (!isPriorityQEmpty(q))
            dequeuePriority(q);
        free(q);
    }
}

#endif