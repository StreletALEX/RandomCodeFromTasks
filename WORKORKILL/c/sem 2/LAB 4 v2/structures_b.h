#ifndef STRUCTURES_B_H
#define STRUCTURES_B_H

typedef union
{
    struct
    {
        unsigned int day : 5;   // 5 bits  1-31
        unsigned int month : 4; // 4 bits  1-12
        int year;
    };
} Date;

typedef union
{
    char id_code[32];
    struct
    {
        char name[64];
        char surname[64];
    };
} OwnerData;

typedef union
{
    struct
    {
        unsigned int owner_type : 1;
        OwnerData data;
    };
} Owner;

typedef union
{
    struct
    {
        int reg_number;
        char equip_type[32];
        char brand[32];
        char color[24];
        Date last_inspection;
        Owner owner;
    };
} Equipment;

#endif