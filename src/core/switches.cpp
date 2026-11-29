#include "switches.h"
#include "util.h"

// Door lock mechanics, lifts, and cabinet verification without structures

bool canUseLift1(int fromFloor, int toFloor)
{
    if (fromFloor <1 || toFloor >5)
       return false; 
    
    if (fromFloor >5 || toFloor <1)
       return false;

    if (fromFloor >=3  || toFloor >=3)
       return false;

    if (fromFloor == toFloor)
        return false;

    return true;
}

bool canUseLift2(int fromFloor, int toFloor, bool lift2Operational, int emergencyTripsLeft)
{
    if (fromFloor <1 || toFloor >5)
       return false; 
    
    if (fromFloor >5 || toFloor <1)
       return false;

    if (fromFloor ==1 || fromFloor ==3 || toFloor ==1 || toFloor ==3)
       return false;

    if (emergencyTripsLeft <=0 && lift2Operational ==0)
       return false;

    if (fromFloor == toFloor)
       return false;

    return true;
}

bool unlockFloor3Door(const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount)
{
    if (inventoryCount >MAX_INVENTORY_CAPACITY || inventoryCount <0)
       return false;

    if (inventoryCount==0)
       return false;

    for (int i=0; i< inventoryCount; i++)
    { 
       if (inventory[i] ==ENT_MASTER_KEY)
          return true;
    }
    return false;
}

bool installFuseControlPanel(char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,
                             bool objectives[NUM_OBJECTIVES], int& score)
{
    bool fuse =false;
     if (objectives[OBJ_FUSE_INSTALLED] ==1)
        return false;

    for (int i=0; i<inventoryCount; i++)
    { 
       if (inventory[i] ==ENT_FUSE)
          fuse =true;
          
    }

    if (fuse ==0)
       return false;

    for (int i = 0; i <inventoryCount; i++) 
    {
        if (inventory[i] == ENT_FUSE) 
        {
        for (int j = i; j < inventoryCount - 1; j++) 
            inventory[j] = inventory[j + 1];
        
        inventory[inventoryCount - 1] = '\0';
        inventoryCount--;
        break;
       }
    }

    objectives[OBJ_FUSE_INSTALLED] = true;
    score += SCORE_INSTALL_FUSE;
    return true;
}

bool verifyCabinetCode(const char* enteredCode, const bool objectives[NUM_OBJECTIVES])
{
    if (enteredCode == nullptr)
       return false;

    if (!objectives[OBJ_CLUE_2]  || !objectives[OBJ_CLUE_4]  || !objectives[OBJ_CLUE_7])
        return false;

    char match[]= "427";
    for (int i=0; match[i] !='\0'; i++)
       {
         if (enteredCode[i] != match[i])
            return false;
       }
     return enteredCode[3] =='\0';
}