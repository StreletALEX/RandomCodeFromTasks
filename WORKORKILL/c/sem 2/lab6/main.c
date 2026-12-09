#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "data_types.h"
#include "stack.h"
#include "queue.h"
#include "file_operations.h"

Stack *mainStack = NULL;
SimpleQueue *simpleQ = NULL;
DoubleEndedQueue *deq = NULL;
CircularQueue *circularQ = NULL;
PriorityQueue *priorityQ = NULL;

void stackMenu(void)
{
    int choice, position;
    char regNum[20];
    Equipment eq, popped;
    Equipment *eqPtr;
    StackNode *found;
    do
    {
        printf("\n========== STACK OPERATIONS ==========\n1. Create Stack\n2. Push Element\n3. Pop Element\n4. Display\n5. Search Pos\n6. Search Val\n7. Del Pos\n8. Del Val\n9. Save to data.txt\n10. Load from data.txt\n11. Free Stack\n0. Back\nChoice: ");
        scanf("%d", &choice);
        switch (choice)
        {
        case 1:
            if (mainStack)
                freeStack(mainStack);
            mainStack = createStack();
            printf("Stack created!\n");
            break;
        case 2:
            if (!mainStack)
            {
                printf("Create stack first!\n");
                break;
            }
            printf("Enter element:\n");
            eq = inputEquipment();
            push(mainStack, eq);
            break;
        case 3:
            if (!mainStack)
                break;
            popped = pop(mainStack);
            if (strlen(popped.regNumber) > 0)
                printf("Popped: %s\n", popped.regNumber);
            break;
        case 4:
            if (mainStack)
                traverseStack(mainStack);
            else
                printf("Not created!\n");
            break;
        case 5:
            if (!mainStack)
                break;
            printf("Position: ");
            scanf("%d", &position);
            eqPtr = peekByPosition(mainStack, position);
            if (eqPtr)
                displayEquipment(*eqPtr);
            break;
        case 6:
            if (!mainStack)
                break;
            printf("Reg Number: ");
            scanf("%s", regNum);
            found = searchByValue(mainStack, regNum);
            if (found)
                displayEquipment(found->data);
            break;
        case 7:
            if (!mainStack)
                break;
            printf("Position: ");
            scanf("%d", &position);
            deleteByPosition(mainStack, position);
            break;
        case 8:
            if (!mainStack)
                break;
            printf("Reg Number: ");
            scanf("%s", regNum);
            deleteByValue(mainStack, regNum);
            break;
        case 9:
            if (!mainStack)
                break;
            saveStackToText(mainStack);
            break;
        case 10:
            if (mainStack)
                freeStack(mainStack);
            mainStack = loadStackFromText();
            break;
        case 11:
            if (mainStack)
            {
                freeStack(mainStack);
                mainStack = NULL;
                printf("Freed!\n");
            }
            break;
        case 0:
            break;
        default:
            printf("Invalid!\n");
        }
    } while (choice != 0);
}

