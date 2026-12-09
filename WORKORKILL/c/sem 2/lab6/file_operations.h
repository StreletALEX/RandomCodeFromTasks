#ifndef FILE_OPERATIONS_H
#define FILE_OPERATIONS_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "data_types.h"
#include "stack.h"
#include "queue.h"

#define DATA_FILE "data.txt"

int deleteDataFile(void)
{
    if (remove(DATA_FILE) == 0)
    {
        printf("File 'data.txt' deleted successfully.\n");
        return 1;
    }
    printf("Error deleting 'data.txt' (might not exist).\n");
    return 0;
}

// stack
void saveStackToText(Stack *s)
{
    if (!s || isStackEmpty(s))
        return;
    FILE *f = fopen(DATA_FILE, "w");
    if (!f)
    {
        printf("Error opening file!\n");
        return;
    }
    fprintf(f, "%d\n", s->count);
    StackNode *c = s->top;
    while (c)
    {
        fprintf(f, "%s %s %s %s %d %d %d %d %s\n", c->data.regNumber, c->data.type, c->data.brand, c->data.color, c->data.lastInspection.day, c->data.lastInspection.month, c->data.lastInspection.year, c->data.ownerType, c->data.ownerInfo);
        c = c->next;
    }
    fclose(f);
    printf("Stack saved to data.txt\n");
}

Stack *loadStackFromText(void)
{
    FILE *f = fopen(DATA_FILE, "r");
    if (!f)
    {
        printf("Error opening data.txt!\n");
        return NULL;
    }
    Stack *s = createStack();
    int cnt;
    fscanf(f, "%d", &cnt);
    for (int i = 0; i < cnt; i++)
    {
        Equipment eq;
        fscanf(f, "%s %s %s %s %d %d %d %d %s", eq.regNumber, eq.type, eq.brand, eq.color, &eq.lastInspection.day, &eq.lastInspection.month, &eq.lastInspection.year, &eq.ownerType, eq.ownerInfo);
        push(s, eq);
    }
    fclose(f);
    printf("Stack loaded from data.txt\n");
    return s;
}

// simple q
void saveSimpleQToText(SimpleQueue *q)
{
    if (!q || isSimpleQEmpty(q))
        return;
    FILE *f = fopen(DATA_FILE, "w");
    if (!f)
    {
        printf("Error opening file!\n");
        return;
    }
    fprintf(f, "%d\n", q->count);
    SimpleQNode *c = q->front;
    while (c)
    {
        fprintf(f, "%s %s %s %s %d %d %d %d %s\n", c->data.regNumber, c->data.type, c->data.brand, c->data.color, c->data.lastInspection.day, c->data.lastInspection.month, c->data.lastInspection.year, c->data.ownerType, c->data.ownerInfo);
        c = c->next;
    }
    fclose(f);
    printf("SimpleQ saved to data.txt\n");
}

SimpleQueue *loadSimpleQFromText(void)
{
    FILE *f = fopen(DATA_FILE, "r");
    if (!f)
    {
        printf("Error opening data.txt!\n");
        return NULL;
    }
    SimpleQueue *q = createSimpleQueue();
    int cnt;
    fscanf(f, "%d", &cnt);
    for (int i = 0; i < cnt; i++)
    {
        Equipment eq;
        fscanf(f, "%s %s %s %s %d %d %d %d %s", eq.regNumber, eq.type, eq.brand, eq.color, &eq.lastInspection.day, &eq.lastInspection.month, &eq.lastInspection.year, &eq.ownerType, eq.ownerInfo);
        enqueueSimple(q, eq);
    }
    fclose(f);
    printf("SimpleQ loaded from data.txt\n");
    return q;
}

// deq
void saveDEQToText(DoubleEndedQueue *q)
{
    if (!q || isDEQEmpty(q))
        return;
    FILE *f = fopen(DATA_FILE, "w");
    if (!f)
    {
        printf("Error opening file!\n");
        return;
    }
    fprintf(f, "%d\n", q->count);
    DEQNode *c = q->front;
    while (c)
    {
        fprintf(f, "%s %s %s %s %d %d %d %d %s\n", c->data.regNumber, c->data.type, c->data.brand, c->data.color, c->data.lastInspection.day, c->data.lastInspection.month, c->data.lastInspection.year, c->data.ownerType, c->data.ownerInfo);
        c = c->next;
    }
    fclose(f);
    printf("DEQ saved to data.txt\n");
}

