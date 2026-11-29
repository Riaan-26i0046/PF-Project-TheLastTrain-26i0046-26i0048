#include "simulator.h"
#include "physics.h"
#include "switches.h"
#include "level.h"
#include "logger.h"
#include "viewer_iface.h"
#include "util.h"
#include <iostream>
#include <cstdio>
using namespace std;

void runSimulation(int& playerFloor, int& playerRoom,
                   int& energy, int& time, int& score,
                   char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,
                   bool objectives[NUM_OBJECTIVES], int& emergencyTripsLeft,
                   char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1],
                   char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                   int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR])
{
    char line[MAX_LINE_LEN],cmd[MAX_NAME_LEN],code[MAX_NAME_LEN];
    int a=0,b=0;
    char sym=' ';
    bool quit=false,ended=false;
    do
    {
        cout<<"Choose starting room (floor room): ";
        if(!cin.getline(line,MAX_LINE_LEN))return;
    }
	while(sscanf(line,"%d %d",&a,&b)!=2||!validateStartingRoom(a,b,horizontalConn));
    playerFloor=a;
    playerRoom=b;
    while(!quit&&!ended)
    {
        objectives[OBJ_LIFT2_ACTIVE]=objectives[OBJ_FUSE_INSTALLED]&&objectives[OBJ_LIFT_PASS];
        renderDashboard(playerFloor,playerRoom,energy,time,score,inventory,inventoryCount,emergencyTripsLeft);
        renderRoomDetails(playerFloor,playerRoom,roomEntities,entityCounts[playerFloor-1][playerRoom-1]);
        cout<<"> ";
        if(!cin.getline(line,MAX_LINE_LEN))break;
        trimWhitespace(line);
        if(sscanf(line,"%31s",cmd)!=1)continue;
        if(stringEquals(cmd,"move"))
        {
            if(sscanf(line,"%*s %d %d",&a,&b)==2)
            handleMoveCommand(a,b,playerFloor,playerRoom,energy,time,horizontalConn,inventory,inventoryCount,emergencyTripsLeft,objectives[OBJ_LIFT2_ACTIVE]);
            else cout<<"Usage: move <floor> <room>\n";
        }
        else if(stringEquals(cmd,"inspect"))
        handleInspectCommand(playerFloor,playerRoom,energy,time,roomEntities,entityCounts[playerFloor-1][playerRoom-1],objectives,score);
        else if(stringEquals(cmd,"collect"))
        {
            if(sscanf(line,"%*s %c",&sym)==1)
            {
                if(handleCollectCommand(sym,playerFloor,playerRoom,energy,time,score,roomEntities,entityCounts[playerFloor-1][playerRoom-1],inventory,inventoryCount,objectives)&&sym==ENT_EMERGENCY_CARD)
                emergencyTripsLeft=3;
            }
            else cout<<"Usage: collect <symbol>\n";
        }
        else if(stringEquals(cmd,"use"))
        {
            if(sscanf(line,"%*s %c",&sym)==1)
            handleUseCommand(sym,playerFloor,playerRoom,energy,time,score,inventory,inventoryCount,objectives);
            else cout<<"Usage: use <symbol>\n";
        }
        else if(stringEquals(cmd,"unlock"))
        {
            if(sscanf(line,"%*s %31s",code)==1)
            {
                if(handleUnlockCabinetCommand(code,playerFloor,playerRoom,objectives,score,roomEntities,entityCounts[playerFloor-1][playerRoom-1]))
                {energy-=1;time-=1;}
            }
            else cout<<"Usage: unlock <code>\n";
        }
        else if(stringEquals(cmd,"map"))renderAsciiBuilding(playerFloor,playerRoom);
        else if(stringEquals(cmd,"objectives"))renderObjectivesChecklist(objectives);
        else if(stringEquals(cmd,"save"))
        {
            if(saveGameStateToFile("out/savegame.txt",playerFloor,playerRoom,energy,time,score,inventory,inventoryCount,objectives,emergencyTripsLeft,roomEntities,entityCounts))
            cout<<"Game saved.\n";
            else cout<<"Could not save the game.\n";
        }
        else if(stringEquals(cmd,"load"))
        {
            if(loadGameStateFromFile("out/savegame.txt",playerFloor,playerRoom,energy,time,score,inventory,inventoryCount,objectives,emergencyTripsLeft,roomEntities,entityCounts))
            cout<<"Game loaded.\n";
            else cout<<"Could not load the saved game.\n";
        }
        else if(stringEquals(cmd,"help"))
        cout<<"Commands: move <f> <r> | inspect | collect <sym> | use <sym> | unlock <code> | map | objectives | save | load | quit\n";
        else if(stringEquals(cmd,"quit"))quit=true;
        else cout<<"Unknown command. Type help.\n";
        if(energy<0)energy=0;
        if(time<0)time=0;
        ended=checkEndConditions(energy,time,objectives);
    }
    if(ended)
    {
        bool victory=objectives[OBJ_MISSION_WON];
        objectives[OBJ_MISSION_FAILED]=!victory;
        if(victory)cout<<"MISSION COMPLETE! You made it onto the last train.\n";
        else cout<<"MISSION FAILED! You ran out of Energy or Time.\n";
        cout<<"Final score: "<<score<<"\n";
        writeGameSummaryReport("out/game_summary.txt",score,energy,time,objectives,victory);
    }
    else cout<<"Game quit.\n";
}

