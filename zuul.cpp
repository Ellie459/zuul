#include "room.h"

int main(void) {
  
  vector<Room *> roomList;
  Room *current;
  
  roomList.push_back(new Room("1-20 Lab", "Cool people hanging out"));
  roomList.push_back(new Room("Hall", ""));
  roomList.push_back(new Room("Cafe", ""));
  roomList.push_back(new Room("Computer Room", ""));
  roomList.push_back(new Room("Office", ""));
  

  roomList[0] -> setExit("NORTH", roomList[1]);
  roomList[1] -> setExit("SOUTH", roomList[0]);

  roomList[1] -> setExit("WEST",  roomList[2]);
  roomList[2] -> setExit("EAST",  roomList[1]);

  roomList[1] -> setExit("EAST",  roomList[3]);
  roomList[3] -> setExit("WEST",  roomList[1]);

  roomList[3] -> setExit("NORTH", roomList[4]);
  roomList[4] -> setExit("SOUTH", roomList[3]);

  roomList[4] -> setGoal(1);

  // Set Start point
  current = roomList[0];
  
  while (current -> isGoal() == 0) {
    char option[STRINGSIZE];
    
    current -> showMessage();
    current -> showItem();

    cout << endl;
    cout << "Commands: " << endl;
    cout << "\tNORTTH SOUTH EAST WEST" << endl;
    cout << "\tTAKE item" << endl;
    cout << "\tDROP otem" << endl;
    cout << "\tINVENTORY" << endl;
    cout << "\tQUIT" << endl;
    cout << ">> " << endl;

    cin >> option;
    cout << endl;

    if (strcmp(option, "QUIT") == 0)
      {
	break;
      }
    else if (strcmp(option, "NORTH") == 0)
      {
      }
    else if (strcmp(option, "SOUTH") == 0)
      {
      }
    else if (strcmp(option, "EAST") == 0)
      {
      }
    else if (strcmp(option, "WEST") == 0)
      {
      }

  }

  if (current -> isGoal() != 0)
    {
      cout << "You've reached the Goal! Conguratulations!" << endl;
    }
  else
    {
      cout << "close... " << endl;
    }

  
  for (size_t i = 0; i < roomList.size(); i++)
    {
      delete roomList[i];
    }
  
  return 0;
}
