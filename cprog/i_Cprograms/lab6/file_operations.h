#ifndef FILE_OPERATIONS_H
#define FILE_OPERATIONS_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "data_types.h"
#include "stack.h"
#include "queue.h"

char *readFilePath(void)
{
    char *path = (char *)malloc(256 * sizeof(char));
    if (path)
    {
        printf("Enter full file path (e.g., data.txt): ");
        scanf(" %255[^\n]", path);
    }
    return path;
}
char *readBinaryFilePath(void)
{
    char *path = (char *)malloc(256 * sizeof(char));
    if (path)
    {
        printf("Enter binary file path (e.g., data.dat): ");
        scanf(" %255[^\n]", path);
    }
    return path;
}
int fileExists(char *filePath)
{
    FILE *f = fopen(filePath, "r");
    if (f)
    {
        fclose(f);
        return 1;
    }
    return 0;
}
int deleteFile(char *filePath)
{
    if (remove(filePath) == 0)
    {
        printf("File deleted successfully.\n");
        return 1;
    }
    printf("Error deleting file.\n");
    return 0;
}

/* STACK FILES */
void saveStackToText(Stack *s, char *fp)
{
    if (!s || isStackEmpty(s))
        return;
    FILE *f = fopen(fp, "w");
    if (!f)
        return;
    fprintf(f, "%d\n", s->count);
    StackNode *c = s->top;
    while (c)
    {
        fprintf(f, "%s %s %s %s %d %d %d %d %s\n", c->data.regNumber, c->data.type, c->data.brand, c->data.color, c->data.lastInspection.day, c->data.lastInspection.month, c->data.lastInspection.year, c->data.ownerType, c->data.ownerInfo);
        c = c->next;
    }
    fclose(f);
    printf("Stack saved to text: %s\n", fp);
}
void saveStackToBinary(Stack *s, char *fp)
{
    if (!s || isStackEmpty(s))
        return;
    FILE *f = fopen(fp, "wb");
    if (!f)
        return;
    fwrite(&s->count, sizeof(int), 1, f);
    StackNode *c = s->top;
    while (c)
    {
        fwrite(&c->data, sizeof(Equipment), 1, f);
        c = c->next;
    }
    fclose(f);
    printf("Stack saved to binary: %s\n", fp);
}
Stack *loadStackFromText(char *fp)
{
    FILE *f = fopen(fp, "r");
    if (!f)
        return NULL;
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
    printf("Stack loaded from text: %s\n", fp);
    return s;
}
Stack *loadStackFromBinary(char *fp)
{
    FILE *f = fopen(fp, "rb");
    if (!f)
        return NULL;
    Stack *s = createStack();
    int cnt;
    fread(&cnt, sizeof(int), 1, f);
    for (int i = 0; i < cnt; i++)
    {
        Equipment eq;
        fread(&eq, sizeof(Equipment), 1, f);
        push(s, eq);
    }
    fclose(f);
    printf("Stack loaded from binary: %s\n", fp);
    return s;
}