bool handleMoveCommand(int targetFloor, int targetRoom,
                       int& currentFloor, int& currentRoom,
                       int& energy, int& time,
                       const char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1],
                       const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount,
                       int& emergencyTripsLeft, bool lift2Operational)
{
    if(targetFloor<1||targetFloor>NUM_FLOORS||targetRoom<1||targetRoom>ROOMS_PER_FLOOR)
    {cout<<"Invalid room.\n";return false;}
    if(targetFloor==currentFloor&&targetRoom==currentRoom)
    {cout<<"You are already there.\n";return false;}

    if(targetFloor==currentFloor&&(targetRoom==currentRoom+1||targetRoom==currentRoom-1))
    {
        int c=currentRoom<targetRoom?currentRoom:targetRoom;
        char conn=horizontalConn[currentFloor-1][c-1];
        if(conn=='D')
        {energy-=2;time-=1;}
        else if(conn=='W')
        {energy-=3;time-=2;}
        else if(conn=='1')
        {energy-=4;time-=3;}
        else if(conn=='L')
        {
            bool hasKey=false;
            for(int k=0;k<inventoryCount;k++)
            if(inventory[k]=='<')hasKey=true;
            if(!hasKey)
            {cout<<"Master Key is required to unlock the door.\n";return false;}
            energy-=2;
            time-=1;
        }
        else if(conn=='#')
        {cout<<"That is a solid wall.\n";return false;}
        else
        {cout<<"You cannot go that way.\n";return false;}
        currentRoom=targetRoom;
        return true;
    }

    // stairs: F1-F2, F2-F3, F4-F5 (both ways), always room 1
    if(currentRoom==1&&targetRoom==1&&((currentFloor==1&&targetFloor==2)||(currentFloor==2&&targetFloor==1)||(currentFloor==2&&targetFloor==3)||(currentFloor==3&&targetFloor==2)||(currentFloor==4&&targetFloor==5)||(currentFloor==5&&targetFloor==4)))
    {
        energy-=2;
        time-=1;
        currentFloor=targetFloor;
        return true;
    }

    // lift 1: F1-F2 (both ways), room 2 or 3
    if(currentRoom==targetRoom&&(currentRoom==2||currentRoom==3)&&((currentFloor==1&&targetFloor==2)||(currentFloor==2&&targetFloor==1)))
    {
        energy-=4;
        time-=3;
        currentFloor=targetFloor;
        return true;
    }

    // lift 2: room 4 of floors 2, 4 and 5
    if(currentRoom==4&&targetRoom==4&&(currentFloor==2||currentFloor==4||currentFloor==5)&&(targetFloor==2||targetFloor==4||targetFloor==5))
    {
        if(!lift2Operational)
        {
            if(emergencyTripsLeft<1)
            {cout<<"Lift 2 is not working. Install the fuse and get the Lift Pass, or find the Emergency Access Card.\n";return false;}
            emergencyTripsLeft--;
            cout<<"Emergency trip used. Trips left: "<<emergencyTripsLeft<<"\n";
        }
        energy-=4;
        time-=3;
        currentFloor=targetFloor;
        return true;
    }

    cout<<"No direct connection to that room.\n";
    return false;
}

