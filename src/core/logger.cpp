#include "logger.h"
#include "util.h"
#include <fstream>
#include <iostream>
#include <string>
using namespace std;

bool saveGameStateToFile(const char* filename,int playerFloor, int playerRoom,int energy, int time, int score,
                         const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount,
                         const bool objectives[NUM_OBJECTIVES], int emergencyTripsLeft,
                         const char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                         const int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR])
{
    ofstream file(filename);
    if(!file)return false;
    file<<"PlayerFloor "<<playerFloor<<"\n";
    file<<"PlayerRoom "<<playerRoom<<"\n";
    file<<"Energy "<<energy<<"\n";
    file<<"Time "<<time<<"\n";
    file<<"Score "<<score<<"\n";
    file<<"EmergencyTrips "<<emergencyTripsLeft<<"\n";
    file<<"InventoryCount "<<inventoryCount<<"\n";
    file<<"Inventory";
    for(int i=0;i<inventoryCount && i<MAX_INVENTORY_CAPACITY;i++)
    file<<" "<<inventory[i];
    file<<"\n";
    file<<"Objectives";
    for(int i=0;i<NUM_OBJECTIVES;i++)
    file<<" "<<(objectives[i]? 1:0);
    file<<"\n";
    for(int f=0;f<NUM_FLOORS;f++)
    {
        for(int r=0;r<ROOMS_PER_FLOOR;r++)
        {
            file<<"Room "<<f+1<<" "<<r+1<<" "<<entityCounts[f][r];
            for(int k=0;k<entityCounts[f][r] && k<MAX_ENTITIES_PER_ROOM;k++)
            file<<" "<<roomEntities[f][r][k];
            file<<"\n";
        }
    }
    return file.good();
}

bool loadGameStateFromFile(const char* filename,int& playerFloor, int& playerRoom,int& energy, int& time, int& score,
                           char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,
                           bool objectives[NUM_OBJECTIVES], int& emergencyTripsLeft,
                           char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                           int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR])
{
    ifstream file(filename);
    if(!file)return false;
    string label;
    int v[7];
    const char* names[7]={"PlayerFloor","PlayerRoom","Energy","Time","Score","EmergencyTrips","InventoryCount"};
    for(int i=0;i<7;i++)
    {
        file>>label>>v[i];
        if(!file || label!=names[i]) return false;
    }
    if(v[0]<1||v[0]>NUM_FLOORS)             return false;
    if(v[1]<1||v[1]>ROOMS_PER_FLOOR)        return false;
    if(v[2]<0||v[2]>MAX_ENERGY)             return false;
    if(v[3]<0||v[3]>MAX_TIME)               return false;
    if(v[4]<0)                              return false;
    if(v[5]<0||v[5]>3)                      return false;
    if(v[6]<0||v[6]>MAX_INVENTORY_CAPACITY) return false;

    char tempInv[MAX_INVENTORY_CAPACITY];
    file>>label;
    if(label!="Inventory")                  return false;
    for(int i=0;i<v[6];i++)
    {
        file>>tempInv[i];
        if(!file)
		return false;
    }

    bool tempObj[NUM_OBJECTIVES];
    int flag;
    file>>label;
    if(label!="Objectives")
	return false;
    for(int i=0;i<NUM_OBJECTIVES;i++)
    {
        file>>flag;
        if(!file || (flag!=0&&flag!=1))
		return false;
        tempObj[i]=(flag==1);
    }

    char tempEnt[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM];
    int tempCount[NUM_FLOORS][ROOMS_PER_FLOOR];
    int ff,rr,cnt;
    for(int f=0;f<NUM_FLOORS;f++)
    {
        for(int r=0;r<ROOMS_PER_FLOOR;r++)
        {
            file>>label>>ff>>rr>>cnt;
            if(!file||label!="Room"||ff!=f+1||rr!=r+1||cnt<0||cnt>MAX_ENTITIES_PER_ROOM)
			return false;
            for(int k=0;k<MAX_ENTITIES_PER_ROOM;k++)
            tempEnt[f][r][k]=ENT_NONE;
            for(int k=0;k<cnt;k++)
            {
                file>>tempEnt[f][r][k];
                if(!file)
				return false;
            }
            tempCount[f][r]=cnt;
        }
    }

    // file is fine, now copy everything into the game
    playerFloor=v[0];
    playerRoom=v[1];
    energy=v[2];
    time=v[3];
    score=v[4];
    emergencyTripsLeft=v[5];
    inventoryCount=v[6];
    for(int i=0;i<MAX_INVENTORY_CAPACITY;i++)
    inventory[i]=(i<inventoryCount)?tempInv[i]:ENT_NONE;
    for(int i=0;i<NUM_OBJECTIVES;i++)
    objectives[i]=tempObj[i];
    for(int f=0;f<NUM_FLOORS;f++)
    {
        for(int r=0;r<ROOMS_PER_FLOOR;r++)
        {
            entityCounts[f][r]=tempCount[f][r];
            for(int k=0;k<MAX_ENTITIES_PER_ROOM;k++)
            roomEntities[f][r][k]=tempEnt[f][r][k];
        }
    }
    return true;
}

void writeGameSummaryReport(const char* filename,int score, int remainingEnergy, int remainingTime,
                            const bool objectives[NUM_OBJECTIVES], bool victory)
{
    ofstream file(filename);
    if(!file)
    {cout<<"Could not write the summary report.\n";
	return;}
    const char* names[NUM_OBJECTIVES]={"OBJ_MASTER_KEY","OBJ_CLUE_4","OBJ_CLUE_2","OBJ_CLUE_7","OBJ_CABINET_UNLOCKED",
                                    "OBJ_TRAIN_KEY","OBJ_FUSE_COLLECTED","OBJ_FUSE_INSTALLED","OBJ_LIFT_PASS","OBJ_LIFT2_ACTIVE",
                                    "OBJ_PASSENGER_RESCUED","OBJ_CAT_CARRIER","OBJ_CAT_SECURED","OBJ_TRAIN_PREPARED","OBJ_MISSION_WON","OBJ_MISSION_FAILED"};
    if(victory)
    file<<"You win.\n";
    else
    file<<"You lose.\n";
    file<<"Your score is: "<<score<<"/520\n";
    file<<"Energy left is: "<<remainingEnergy<<"\n";
    file<<"Time left is: "<<remainingTime<<"\n";
    for(int i=0;i<NUM_OBJECTIVES;i++)
    {
        file<<"Objective "<<i<<" ("<<names[i]<<"): ";
        if(objectives[i])
        file<<"done\n";
        else
        file<<"not done\n";
    }
}