/* SIMPLE QUEUE FILES */
void saveSimpleQToText(SimpleQueue *q, char *fp)
{
    if (!q || isSimpleQEmpty(q))
        return;
    FILE *f = fopen(fp, "w");
    if (!f)
        return;
    fprintf(f, "%d\n", q->count);
    SimpleQNode *c = q->front;
    while (c)
    {
        fprintf(f, "%s %s %s %s %d %d %d %d %s\n", c->data.regNumber, c->data.type, c->data.brand, c->data.color, c->data.lastInspection.day, c->data.lastInspection.month, c->data.lastInspection.year, c->data.ownerType, c->data.ownerInfo);
        c = c->next;
    }
    fclose(f);
    printf("SimpleQ saved to text: %s\n", fp);
}
void saveSimpleQToBinary(SimpleQueue *q, char *fp)
{
    if (!q || isSimpleQEmpty(q))
        return;
    FILE *f = fopen(fp, "wb");
    if (!f)
        return;
    fwrite(&q->count, sizeof(int), 1, f);
    SimpleQNode *c = q->front;
    while (c)
    {
        fwrite(&c->data, sizeof(Equipment), 1, f);
        c = c->next;
    }
    fclose(f);
    printf("SimpleQ saved to binary: %s\n", fp);
}
SimpleQueue *loadSimpleQFromText(char *fp)
{
    FILE *f = fopen(fp, "r");
    if (!f)
        return NULL;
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
    printf("SimpleQ loaded from text: %s\n", fp);
    return q;
}
SimpleQueue *loadSimpleQFromBinary(char *fp)
{
    FILE *f = fopen(fp, "rb");
    if (!f)
        return NULL;
    SimpleQueue *q = createSimpleQueue();
    int cnt;
    fread(&cnt, sizeof(int), 1, f);
    for (int i = 0; i < cnt; i++)
    {
        Equipment eq;
        fread(&eq, sizeof(Equipment), 1, f);
        enqueueSimple(q, eq);
    }
    fclose(f);
    printf("SimpleQ loaded from binary: %s\n", fp);
    return q;
}

/* DEQUEUE FILES */
void saveDEQToText(DoubleEndedQueue *q, char *fp)
{
    if (!q || isDEQEmpty(q))
        return;
    FILE *f = fopen(fp, "w");
    if (!f)
        return;
    fprintf(f, "%d\n", q->count);
    DEQNode *c = q->front;
    while (c)
    {
        fprintf(f, "%s %s %s %s %d %d %d %d %s\n", c->data.regNumber, c->data.type, c->data.brand, c->data.color, c->data.lastInspection.day, c->data.lastInspection.month, c->data.lastInspection.year, c->data.ownerType, c->data.ownerInfo);
        c = c->next;
    }
    fclose(f);
    printf("DEQ saved to text: %s\n", fp);
}
void saveDEQToBinary(DoubleEndedQueue *q, char *fp)
{
    if (!q || isDEQEmpty(q))
        return;
    FILE *f = fopen(fp, "wb");
    if (!f)
        return;
    fwrite(&q->count, sizeof(int), 1, f);
    DEQNode *c = q->front;
    while (c)
    {
        fwrite(&c->data, sizeof(Equipment), 1, f);
        c = c->next;
    }
    fclose(f);
    printf("DEQ saved to binary: %s\n", fp);
}
DoubleEndedQueue *loadDEQFromText(char *fp)
{
    FILE *f = fopen(fp, "r");
    if (!f)
        return NULL;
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
    printf("DEQ loaded from text: %s\n", fp);
    return q;
}
DoubleEndedQueue *loadDEQFromBinary(char *fp)
{
    FILE *f = fopen(fp, "rb");
    if (!f)
        return NULL;
    DoubleEndedQueue *q = createDEQueue();
    int cnt;
    fread(&cnt, sizeof(int), 1, f);
    for (int i = 0; i < cnt; i++)
    {
        Equipment eq;
        fread(&eq, sizeof(Equipment), 1, f);
        insertRearDEQ(q, eq);
    }
    fclose(f);
    printf("DEQ loaded from binary: %s\n", fp);
    return q;
}

