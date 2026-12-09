#ifndef STACK_H
#define STACK_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "data_types.h"

/* Stack Node structure */
typedef struct StackNode
{
    Equipment data;
    struct StackNode *next;
} StackNode;

/* Stack structure */
typedef struct
{
    StackNode *top;
    int count;
} Stack;

Stack *createStack(void)
{
    Stack *s = (Stack *)malloc(sizeof(Stack));
    if (s == NULL)
        return NULL;
    s->top = NULL;
    s->count = 0;
    return s;
}

int isStackEmpty(Stack *s)
{
    if (s == NULL)
        return 1;
    return s->top == NULL;
}

int push(Stack *s, Equipment data)
{
    if (s == NULL)
        return -1;
    StackNode *newNode = (StackNode *)malloc(sizeof(StackNode));
    if (newNode == NULL)
        return -1;

    newNode->data = data;
    newNode->next = s->top;
    s->top = newNode;
    s->count++;
    return 1;
}

Equipment pop(Stack *s)
{
    Equipment emptyEq = {"", "", "", "", {0, 0, 0}, 0, ""};
    if (s == NULL || isStackEmpty(s))
        return emptyEq;

    StackNode *temp = s->top;
    Equipment data = temp->data;
    s->top = s->top->next;
    s->count--;
    free(temp);
    return data;
}

Equipment *peekByPosition(Stack *s, int position)
{
    if (s == NULL || position < 1 || position > s->count)
        return NULL;
    StackNode *current = s->top;
    for (int i = 1; i < position; i++)
        current = current->next;
    return &(current->data);
}

StackNode *searchByValue(Stack *s, char *regNumber)
{
    if (s == NULL || isStackEmpty(s))
        return NULL;
    StackNode *current = s->top;
    int pos = 1;
    while (current != NULL)
    {
        if (compareByRegNumber(current->data, regNumber))
        {
            printf("Found at position %d from top\n", pos);
            return current;
        }
        current = current->next;
        pos++;
    }
    printf("Element not found!\n");
    return NULL;
}

int deleteByPosition(Stack *s, int position)
{
    if (s == NULL || position < 1 || position > s->count)
        return -1;
    if (position == 1)
    {
        pop(s);
        return 1;
    }

    StackNode *prev = s->top;
    for (int i = 1; i < position - 1; i++)
        prev = prev->next;

    StackNode *toDelete = prev->next;
    prev->next = toDelete->next;
    free(toDelete);
    s->count--;
    return 1;
}

int deleteByValue(Stack *s, char *regNumber)
{
    if (s == NULL || isStackEmpty(s))
        return -1;
    if (compareByRegNumber(s->top->data, regNumber))
    {
        pop(s);
        return 1;
    }

    StackNode *prev = s->top;
    StackNode *current = s->top->next;
    while (current != NULL)
    {
        if (compareByRegNumber(current->data, regNumber))
        {
            prev->next = current->next;
            free(current);
            s->count--;
            return 1;
        }
        prev = current;
        current = current->next;
    }
    printf("Element not found!\n");
    return -1;
}

void traverseStack(Stack *s)
{
    if (s == NULL || isStackEmpty(s))
    {
        printf("Stack is empty!\n");
        return;
    }
    printf("\n=== STACK CONTENTS (Top to Bottom) ===\n");
    printf("| %-10s | %-8s | %-10s | %-8s | %-12s | %-15s |\n", "Reg Num", "Type", "Brand", "Color", "Inspection", "Owner");
    printf("-----------------------------------------------------------------------\n");
    StackNode *current = s->top;
    int pos = 1;
    while (current != NULL)
    {
        printf("[%d] ", pos);
        displayEquipment(current->data);
        current = current->next;
        pos++;
    }
    printf("Total elements: %d\n", s->count);
}

void freeStack(Stack *s)
{
    if (s == NULL)
        return;
    while (!isStackEmpty(s))
        pop(s);
    free(s);
}

#endif