bool handleInspectCommand(int currentFloor, int currentRoom,
                          int& energy, int& time,
                          const char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                          int entityCount,
                          bool objectives[NUM_OBJECTIVES], int& score)
{
    if(currentFloor<1||currentFloor>NUM_FLOORS||currentRoom<1||currentRoom>ROOMS_PER_FLOOR)
    return false;
    energy-=1;
    time-=1;
    if(entityCount==0)cout<<"Nothing here.\n";
    for(int i=0;i<entityCount;i++)
    {
        const char* name="Unknown";
        char s=roomEntities[currentFloor-1][currentRoom-1][i];
        if(s=='<')name="Master Key";
        else if(s==')')name="Energy Pack";
        else if(s=='\\')name="Emergency Toolkit";
        else if(s=='4')
        {
            name="Clue digit 4";
            if(objectives[OBJ_CLUE_4]==false)
            {objectives[OBJ_CLUE_4]=true;score+=SCORE_CLUE_FOUND;}
        }
        else if(s=='2')
        {
            name="Clue digit 2";
            if(objectives[OBJ_CLUE_2]==false)
            {objectives[OBJ_CLUE_2]=true;score+=SCORE_CLUE_FOUND;}
        }
        else if(s=='7')
        {
            name="Clue digit 7";
            if(objectives[OBJ_CLUE_7]==false)
            {objectives[OBJ_CLUE_7]=true;score+=SCORE_CLUE_FOUND;}
        }
        else if(s=='*')name="Fuse";
        else if(s=='~')name="Cat";
        else if(s==';')name="Control Panel";
        else if(s=='(')name="Lift Pass";
        else if(s=='!')name="Injured Passenger";
        else if(s=='%')name="Medical Kit";
        else if(s=='$')name="Emergency Access Card";
        else if(s=='^')name="Cabinet / Train Key";
        else if(s=='@')name="Cat Carrier";
        else if(s=='&')name="Observation Token";
        cout<<s<<" - "<<name<<"\n";
    }
    return true;
}

bool handleCollectCommand(char itemSymbol, int currentFloor, int currentRoom,
                          int& energy, int& time, int& score,
                          char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                          int& entityCount,
                          char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,
                          bool objectives[NUM_OBJECTIVES])
{
    if(currentFloor<1||currentFloor>NUM_FLOORS||currentRoom<1||currentRoom>ROOMS_PER_FLOOR)
    return false;
    if(itemSymbol==';'||itemSymbol=='~'||itemSymbol=='!'||itemSymbol=='^'||itemSymbol=='4'||itemSymbol=='2'||itemSymbol=='7')
    {cout<<"That cannot be collected.\n";return false;}
    int idx=-1;
    for(int i=0;i<entityCount;i++)
    if(roomEntities[currentFloor-1][currentRoom-1][i]==itemSymbol)idx=i;
    if(idx==-1)
    {cout<<"That item is not in this room.\n";return false;}
    bool consumable=(itemSymbol==')'||itemSymbol=='\\'||itemSymbol=='&');
    if(!consumable&&inventoryCount>=MAX_INVENTORY_CAPACITY)
    {cout<<"Inventory is full.\n";return false;}
    energy-=1;
    time-=1;
    if(itemSymbol==')')energy+=BONUS_ENERGY_PACK;
    else if(itemSymbol=='\\')energy+=BONUS_EMERGENCY_TOOLKIT;
    else if(itemSymbol=='&')time+=BONUS_OBSERVATION_TOKEN;
    else
    {
        inventory[inventoryCount]=itemSymbol;
        inventoryCount++;
    }
    if(energy>MAX_ENERGY)energy=MAX_ENERGY;
    if(time>MAX_TIME)time=MAX_TIME;
    if(itemSymbol=='<')
    {objectives[OBJ_MASTER_KEY]=true;score+=SCORE_KEY_COLLECT;}
    else if(itemSymbol=='*')objectives[OBJ_FUSE_COLLECTED]=true;
    else if(itemSymbol=='(')
    {objectives[OBJ_LIFT_PASS]=true;score+=SCORE_LIFT_PASS;}
    else if(itemSymbol=='@')objectives[OBJ_CAT_CARRIER]=true;
    for(int i=idx;i<entityCount-1;i++)
    roomEntities[currentFloor-1][currentRoom-1][i]=roomEntities[currentFloor-1][currentRoom-1][i+1];
    entityCount--;
    roomEntities[currentFloor-1][currentRoom-1][entityCount]=ENT_NONE;
    cout<<"Collected "<<itemSymbol<<"\n";
    return true;
}