/* CIRCULAR QUEUE FILES */
void saveCircularQToText(CircularQueue *q, char *fp)
{
    if (!q || isCircularQEmpty(q))
        return;
    FILE *f = fopen(fp, "w");
    if (!f)
        return;
    fprintf(f, "%d\n", q->count);
    CircularQNode *c = q->rear->next;
    do
    {
        fprintf(f, "%s %s %s %s %d %d %d %d %s\n", c->data.regNumber, c->data.type, c->data.brand, c->data.color, c->data.lastInspection.day, c->data.lastInspection.month, c->data.lastInspection.year, c->data.ownerType, c->data.ownerInfo);
        c = c->next;
    } while (c != q->rear->next);
    fclose(f);
    printf("CircQ saved to text: %s\n", fp);
}
void saveCircularQToBinary(CircularQueue *q, char *fp)
{
    if (!q || isCircularQEmpty(q))
        return;
    FILE *f = fopen(fp, "wb");
    if (!f)
        return;
    fwrite(&q->count, sizeof(int), 1, f);
    CircularQNode *c = q->rear->next;
    do
    {
        fwrite(&c->data, sizeof(Equipment), 1, f);
        c = c->next;
    } while (c != q->rear->next);
    fclose(f);
    printf("CircQ saved to binary: %s\n", fp);
}
CircularQueue *loadCircularQFromText(char *fp)
{
    FILE *f = fopen(fp, "r");
    if (!f)
        return NULL;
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
    printf("CircQ loaded from text: %s\n", fp);
    return q;
}
CircularQueue *loadCircularQFromBinary(char *fp)
{
    FILE *f = fopen(fp, "rb");
    if (!f)
        return NULL;
    CircularQueue *q = createCircularQueue();
    int cnt;
    fread(&cnt, sizeof(int), 1, f);
    for (int i = 0; i < cnt; i++)
    {
        Equipment eq;
        fread(&eq, sizeof(Equipment), 1, f);
        enqueueCircular(q, eq);
    }
    fclose(f);
    printf("CircQ loaded from binary: %s\n", fp);
    return q;
}

/* PRIORITY QUEUE FILES */
void savePriorityQToText(PriorityQueue *q, char *fp)
{
    if (!q || isPriorityQEmpty(q))
        return;
    FILE *f = fopen(fp, "w");
    if (!f)
        return;
    fprintf(f, "%d\n", q->count);
    PriorityQNode *c = q->front;
    while (c)
    {
        fprintf(f, "%s %s %s %s %d %d %d %d %s %d\n", c->data.regNumber, c->data.type, c->data.brand, c->data.color, c->data.lastInspection.day, c->data.lastInspection.month, c->data.lastInspection.year, c->data.ownerType, c->data.ownerInfo, c->priority);
        c = c->next;
    }
    fclose(f);
    printf("PrioQ saved to text: %s\n", fp);
}
void savePriorityQToBinary(PriorityQueue *q, char *fp)
{
    if (!q || isPriorityQEmpty(q))
        return;
    FILE *f = fopen(fp, "wb");
    if (!f)
        return;
    fwrite(&q->count, sizeof(int), 1, f);
    PriorityQNode *c = q->front;
    while (c)
    {
        fwrite(&c->data, sizeof(Equipment), 1, f);
        fwrite(&c->priority, sizeof(int), 1, f);
        c = c->next;
    }
    fclose(f);
    printf("PrioQ saved to binary: %s\n", fp);
}
PriorityQueue *loadPriorityQFromText(char *fp)
{
    FILE *f = fopen(fp, "r");
    if (!f)
        return NULL;
    PriorityQueue *q = createPriorityQueue();
    int cnt;
    fscanf(f, "%d", &cnt);
    for (int i = 0; i < cnt; i++)
    {
        Equipment eq;
        int p;
        fscanf(f, "%s %s %s %s %d %d %d %d %s %d", eq.regNumber, eq.type, eq.brand, eq.color, &eq.lastInspection.day, &eq.lastInspection.month, &eq.lastInspection.year, &eq.ownerType, eq.ownerInfo, &p);
        enqueuePriority(q, eq, p);
    }
    fclose(f);
    printf("PrioQ loaded from text: %s\n", fp);
    return q;
}
PriorityQueue *loadPriorityQFromBinary(char *fp)
{
    FILE *f = fopen(fp, "rb");
    if (!f)
        return NULL;
    PriorityQueue *q = createPriorityQueue();
    int cnt;
    fread(&cnt, sizeof(int), 1, f);
    for (int i = 0; i < cnt; i++)
    {
        Equipment eq;
        int p;
        fread(&eq, sizeof(Equipment), 1, f);
        fread(&p, sizeof(int), 1, f);
        enqueuePriority(q, eq, p);
    }
    fclose(f);
    printf("PrioQ loaded from binary: %s\n", fp);
    return q;
}

#endif