void simpleQueueMenu(void)
{
    int choice, position;
    char regNum[20];
    Equipment eq, dequeued;
    Equipment *eqPtr;
    SimpleQNode *found;
    do
    {
        printf("\n========== SIMPLE QUEUE ==========\n1. Create Queue\n2. Enqueue\n3. Dequeue\n4. Display\n5. Search Pos\n6. Search Val\n7. Del Pos\n8. Del Val\n9. Save to data.txt\n10. Load from data.txt\n11. Free Queue\n0. Back\nChoice: ");
        scanf("%d", &choice);
        switch (choice)
        {
        case 1:
            if (simpleQ)
                freeSimpleQ(simpleQ);
            simpleQ = createSimpleQueue();
            printf("Simple Queue created!\n");
            break;
        case 2:
            if (!simpleQ)
            {
                printf("Create queue first!\n");
                break;
            }
            printf("Enter element:\n");
            eq = inputEquipment();
            enqueueSimple(simpleQ, eq);
            break;
        case 3:
            if (!simpleQ)
                break;
            dequeued = dequeueSimple(simpleQ);
            if (strlen(dequeued.regNumber) > 0)
                printf("Dequeued: %s\n", dequeued.regNumber);
            break;
        case 4:
            if (simpleQ)
                traverseSimpleQ(simpleQ);
            else
                printf("Not created!\n");
            break;
        case 5:
            if (!simpleQ)
                break;
            printf("Position: ");
            scanf("%d", &position);
            eqPtr = peekSimpleQ(simpleQ, position);
            if (eqPtr)
                displayEquipment(*eqPtr);
            break;
        case 6:
            if (!simpleQ)
                break;
            printf("Reg Number: ");
            scanf("%s", regNum);
            found = searchSimpleQ(simpleQ, regNum);
            if (found)
                displayEquipment(found->data);
            break;
        case 7:
            if (!simpleQ)
                break;
            printf("Position: ");
            scanf("%d", &position);
            deleteSimpleQByPos(simpleQ, position);
            break;
        case 8:
            if (!simpleQ)
                break;
            printf("Reg Number: ");
            scanf("%s", regNum);
            deleteSimpleQByVal(simpleQ, regNum);
            break;
        case 9:
            if (!simpleQ)
                break;
            saveSimpleQToText(simpleQ);
            break;
        case 10:
            if (simpleQ)
                freeSimpleQ(simpleQ);
            simpleQ = loadSimpleQFromText();
            break;
        case 11:
            if (simpleQ)
            {
                freeSimpleQ(simpleQ);
                simpleQ = NULL;
                printf("Freed!\n");
            }
            break;
        case 0:
            break;
        default:
            printf("Invalid!\n");
        }
    } while (choice != 0);
}

void deqMenu(void)
{
    int choice, position;
    char regNum[20];
    Equipment eq, deleted;
    Equipment *eqPtr;
    DEQNode *found;
    do
    {
        printf("\n========== DOUBLE ENDED QUEUE ==========\n1. Create DEQ\n2. Insert Front\n3. Insert Rear\n4. Delete Front\n5. Delete Rear\n6. Display\n7. Search Pos\n8. Search Val\n9. Del Pos\n10. Del Val\n11. Save to data.txt\n12. Load from data.txt\n13. Free DEQ\n0. Back\nChoice: ");
        scanf("%d", &choice);
        switch (choice)
        {
        case 1:
            if (deq)
                freeDEQ(deq);
            deq = createDEQueue();
            printf("Created!\n");
            break;
        case 2:
            if (!deq)
                break;
            printf("Enter element:\n");
            eq = inputEquipment();
            insertFrontDEQ(deq, eq);
            break;
        case 3:
            if (!deq)
                break;
            printf("Enter element:\n");
            eq = inputEquipment();
            insertRearDEQ(deq, eq);
            break;
        case 4:
            if (!deq)
                break;
            deleted = deleteFrontDEQ(deq);
            if (strlen(deleted.regNumber) > 0)
                printf("Deleted front: %s\n", deleted.regNumber);
            break;
        case 5:
            if (!deq)
                break;
            deleted = deleteRearDEQ(deq);
            if (strlen(deleted.regNumber) > 0)
                printf("Deleted rear: %s\n", deleted.regNumber);
            break;
        case 6:
            if (deq)
                traverseDEQ(deq);
            else
                printf("Not created!\n");
            break;
        case 7:
            if (!deq)
                break;
            printf("Position: ");
            scanf("%d", &position);
            eqPtr = peekDEQ(deq, position);
            if (eqPtr)
                displayEquipment(*eqPtr);
            break;
        case 8:
            if (!deq)
                break;
            printf("Reg Number: ");
            scanf("%s", regNum);
            found = searchDEQ(deq, regNum);
            if (found)
                displayEquipment(found->data);
            break;
        case 9:
            if (!deq)
                break;
            printf("Position: ");
            scanf("%d", &position);
            deleteDEQByPos(deq, position);
            break;
        case 10:
            if (!deq)
                break;
            printf("Reg Number: ");
            scanf("%s", regNum);
            deleteDEQByVal(deq, regNum);
            break;
        case 11:
            if (!deq)
                break;
            saveDEQToText(deq);
            break;
        case 12:
            if (deq)
                freeDEQ(deq);
            deq = loadDEQFromText();
            break;
        case 13:
            if (deq)
            {
                freeDEQ(deq);
                deq = NULL;
                printf("Freed!\n");
            }
            break;
        case 0:
            break;
        default:
            printf("Invalid!\n");
        }
    } while (choice != 0);
}