bool handleUseCommand(char itemSymbol, int currentFloor, int currentRoom,
                      int& energy, int& time, int& score,
                      char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,
                      bool objectives[NUM_OBJECTIVES])
{
    int pos=-1;
    for(int i=0;i<inventoryCount;i++)
    if(inventory[i]==itemSymbol)pos=i;
    if(itemSymbol!='^'&&pos==-1)
    {cout<<"You do not have that item.\n";return false;}
    if(itemSymbol=='*'&&currentFloor==3&&currentRoom==4)
    {
        objectives[OBJ_FUSE_INSTALLED]=true;
        score+=SCORE_INSTALL_FUSE;
        cout<<"Fuse installed!\n";
    }
    else if(itemSymbol=='@'&&currentFloor==3&&currentRoom==3)
    {
        objectives[OBJ_CAT_SECURED]=true;
        score+=SCORE_SECURE_CAT;
        cout<<"Cat secured!\n";
    }
    else if(itemSymbol=='%'&&currentFloor==4&&currentRoom==1)
    {
        objectives[OBJ_PASSENGER_RESCUED]=true;
        score+=SCORE_RESCUE_PASSENGER;
        cout<<"Passenger rescued!\n";
    }
    else if(itemSymbol=='^'&&currentFloor==5&&currentRoom==2)
    {
        if(!objectives[OBJ_TRAIN_KEY]||!objectives[OBJ_PASSENGER_RESCUED]||!objectives[OBJ_CAT_SECURED])
        {cout<<"You need the Train Key, the rescued passenger and the secured cat.\n";return false;}
        objectives[OBJ_TRAIN_PREPARED]=true;
        score+=SCORE_PREPARE_TRAIN;
        objectives[OBJ_MISSION_WON]=true;
        score+=SCORE_MISSION_VICTORY;
        energy-=1;
        time-=1;
        cout<<"Train prepared and boarded!\n";
        return true;
    }
    else
    {cout<<"That item cannot be used here.\n";return false;}
    for(int i=pos;i<inventoryCount-1;i++)
    inventory[i]=inventory[i+1];
    inventoryCount--;
    energy-=1;
    time-=1;
    return true;
}

bool handleUnlockCabinetCommand(const char* code, int currentFloor, int currentRoom,
                                bool objectives[NUM_OBJECTIVES], int& score,
                                char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                                int& entityCount)
{
    if(currentFloor!=5||currentRoom!=1)
    {cout<<"The cabinet is in F5-R1.\n";return false;}
    bool here=false;
    for(int i=0;i<entityCount;i++)
    if(roomEntities[currentFloor-1][currentRoom-1][i]==ENT_CABINET_TRAIN_KEY)here=true;
    if(!here)
    {cout<<"There is no cabinet here.\n";return false;}
    if(objectives[OBJ_CABINET_UNLOCKED])
    {cout<<"The cabinet is already open.\n";return false;}
    if(!verifyCabinetCode(code,objectives))
    {cout<<"Wrong code, or you have not found all clues yet.\n";return false;}
    objectives[OBJ_CABINET_UNLOCKED]=true;
    score+=SCORE_CABINET_UNLOCK;
    objectives[OBJ_TRAIN_KEY]=true;
    score+=SCORE_TRAIN_KEY;
    cout<<"Cabinet unlocked! You got the Train Key.\n";
    return true;
}

bool checkEndConditions(int energy, int time, const bool objectives[NUM_OBJECTIVES])
{
    if(objectives[OBJ_MISSION_WON]) return true;
    if(energy<=0 || time<=0) return true;
    return objectives[OBJ_MISSION_FAILED];
}