#include "physics.h"
#include<iostream>
using namespace std;

// Vertical connection types (not defined in the provided state.h)
const char CONN_STAIRS = 'S';

void applyResourceDelta(int& energy, int& time, int deltaEnergy, int deltaTime)
{
    energy+=deltaEnergy;
    time+=deltaTime;
    if(energy<0) energy=0;
    if(energy>MAX_ENERGY) energy=MAX_ENERGY;
    if(time<0) time=0;
    if(time>MAX_TIME) time=MAX_TIME;
}

void applyScoreDelta(int& score, int deltaScore)
{
    score+=deltaScore;
    if(score<0) score=0;
}

bool isDirectlyConnected(int fromF, int fromR, int toF, int toR,
                         const char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR-1], char& outConnType)
{
    bool found=false;
    outConnType=CONN_NONE;

    for(int F=1;F<=NUM_FLOORS;F++)
    {
        for(int R=1;R<ROOMS_PER_FLOOR;R++)
        {
            if ((fromF==F && fromR==R && toF==F && toR==R+1) || (fromF==F && fromR==R+1 && toF==F && toR==R))
            {
            outConnType=horizontalConn[F-1][R-1];
            if(outConnType==CONN_DOOR || outConnType==CONN_WINDOW || outConnType==CONN_LOCKED_DOOR)
            found=true;
            }
        }
    }

    if(fromR==1 && toR==1 && ((fromF==1 && toF==2) || (fromF==2 && toF==1) || (fromF==2 && toF==3) || (fromF==3 && toF==2) || (fromF==4 && toF==5) || (fromF==5 && toF==4)))
    {
        outConnType=CONN_STAIRS;
        found=true;
    }
    else if(((fromF==1 && toF==2) || (fromF==2 && toF==1)) && (fromR==2 || fromR==3) && (toR==2 || toR==3))
    {
        outConnType=CONN_LIFT1;
        found=true;
    }
    else if(fromR==4 && toR==4 && fromF!=toF && (fromF==2 || fromF==4 || fromF==5) && (toF==2 || toF==4 || toF==5))
    {
        outConnType=CONN_LIFT2;
        found=true;
    }

    if(outConnType==CONN_DOOR) 
	cout<<"Connection type is door. You can go.\n";
    else if(outConnType==CONN_WINDOW) 
	cout<<"Connection type is window. You can go.\n";
    else if(outConnType==CONN_LOCKED_DOOR) 
	cout<<"Connection type is locked door. You require the master key.\n";
    else if(outConnType==CONN_SOLID_WALL) 
	cout<<"It is a wall. You cannot go.\n";
    else if(outConnType==CONN_STAIRS) 
	cout<<"Connection type is stairs.\n";
    else if(outConnType==CONN_LIFT1) 
	cout<<"Connection type is Lift 1.\n";
    else if(outConnType==CONN_LIFT2) 
	cout<<"Connection type is Lift 2. It needs the fuse and lift pass, or emergency trips.\n";
    else 
	cout<<"There is no connection.\n";

    return found;
}

bool canTraverse(int targetFloor, int targetRoom, char connType, const char inventory[MAX_INVENTORY_CAPACITY],
                 int inventoryCount, int emergencyTripsLeft, bool lift2Operational)
{
    if(targetFloor<1 || targetFloor>NUM_FLOORS || targetRoom<1 || targetRoom>ROOMS_PER_FLOOR)
    return false;

    if(connType==CONN_NONE || connType==CONN_SOLID_WALL)
    {
        cout<<"No, you cannot go. There is no passage.\n";
        return false;
    }
    else if(connType==CONN_LOCKED_DOOR)
    {
        cout << "There is a locked door.\n";
        if(hasItem(inventory,inventoryCount,ENT_MASTER_KEY))
        {
        cout<<"You can pass because you have the master key.\n";
        return true;
        }
        cout<<"The master key is not in your inventory.\n";
        return false;
    }
    else if(connType==CONN_LIFT2)
    {
        if(lift2Operational)
        {
            cout<<"Lift 2 is working. You can pass.\n";
            return true;
        }
        else if(emergencyTripsLeft>=1)
        {
            cout<<"You can pass because you have emergency trips.\n";
            return true;
        }
        else
		{
        cout<<"No, you cannot pass. It requires emergency trips or fuse installation.\n";
        return false;
		}
    }
    else if(connType==CONN_DOOR || connType==CONN_WINDOW || connType==CONN_STAIRS || connType==CONN_LIFT1)
    {
        cout<<"Yes, you can go.\n";
        return true;
    }
    else
    {
    cout<<"Direct connection does not exist.\n";
    return false;
	}
}

bool hasItem(const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount, char itemSymbol)
{
    for(int i=0;i<inventoryCount && i<MAX_INVENTORY_CAPACITY;i++)
    {
        if(inventory[i]==itemSymbol)
        return true;
    }
    return false;
}

bool addItem(char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount, char itemSymbol)
{
    if(inventoryCount>=MAX_INVENTORY_CAPACITY)
    {
        cout<<"Inventory is full.\n";
        return false;
    }
    inventory[inventoryCount]=itemSymbol;
    inventoryCount++;
    return true;
}

bool removeItem(char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount, char itemSymbol)
{
    for(int i=0;i<inventoryCount;i++)
    {
        if(inventory[i]==itemSymbol)
        {
            for (int j=i;j<inventoryCount-1;j++)
            inventory[j]=inventory[j+1];
            inventoryCount--;
            return true;
        }
    }
    return false;
}