void circularQueueMenu(void)
{
    int choice, position;
    char regNum[20];
    Equipment eq, dequeued;
    Equipment *eqPtr;
    CircularQNode *found;
    do
    {
        printf("\n========== CIRCULAR QUEUE ==========\n1. Create CircQ\n2. Enqueue\n3. Dequeue\n4. Display\n5. Search Pos\n6. Search Val\n7. Del Pos\n8. Del Val\n9. Save to data.txt\n10. Load from data.txt\n11. Free Queue\n0. Back\nChoice: ");
        scanf("%d", &choice);
        switch (choice)
        {
        case 1:
            if (circularQ)
                freeCircularQ(circularQ);
            circularQ = createCircularQueue();
            printf("Created!\n");
            break;
        case 2:
            if (!circularQ)
                break;
            printf("Enter element:\n");
            eq = inputEquipment();
            enqueueCircular(circularQ, eq);
            break;
        case 3:
            if (!circularQ)
                break;
            dequeued = dequeueCircular(circularQ);
            if (strlen(dequeued.regNumber) > 0)
                printf("Dequeued: %s\n", dequeued.regNumber);
            break;
        case 4:
            if (circularQ)
                traverseCircularQ(circularQ);
            else
                printf("Not created!\n");
            break;
        case 5:
            if (!circularQ)
                break;
            printf("Position: ");
            scanf("%d", &position);
            eqPtr = peekCircularQ(circularQ, position);
            if (eqPtr)
                displayEquipment(*eqPtr);
            break;
        case 6:
            if (!circularQ)
                break;
            printf("Reg Number: ");
            scanf("%s", regNum);
            found = searchCircularQ(circularQ, regNum);
            if (found)
                displayEquipment(found->data);
            break;
        case 7:
            if (!circularQ)
                break;
            printf("Position: ");
            scanf("%d", &position);
            deleteCircularQByPos(circularQ, position);
            break;
        case 8:
            if (!circularQ)
                break;
            printf("Reg Number: ");
            scanf("%s", regNum);
            deleteCircularQByVal(circularQ, regNum);
            break;
        case 9:
            if (!circularQ)
                break;
            saveCircularQToText(circularQ);
            break;
        case 10:
            if (circularQ)
                freeCircularQ(circularQ);
            circularQ = loadCircularQFromText();
            break;
        case 11:
            if (circularQ)
            {
                freeCircularQ(circularQ);
                circularQ = NULL;
                printf("Freed!\n");
            }
            break;
        case 0:
            break;
        default:
            printf("Invalid!\n");
        }
    } while (choice != 0);
}