DoubleEndedQueue *loadDEQFromText(void)
{
    FILE *f = fopen(DATA_FILE, "r");
    if (!f)
    {
        printf("Error opening data.txt!\n");
        return NULL;
    }
    DoubleEndedQueue *q = createDEQueue();
    int cnt;
    fscanf(f, "%d", &cnt);
    for (int i = 0; i < cnt; i++)
    {
        Equipment eq;
        fscanf(f, "%s %s %s %s %d %d %d %d %s", eq.regNumber, eq.type, eq.brand, eq.color, &eq.lastInspection.day, &eq.lastInspection.month, &eq.lastInspection.year, &eq.ownerType, eq.ownerInfo);
        insertRearDEQ(q, eq);
    }
    fclose(f);
    printf("DEQ loaded from data.txt\n");
    return q;
}

// circular q
void saveCircularQToText(CircularQueue *q)
{
    if (!q || isCircularQEmpty(q))
        return;
    FILE *f = fopen(DATA_FILE, "w");
    if (!f)
    {
        printf("Error opening file!\n");
        return;
    }
    fprintf(f, "%d\n", q->count);
    CircularQNode *c = q->rear->next;
    do
    {
        fprintf(f, "%s %s %s %s %d %d %d %d %s\n", c->data.regNumber, c->data.type, c->data.brand, c->data.color, c->data.lastInspection.day, c->data.lastInspection.month, c->data.lastInspection.year, c->data.ownerType, c->data.ownerInfo);
        c = c->next;
    } while (c != q->rear->next);
    fclose(f);
    printf("CircQ saved to data.txt\n");
}

CircularQueue *loadCircularQFromText(void)
{
    FILE *f = fopen(DATA_FILE, "r");
    if (!f)
    {
        printf("Error opening data.txt!\n");
        return NULL;
    }
    CircularQueue *q = createCircularQueue();
    int cnt;
    fscanf(f, "%d", &cnt);
    for (int i = 0; i < cnt; i++)
    {
        Equipment eq;
        fscanf(f, "%s %s %s %s %d %d %d %d %s", eq.regNumber, eq.type, eq.brand, eq.color, &eq.lastInspection.day, &eq.lastInspection.month, &eq.lastInspection.year, &eq.ownerType, eq.ownerInfo);
        enqueueCircular(q, eq);
    }
    fclose(f);
    printf("CircQ loaded from data.txt\n");
    return q;
}

// priority queue
void savePriorityQToText(PriorityQueue *q)
{
    if (!q || isPriorityQEmpty(q))
        return;
    FILE *f = fopen(DATA_FILE, "w");
    if (!f)
    {
        printf("Error opening file!\n");
        return;
    }
    fprintf(f, "%d\n", q->count);
    PriorityQNode *c = q->front;
    while (c)
    {
        fprintf(f, "%s %s %s %s %d %d %d %d %s %d\n", c->data.regNumber, c->data.type, c->data.brand, c->data.color, c->data.lastInspection.day, c->data.lastInspection.month, c->data.lastInspection.year, c->data.ownerType, c->data.ownerInfo, c->priority);
        c = c->next;
    }
    fclose(f);
    printf("PrioQ saved to data.txt\n");
}

PriorityQueue *loadPriorityQFromText(void)
{
    FILE *f = fopen(DATA_FILE, "r");
    if (!f)
    {
        printf("Error opening data.txt!\n");
        return NULL;
    }
    PriorityQueue *q = createPriorityQueue();
    int cnt;
    fscanf(f, "%d", &cnt);
    for (int i = 0; i < cnt; i++)
    {
        Equipment eq;
        int dummy_p;
        fscanf(f, "%s %s %s %s %d %d %d %d %s %d", eq.regNumber, eq.type, eq.brand, eq.color, &eq.lastInspection.day, &eq.lastInspection.month, &eq.lastInspection.year, &eq.ownerType, eq.ownerInfo, &dummy_p);
        enqueuePriority(q, eq);
    }
    fclose(f);
    printf("PrioQ loaded from data.txt\n");
    return q;
}

#endif