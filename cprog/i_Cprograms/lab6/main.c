#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "data_types.h"
#include "stack.h"
#include "queue.h"
#include "file_operations.h"

/* Global pointers */
Stack *mainStack = NULL;
SimpleQueue *simpleQ = NULL;
DoubleEndedQueue *deq = NULL;
CircularQueue *circularQ = NULL;
PriorityQueue *priorityQ = NULL;

void stackMenu()
{
    int choice, position;
    char regNum[20];
    char *filePath;
    Equipment eq, popped;
    Equipment *eqPtr;
    StackNode *found;

    do
    {
        printf("\n========== STACK OPERATIONS ==========\n");
        printf("1. Create Stack\n2. Push Element\n3. Pop Element\n4. Display Stack\n");
        printf("5. Search by Position\n6. Search by Value\n7. Delete by Position\n8. Delete by Value\n");
        printf("9. Save to Text\n10. Save to Binary\n11. Load from Text\n12. Load from Binary\n13. Free Stack\n0. Back\nChoice: ");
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
            filePath = readFilePath();
            saveStackToText(mainStack, filePath);
            free(filePath);
            break;
        case 10:
            if (!mainStack)
                break;
            filePath = readBinaryFilePath();
            saveStackToBinary(mainStack, filePath);
            free(filePath);
            break;
        case 11:
            filePath = readFilePath();
            if (mainStack)
                freeStack(mainStack);
            mainStack = loadStackFromText(filePath);
            free(filePath);
            break;
        case 12:
            filePath = readBinaryFilePath();
            if (mainStack)
                freeStack(mainStack);
            mainStack = loadStackFromBinary(filePath);
            free(filePath);
            break;
        case 13:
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
    char *filePath;
    Equipment eq, dequeued;
    Equipment *eqPtr;
    SimpleQNode *found;

    do
    {
        printf("\n========== SIMPLE QUEUE OPERATIONS ==========\n");
        printf("1. Create Queue\n2. Enqueue\n3. Dequeue\n4. Display\n");
        printf("5. Search by Position\n6. Search by Value\n7. Delete by Position\n8. Delete by Value\n");
        printf("9. Save Text\n10. Save Binary\n11. Load Text\n12. Load Binary\n13. Free\n0. Back\nChoice: ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            if (simpleQ)
                freeSimpleQ(simpleQ);
            simpleQ = createSimpleQueue();
            printf("Created!\n");
            break;
        case 2:
            if (!simpleQ)
            {
                printf("Create first!\n");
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
            filePath = readFilePath();
            saveSimpleQToText(simpleQ, filePath);
            free(filePath);
            break;
        case 10:
            if (!simpleQ)
                break;
            filePath = readBinaryFilePath();
            saveSimpleQToBinary(simpleQ, filePath);
            free(filePath);
            break;
        case 11:
            filePath = readFilePath();
            if (simpleQ)
                freeSimpleQ(simpleQ);
            simpleQ = loadSimpleQFromText(filePath);
            free(filePath);
            break;
        case 12:
            filePath = readBinaryFilePath();
            if (simpleQ)
                freeSimpleQ(simpleQ);
            simpleQ = loadSimpleQFromBinary(filePath);
            free(filePath);
            break;
        case 13:
            if (simpleQ)
            {
                freeSimpleQ(simpleQ);
                simpleQ = NULL;
                printf("Freed!\n");
            }
            break;
        case 0:
            break;
        }
    } while (choice != 0);
}

void deqMenu(void)
{
    int choice, position;
    char regNum[20];
    char *filePath;
    Equipment eq, deleted;
    Equipment *eqPtr;
    DEQNode *found;

    do
    {
        printf("\n========== DOUBLE ENDED QUEUE ==========\n");
        printf("1. Create DEQ\n2. Insert Front\n3. Insert Rear\n4. Delete Front\n5. Delete Rear\n6. Display\n");
        printf("7. Search Pos\n8. Search Val\n9. Del Pos\n10. Del Val\n");
        printf("11. Save Text\n12. Save Bin\n13. Load Text\n14. Load Bin\n15. Free\n0. Back\nChoice: ");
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
            filePath = readFilePath();
            saveDEQToText(deq, filePath);
            free(filePath);
            break;
        case 12:
            if (!deq)
                break;
            filePath = readBinaryFilePath();
            saveDEQToBinary(deq, filePath);
            free(filePath);
            break;
        case 13:
            filePath = readFilePath();
            if (deq)
                freeDEQ(deq);
            deq = loadDEQFromText(filePath);
            free(filePath);
            break;
        case 14:
            filePath = readBinaryFilePath();
            if (deq)
                freeDEQ(deq);
            deq = loadDEQFromBinary(filePath);
            free(filePath);
            break;
        case 15:
            if (deq)
            {
                freeDEQ(deq);
                deq = NULL;
                printf("Freed!\n");
            }
            break;
        case 0:
            break;
        }
    } while (choice != 0);
}

void circularQueueMenu(void)
{
    int choice, position;
    char regNum[20];
    char *filePath;
    Equipment eq, dequeued;
    Equipment *eqPtr;
    CircularQNode *found;

    do
    {
        printf("\n========== CIRCULAR QUEUE ==========\n");
        printf("1. Create CircQ\n2. Enqueue\n3. Dequeue\n4. Display\n");
        printf("5. Search Pos\n6. Search Val\n7. Del Pos\n8. Del Val\n");
        printf("9. Save Text\n10. Save Bin\n11. Load Text\n12. Load Bin\n13. Free\n0. Back\nChoice: ");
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
            filePath = readFilePath();
            saveCircularQToText(circularQ, filePath);
            free(filePath);
            break;
        case 10:
            if (!circularQ)
                break;
            filePath = readBinaryFilePath();
            saveCircularQToBinary(circularQ, filePath);
            free(filePath);
            break;
        case 11:
            filePath = readFilePath();
            if (circularQ)
                freeCircularQ(circularQ);
            circularQ = loadCircularQFromText(filePath);
            free(filePath);
            break;
        case 12:
            filePath = readBinaryFilePath();
            if (circularQ)
                freeCircularQ(circularQ);
            circularQ = loadCircularQFromBinary(filePath);
            free(filePath);
            break;
        case 13:
            if (circularQ)
            {
                freeCircularQ(circularQ);
                circularQ = NULL;
                printf("Freed!\n");
            }
            break;
        case 0:
            break;
        }
    } while (choice != 0);
}