void priorityQueueMenu(void)
{
    int choice, position;
    char regNum[20];
    Equipment eq, dequeued;
    Equipment *eqPtr;
    PriorityQNode *found;

    do
    {
        printf("\n========== PRIORITY QUEUE (COMPANIES ONLY) ==========\n");
        printf("1. Enqueue New Company\n2. Dequeue (Oldest)\n3. Display\n");
        printf("4. Search Pos\n5. Search Val\n6. Del Pos\n7. Del Val\n");
        printf("8. Save to data.txt\n9. Load from data.txt\n10. Free PrioQ\n");
        printf("11. Extract Companies from Simple Q\n");
        printf("0. Back\nChoice: ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            if (!priorityQ)
            {
                priorityQ = createPriorityQueue();
            }
            printf("Enter COMPANY element (Owner Type must be 2):\n");
            eq = inputEquipment();
            enqueuePriority(priorityQ, eq);
            break;
        case 2:
            if (!priorityQ)
                break;
            dequeued = dequeuePriority(priorityQ);
            if (strlen(dequeued.regNumber) > 0)
                printf("Dequeued: %s (%s)\n", dequeued.regNumber, dequeued.ownerInfo);
            break;
        case 3:
            if (priorityQ)
                traversePriorityQ(priorityQ);
            else
                printf("Not created!\n");
            break;
        case 4:
            if (!priorityQ)
                break;
            printf("Position: ");
            scanf("%d", &position);
            eqPtr = peekPriorityQ(priorityQ, position);
            if (eqPtr)
                displayEquipment(*eqPtr);
            break;
        case 5:
            if (!priorityQ)
                break;
            printf("Reg Number: ");
            scanf("%s", regNum);
            found = searchPriorityQ(priorityQ, regNum);
            if (found)
                displayEquipment(found->data);
            break;
        case 6:
            if (!priorityQ)
                break;
            printf("Position: ");
            scanf("%d", &position);
            deletePriorityQByPos(priorityQ, position);
            break;
        case 7:
            if (!priorityQ)
                break;
            printf("Reg Number: ");
            scanf("%s", regNum);
            deletePriorityQByVal(priorityQ, regNum);
            break;
        case 8:
            if (!priorityQ)
                break;
            savePriorityQToText(priorityQ);
            break;
        case 9:
            if (priorityQ)
                freePriorityQ(priorityQ);
            priorityQ = loadPriorityQFromText();
            break;
        case 10:
            if (priorityQ)
            {
                freePriorityQ(priorityQ);
                priorityQ = NULL;
                printf("Freed!\n");
            }
            break;

        case 11:
            if (!simpleQ || isSimpleQEmpty(simpleQ))
            {
                printf("Simple Queue is empty!\n");
                break;
            }
            if (priorityQ)
                freePriorityQ(priorityQ);
            priorityQ = createPriorityQueue();

            while (!isSimpleQEmpty(simpleQ))
            {
                eq = dequeueSimple(simpleQ);
                enqueuePriority(priorityQ, eq);
            }
            printf("Done.\n");
            break;

        case 0:
            break;
        default:
            printf("Invalid!\n");
        }
    } while (choice != 0);
}

void fileManagementMenu(void)
{
    int choice;
    do
    {
        printf("\n========== FILE MANAGEMENT ==========\n1. Delete 'data.txt'\n0. Back\nChoice: ");
        scanf("%d", &choice);
        if (choice == 1)
        {
            deleteDataFile();
        }
    } while (choice != 0);
}

int main(void)
{
    int choice;
    do
    {
        printf("\n======================================================\n");
        printf("     STACK & QUEUE ADT - EQUIPMENT MANAGEMENT (C)     \n");
        printf("======================================================\n");
        printf("  1. STACK Operations\n  2. SIMPLE QUEUE\n  3. DOUBLE ENDED QUEUE\n");
        printf("  4. CIRCULAR QUEUE\n  5. PRIORITY QUEUE (Companies)\n  6. Delete data.txt\n  0. EXIT\n");
        printf("======================================================\nChoice: ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            stackMenu();
            break;
        case 2:
            simpleQueueMenu();
            break;
        case 3:
            deqMenu();
            break;
        case 4:
            circularQueueMenu();
            break;
        case 5:
            priorityQueueMenu();
            break;
        case 6:
            fileManagementMenu();
            break;
        case 0:
            printf("Exiting...\n");
            break;
        default:
            printf("Invalid!\n");
        }
    } while (choice != 0);

    if (mainStack)
        freeStack(mainStack);
    if (simpleQ)
        freeSimpleQ(simpleQ);
    if (deq)
        freeDEQ(deq);
    if (circularQ)
        freeCircularQ(circularQ);
    if (priorityQ)
        freePriorityQ(priorityQ);

    return 0;
}