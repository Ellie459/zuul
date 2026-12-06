#include "room.h"

int main(void) {
  vector<Room *> roomList;
  vector<Item *> inventory;
  Room *current;
  
  // Creating Rooms
  roomList.push_back(new Room("1-20 Lab", "All the cool people are hanging out here."));
  roomList.push_back(new Room("Hall", "Don't rush, don't be panic."));
  roomList.push_back(new Room("Cafe", "Something to drink?"));
  roomList.push_back(new Room("Computer Room", "A bug is always be with you."));
  roomList.push_back(new Room("Office", "You will be free!"));
  
  // Connecting Rooms each other
  roomList[0] -> setExit("NORTH", roomList[1]);
  roomList[1] -> setExit("SOUTH", roomList[0]);

  roomList[1] -> setExit("WEST",  roomList[2]);
  roomList[2] -> setExit("EAST",  roomList[1]);

  roomList[1] -> setExit("EAST",  roomList[3]);
  roomList[3] -> setExit("WEST",  roomList[1]);

  roomList[3] -> setExit("NORTH", roomList[4]);
  roomList[4] -> setExit("SOUTH", roomList[3]);

  // Items
  Item key = {"KEY", "A small brass key"};

  // Dropping Items
  roomList[0] -> dropItem(&key);
  
  // Set the Goal 
  roomList[4] -> setGoal(1);

  // Set Start point
  current = roomList[0];
  
  while (current -> isGoal() == 0) {
    char option[STRINGSIZE];

    current -> showMessage();
    current -> showItem();
    
    cout << endl;
    cout << "Commands:" << endl;
    cout << "\tNORTH SOUTH EAST WEST" << endl;
    cout << "\tPICK item" << endl;
    cout << "\tDROP item" << endl;
    cout << "\tINVENTORY" << endl;
    cout << "\tQUIT" << endl;
    cout << ">> ";
	    
    cin >> option;
    cout << endl;

    if (strcmp(option, "QUIT") == 0)
      {
	break;
      }
    else if ((strcmp(option, "NORTH") == 0)
	     || (strcmp(option, "SOUTH") == 0)
	     || (strcmp(option, "EAST") == 0)
	     || (strcmp(option, "WEST") == 0))
      {
	Room *nextRoom = current -> checkExit(option);
	if (nextRoom != NULL)
	  {
	    current = nextRoom;
	  }
	else
	  {
	    cout << "There is no exit on " << option << endl;
	  }
      }
    else if (strcmp(option, "INVENTORY") == 0)
      {
	if (inventory.size() > 0)
	  {
	    cout << "You have following items in the inventory." << endl;

	    for (int i = 0; i < inventory.size(); i++)
	      {
		cout << inventory[i] -> name << " : " << inventory[i] -> description << endl;
	      }
	  }
	else
	  {
	    cout << "You don't have any items in the inventory." << endl;
	  }
      }
    else if (strcmp(option, "PICK") == 0)
      {
	char itemName[STRINGSIZE];
	cin >> itemName;
	Item *newItem = current -> pickItem(itemName);

	if (newItem != (Item *)NULL)
	  {
	    inventory.push_back(newItem);
	  }
	else
	  {
	    cout << "There is no " << itemName << " in this room." << endl;
	  }
      }
    else if (strcmp(option, "DROP") == 0)
      {
	char itemName[STRINGSIZE];
	cin >> itemName;
	Item *newItem = (Item *)NULL;

	for (int i = 0; i < inventory.size(); i++)
	  {
	    if (strcmp(inventory[i] -> name, itemName) == 0)
	      {
		// Relese allocated region
		newItem = inventory[i];
		// Remove it
		inventory.erase(inventory.begin() + i);
		break;
	      }
	  }

	if (newItem != (Item *)NULL)
	  {
	    current -> dropItem(newItem);
	  }
	else
	  {
	    cout << "There is no " << itemName << " in the inventory." << endl;
	  }
      }
  }
  

  // You didn't reach the goal
  if (current -> isGoal() == 0)
    {
      cout << "You lose. You've collected " << inventory.size() << " items." << endl;
    }
  else if (inventory.size() < 5)
    {
      current -> showMessage();

      cout << "You've reached the goal, but you've collected only " << inventory.size() << " items." << endl;
    }
  else
    {
      current -> showMessage();
    
      cout << "You've reached the Goal and collected all items! Conguratulations!" << endl;
    }

  // Clearing inventory
  inventory.clear();

  // Removing all rooms
  for (size_t i = 0; i < roomList.size(); i++)
    {
      delete roomList[i];
    }
  
  cout << endl;

  return 0;
}