void priorityQueueMenu(void)
{
    int choice, position, priority;
    char regNum[20];
    char *filePath;
    Equipment eq, dequeued;
    Equipment *eqPtr;
    PriorityQNode *found;

    do
    {
        printf("\n========== PRIORITY QUEUE ==========\n");
        printf("1. Create PrioQ\n2. Enqueue\n3. Dequeue\n4. Display\n");
        printf("5. Search Pos\n6. Search Val\n7. Del Pos\n8. Del Val\n");
        printf("9. Save Text\n10. Save Bin\n11. Load Text\n12. Load Bin\n13. Free\n0. Back\nChoice: ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            if (priorityQ)
                freePriorityQ(priorityQ);
            priorityQ = createPriorityQueue();
            printf("Created!\n");
            break;
        case 2:
            if (!priorityQ)
                break;
            printf("Enter element:\n");
            eq = inputEquipment();
            printf("Priority (lower=high): ");
            scanf("%d", &priority);
            enqueuePriority(priorityQ, eq, priority);
            break;
        case 3:
            if (!priorityQ)
                break;
            dequeued = dequeuePriority(priorityQ);
            if (strlen(dequeued.regNumber) > 0)
                printf("Dequeued: %s\n", dequeued.regNumber);
            break;
        case 4:
            if (priorityQ)
                traversePriorityQ(priorityQ);
            else
                printf("Not created!\n");
            break;
        case 5:
            if (!priorityQ)
                break;
            printf("Position: ");
            scanf("%d", &position);
            eqPtr = peekPriorityQ(priorityQ, position);
            if (eqPtr)
                displayEquipment(*eqPtr);
            break;
        case 6:
            if (!priorityQ)
                break;
            printf("Reg Number: ");
            scanf("%s", regNum);
            found = searchPriorityQ(priorityQ, regNum);
            if (found)
                displayEquipment(found->data);
            break;
        case 7:
            if (!priorityQ)
                break;
            printf("Position: ");
            scanf("%d", &position);
            deletePriorityQByPos(priorityQ, position);
            break;
        case 8:
            if (!priorityQ)
                break;
            printf("Reg Number: ");
            scanf("%s", regNum);
            deletePriorityQByVal(priorityQ, regNum);
            break;
        case 9:
            if (!priorityQ)
                break;
            filePath = readFilePath();
            savePriorityQToText(priorityQ, filePath);
            free(filePath);
            break;
        case 10:
            if (!priorityQ)
                break;
            filePath = readBinaryFilePath();
            savePriorityQToBinary(priorityQ, filePath);
            free(filePath);
            break;
        case 11:
            filePath = readFilePath();
            if (priorityQ)
                freePriorityQ(priorityQ);
            priorityQ = loadPriorityQFromText(filePath);
            free(filePath);
            break;
        case 12:
            filePath = readBinaryFilePath();
            if (priorityQ)
                freePriorityQ(priorityQ);
            priorityQ = loadPriorityQFromBinary(filePath);
            free(filePath);
            break;
        case 13:
            if (priorityQ)
            {
                freePriorityQ(priorityQ);
                priorityQ = NULL;
                printf("Freed!\n");
            }
            break;
        case 0:
            break;
        }
    } while (choice != 0);
}

void fileManagementMenu()
{
    int choice;
    char *filePath;
    do
    {
        printf("\n========== FILE MANAGEMENT ==========\n1. Check Exists\n2. Delete File\n0. Back\nChoice: ");
        scanf("%d", &choice);
        if (choice == 1)
        {
            filePath = readFilePath();
            printf(fileExists(filePath) ? "Exists!\n" : "Does not exist!\n");
            free(filePath);
        }
        else if (choice == 2)
        {
            filePath = readFilePath();
            deleteFile(filePath);
            free(filePath);
        }
    } while (choice != 0);
}

int main()
{
    int choice;
    do
    {
        printf("\n======================================================\n");
        printf("     STACK & QUEUE ADT - EQUIPMENT MANAGEMENT     \n");
        printf("======================================================\n");
        printf("  1. STACK Operations\n  2. SIMPLE QUEUE\n  3. DOUBLE ENDED QUEUE\n");
        printf("  4. CIRCULAR QUEUE\n  5. PRIORITY QUEUE\n  6. File Management\n  0. EXIT\n");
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