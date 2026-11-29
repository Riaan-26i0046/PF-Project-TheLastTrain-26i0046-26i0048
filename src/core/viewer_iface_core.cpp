#include <iostream>
#include "viewer_iface.h"
#include "util.h"
#include "level.h"
using namespace std;

void renderDashboard(int playerFloor, int playerRoom, int energy, int time, int score,
                     const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount,
                     int emergencyTripsLeft)
{
   printHeader("PLAYER STATUS");

   cout<< "Location: F" <<playerFloor << "-R" <<playerRoom <<endl;
   cout<< "Energy: " <<energy <<endl;
   cout<< "Time: " <<time <<endl;
   cout<< "Score: " <<score <<endl;
   cout<< "Emergency Trips Left: " <<emergencyTripsLeft <<endl;

   cout<< "Inventory: ";
   if (inventoryCount == 0)
   {
      cout<< "Empty" << endl;
   }
   else
   {
      for (int i = 0; i < inventoryCount; i++)
      {
         cout << getEntityName(inventory[i]);
         if (i < inventoryCount - 1)
            cout << ", ";
      }
      cout << endl;
   }
}
   
void renderRoomDetails(int floor, int room,
                       const char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                       int entityCount)
{
   if (floor < 1 || floor > NUM_FLOORS || room < 1 || room > ROOMS_PER_FLOOR ||
       entityCount < 0 || entityCount > MAX_ENTITIES_PER_ROOM)
   {
      cout<< "Invalid room details." <<endl;
      return;
   }

   cout<< "Location: F" <<floor << "-R" <<room <<endl;

   if (entityCount == 0)
   {
      cout<< "Nothing here" << endl;
   }
   else
   {
      cout<< "Items here:" <<endl;
      for (int i = 0; i < entityCount; i++)
      {
         cout<< getEntityName(roomEntities[floor - 1][room - 1][i]) << endl;
      }
   }
}

void renderAsciiBuilding(int playerFloor, int playerRoom)
{
   printHeader("BUILDING MAP");
   for (int floor = 5; floor >= 1; floor--)
   {
      cout<< "F" <<floor <<"  ";
      for (int room = 1; room <= 4; room++)
      {
         if (floor == playerFloor && room == playerRoom)
            cout<< "[P] ";
         else
            cout<< "[ ] ";
      }
      cout<< endl;
   }
   cout<< "P = You" <<endl;
}

void renderObjectivesChecklist(const bool objectives[NUM_OBJECTIVES])
{
   const char* names[NUM_OBJECTIVES] = 
   {
      "Master Key collected",
      "Clue 4 found",
      "Clue 2 found",
      "Clue 7 found",
      "Cabinet unlocked",
      "Train Key found",
      "Fuse collected",
      "Fuse installed",
      "Lift Pass collected",
      "Lift 2 active",
      "Passenger rescued",
      "Cat Carrier collected",
      "Cat secured",
      "Train prepared",
      "Mission passed",
      "Mission failed"
   };

   printHeader("OBJECTIVES");
   for (int i = 0; i < NUM_OBJECTIVES; i++)
   {
      if (objectives[i])
         cout<< "[X] " <<names[i] <<endl;
      else
         cout<< "[ ] " <<names[i] <<endl;
   }
}