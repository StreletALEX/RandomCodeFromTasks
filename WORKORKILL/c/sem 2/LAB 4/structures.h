#ifndef STRUCTURES_H
#define STRUCTURES_H

typedef struct {
    int day;
    int month;
    int year;
} Date;

    typedef struct {
    int  owner_type; 
    char id_code[32];      
    char name[64];         
    char surname[64];      
} Owner;

typedef struct {
    int   reg_number;       
    char  equip_type[32];   
    char  brand[32];        
    char  color[24];        
    Date  last_inspection;  
    Owner owner;            
} Equipment;

#endif 
