#include<cstdlib>
#include<fstream>
#include<cstring>
#include "level.h"
#include "util.h"

using namespace std;

const char* getEntityName(char entitySymbol)
{
    if (entitySymbol == '<')
       return "Master Key";
    if (entitySymbol == ')')
       return "Energy Pack";
    if (entitySymbol == '\\')
       return "Emergency Toolkit";
    if (entitySymbol == '4')
       return "Clue Digit 4";
    if (entitySymbol == '*')
       return "Fuse";
    if (entitySymbol == '~')
       return "Cat";
    if (entitySymbol == ';')
       return "Control Panel";
    if (entitySymbol == '(')
       return "Lift Pass";
    if (entitySymbol == '!')
       return "Injured Passenger";
    if (entitySymbol == '%')
       return "Medical Kit";
    if (entitySymbol == '$')
       return "Emergency Access Card";
    if (entitySymbol == '2')
       return "Clue Digit 2";
    if (entitySymbol == '7')
       return "Clue Digit 7";
    if (entitySymbol == '^')
       return "Cabinet";
    if (entitySymbol == '@')
       return "Cat Carrier";
    if (entitySymbol == '&')
       return "Observation Token";
    
    return "Unknown Item";
}

bool validateStartingRoom(int startFloor, int startRoom,
                          const char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1])
{
    if (startFloor > NUM_FLOORS || startFloor < 1 || startRoom > ROOMS_PER_FLOOR || startRoom < 1)
       return false;

    bool exist = false;
    if (startRoom > 1)
    {
       if (horizontalConn[startFloor-1][startRoom -2] != '#' && horizontalConn[startFloor-1][startRoom -2]!= CONN_NONE) 
           exist = true;
    }

    if (startRoom < ROOMS_PER_FLOOR )
    { 
       if (horizontalConn[startFloor-1][startRoom-1] != '#' && horizontalConn[startFloor-1][startRoom-1]!= CONN_NONE)
           exist = true;
    }   
       return exist;
    
}

bool loadBuildingMap(const char* filename,
                     char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1],
                     char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                     int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR])
{

  for (int i=0; i<NUM_FLOORS; i++)
   {  
      for (int j=0; j<ROOMS_PER_FLOOR-1; j++)
         horizontalConn[i][j]=CONN_NONE;
   
      for (int j=0; j<ROOMS_PER_FLOOR; j++)
      { 
         entityCounts[i][j]=0;
         for (int k=0; k<MAX_ENTITIES_PER_ROOM; k++)
             roomEntities[i][j][k]=ENT_NONE;
      }
   }
  
   ifstream myfile(filename);
   if (!myfile)
      return false;

   char line[MAX_LINE_LEN];
   int total_floors = 0;
   int floor_index = -1;
   bool read_entities = false;

   while (myfile.getline(line,MAX_LINE_LEN)) 
     {  
        int len = strlen(line);
        for (int i= len-1; i>=0; i--)
        { 
         if(line[i]=='\r' || line[i]=='\n')
           {
              line[i] ='\0';
              len --;
           }
         else
            break;
        }

      if (read_entities ==1)
      {
         int start = 9;
         for (int j = 0; j < ROOMS_PER_FLOOR; j++)
         {
            int count = 0;
            for (int pos = start; pos < start + 11 && pos < len; pos++)
            {
               char item = line[pos];
               if (item != ' ')
               {
                  if (count < MAX_ENTITIES_PER_ROOM)
                  {
                     roomEntities[floor_index][j][count] = item;
                     count++;
                  }
               }
            }
            entityCounts[floor_index][j] = count;
            start += 12;
         }
         read_entities = false;
      }

      bool Header = false;
      if (len > 12)
      {
         if (line[10] == 'F' && line[12] == '-')
            Header = true;
      }

      if (Header ==1)
      {
         int floor = line[11] -'0';
         if (floor >= 1 && floor <= NUM_FLOORS)
         {
            floor_index = floor - 1;
            total_floors++;
            read_entities = true;

         for (int j = 0; j < ROOMS_PER_FLOOR - 1; j++)
            {
               int col = 20 + (j * 12);
               if (col < len)
               {
                  char symbol = line[col];
                  if (symbol =='D' || symbol =='W' || symbol =='L' || symbol =='#')
                     horizontalConn[floor_index][j] = symbol;
               }
            }
         }
      }
   }
   myfile.close();

   if (total_floors ==NUM_FLOORS)
      return true;
   return false; 
}

bool loadInitialState(const char* filename,
                      int& playerFloor, int& playerRoom,
                      int& energy, int& time, int& score,
                      char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,
                      bool objectives[NUM_OBJECTIVES], int& emergencyTripsLeft)
{
   (void)playerFloor;
   (void)playerRoom;
   (void)inventory;

   energy =INITIAL_ENERGY;
   time =INITIAL_TIME;
   score =INITIAL_SCORE;
   inventoryCount = 0;
   emergencyTripsLeft = 0;

   for (int i = 0; i < NUM_OBJECTIVES; i++)
      objectives[i] = false;

   ifstream myfile(filename);
   if (!myfile)
     return false;

   char line[MAX_LINE_LEN];
   while (myfile.getline(line, MAX_LINE_LEN))
    {
      int len = strlen(line);
      for (int i= len-1; i>=0; i--)
      {
      
         if(line[i]=='\r' || line[i]=='\n')
            {
              line[i] ='\0';
              len --;
            }
         else 
              break;
      }
         if (line[0] =='\0')
            continue;

      int colon = -1;
      for (int i = 0; i < len; i++)
      {
         if (line[i] == ':')
         {
            colon = i;
            break;
         }
      }
      if (colon == -1 || colon + 2 > len)
         continue;

      line[colon] ='\0';
      char* val = line + colon + 2;

      if (strcmp(line, "INITIAL_ENERGY") == 0)
         energy = atoi(val);
      else if (strcmp(line, "INITIAL_TIME") == 0)
         time = atoi(val);
      else if (strcmp(line, "INITIAL_SCORE") == 0)
         score = atoi(val);
      else if (strcmp(line, "PASSENGER_RESCUED") == 0 && strcmp(val, "YES") == 0)
         objectives[OBJ_PASSENGER_RESCUED] = true;
      else if (strcmp(line, "CAT_RESCUED") == 0 && strcmp(val, "YES") == 0)
         objectives[OBJ_CAT_SECURED] = true;
      else if (strcmp(line, "CABINET_UNLOCKED") == 0 && strcmp(val, "YES") == 0)
         objectives[OBJ_CABINET_UNLOCKED] = true;
      else if (strcmp(line, "TRAIN_KEY_COLLECTED") == 0 && strcmp(val, "YES") == 0)
         objectives[OBJ_TRAIN_KEY] = true;
      else if (strcmp(line, "FUSE_INSTALLED") == 0 && strcmp(val, "YES") == 0)
         objectives[OBJ_FUSE_INSTALLED] = true;
      else if (strcmp(line, "LIFT_PASS_COLLECTED") == 0 && strcmp(val, "YES") == 0)
         objectives[OBJ_LIFT_PASS] = true;
      else if (strcmp(line, "TRAIN_PREPARED") == 0 && strcmp(val, "YES") == 0)
         objectives[OBJ_TRAIN_PREPARED] = true;
      }

   myfile.close();

   if (energy < 0)
      energy = 0;
   else if (energy > MAX_ENERGY)
      energy = MAX_ENERGY;

   if (time < 0)
      time = 0;
   else if (time > MAX_TIME)
      time = MAX_TIME;

   if (score < 0)
      score = 0;

   return true;
}