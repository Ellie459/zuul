#include "room.h"

int main(void) {

  vector<Room *> roomList;
  Room *current;
  
  roomList.push_back(new Room("1-20 Lab"));
  roomList.push_back(new Room("Hall"));
  roomList.push_back(new Room("Cafe"));
  roomList.push_back(new Room("Computer Room"));
  roomList.push_back(new Room("Office"));
  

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
    
    current -> showMessage();
    current -> showItem();


  }
  
  cout << "You've reached the Goal! Conguratulations!" << endl;

  
  for (size_t i = 0; i < roomList.size(); i++)
    {
      delete roomList[i];
    }
  
  return 0;
}
