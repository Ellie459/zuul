#include "room.h"

int main(void) {
  cout << "You are at a university." <<endl;
  cout <<"Your friends are expecting for you to come into the meeting room with 5 items (plushie, pizza, treasure box, rust remover, scissor) in your hand." <<endl;
  cout << "They will not want to see you not having all the items, so don't go into the meeting room if you don't have everything. good luck!" << endl;
  cout << endl;
  
  vector<Room *> roomList;
  vector<Item *> inventory;
  Room *current;
  
  // Creating Rooms
  roomList.push_back(new Room("Main enterance of University", "All the cool people are hanging out here.")); //0
  roomList.push_back(new Room("Campas coffee house", "People get coffee here.")); //1
  roomList.push_back(new Room("Lecture theatre", "You're professor is here.")); //2
  roomList.push_back(new Room("Computing lab", "A bug is always be with you.")); //3
  roomList.push_back(new Room("Computing Admin office", "A lot of technologies exist here")); //4
  roomList.push_back(new Room("North Hallway", "Don't run in this hallway!")); //5
  roomList.push_back(new Room("Bathroom", "You can wash your hands here.")); //6
  roomList.push_back(new Room("Main gym", "Basket ball people are hanging out here.")); //7
  roomList.push_back(new Room("Girl's locker room", "Smells like purfume here.")); //8
  roomList.push_back(new Room("Boy's Locker room", "No one is in here")); //9
  roomList.push_back(new Room("Court yard", "Some people are eating lunch here")); //10
  roomList.push_back(new Room("Cafeteria", "A lot of people are here. Everyone is eating lunch here.")); //11
  roomList.push_back(new Room("South Hallway", "You should not but can run in this hallway")); //12
  roomList.push_back(new Room("meeting room", "Be quiet! Professors are meeting here.")); //13
  roomList.push_back(new Room("custodian room", "A lot of equipment are here.")); //14
  roomList.push_back(new Room("Science class", "Chemistry kids are doing their lab here.")); //15

  
  // Connecting Rooms each other
  roomList[0] -> setExit("WEST", roomList[1]);
  roomList[0] -> setExit("EAST", roomList[2]);
  roomList[0] -> setExit("SOUTH", roomList[3]);

  roomList[1] -> setExit("EAST",  roomList[0]);

  roomList[2] -> setExit("WEST",  roomList[0]);

  roomList[3] -> setExit("NORTH", roomList[0]);
  roomList[3] -> setExit("EAST", roomList[4]);

  roomList[4] -> setExit("WEST", roomList[3]);
  roomList[4] -> setExit("SOUTH", roomList[5]);

  roomList[5] -> setExit("NORTH", roomList[4]);
  roomList[5] -> setExit("WEST", roomList[7]);
  roomList[5] -> setExit("SOUTH", roomList[10]);
  roomList[5] -> setExit("EAST", roomList[6]);

  roomList[6] -> setExit("WEST", roomList[5]);

  roomList[7] -> setExit("EAST", roomList[5]);
  roomList[7] -> setExit("SOUTH", roomList[9]);
  roomList[7] -> setExit("WEST", roomList[8]);

  roomList[8] -> setExit("EAST", roomList[7]);

  roomList[9] -> setExit("NORTH", roomList[7]);

  roomList[10] -> setExit("NORTH", roomList[5]);
  roomList[10] -> setExit("EAST", roomList[11]);
  roomList[10] -> setExit("SOUTH", roomList[12]);

  roomList[11] -> setExit("WEST", roomList[10]);

  roomList[12] -> setExit("NORTH", roomList[10]);
  roomList[12] -> setExit("WEST", roomList[13]);
  roomList[12] -> setExit("SOUTH", roomList[15]);
  roomList[12] -> setExit("EAST", roomList[14]);

  roomList[13] -> setExit("EAST", roomList[12]);

  roomList[14] -> setExit("WEST", roomList[12]);

  roomList[15] -> setExit("NORTH", roomList[12]);

  // Items
  Item plushie = {"PLUSHIE", "A bear stuffed animal"};
  Item scissor = {"SCISSOR", "A sharp scissor"};
  Item rustremover = {"RUSTREMOVER", "A chemical that removes rust"};
  Item treasurebox = {"TREASUREBOX", "A small box."};
  Item pizza = {"PIZZA", "It smells good."};

  // Dropping Items
  roomList[2] -> dropItem(&plushie);
  roomList[8] -> dropItem(&treasurebox);
  roomList[11] -> dropItem(&pizza);
  roomList[4] -> dropItem(&scissor);
  roomList[15] -> dropItem(&rustremover);
  
  // Set the Goal 
  roomList[13] -> setGoal(1);

  // Set Start point
  current = roomList[0];
  bool running = true;
  while ((current -> isGoal() == 0) && (running == true)) {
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
	running = false;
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

	bool found = false;
	for (int i = 0; i < inventory.size(); i++)
	  {
	    if (strcmp(inventory[i] -> name, itemName) == 0)
	      {
		// Relese allocated region
		newItem = inventory[i];
		// Remove it
		inventory.erase(inventory.begin() + i);
		found = true;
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
      cout << "Your fiends are disappointed at you." << endl;
    }
  else if (inventory.size() < 5)
    {
      current -> showMessage();

      cout << "You've reached the goal, but you've collected only " << inventory.size() << " items." << endl;
      cout << "Your friends are disappointed at you." << endl;
    }
  else if (inventory.size() == 5)
    {
      current -> showMessage();
    
      cout << "You've reached the Goal and collected all items! Conguratulations!" << endl;
      cout << "Your friends are proud of you." << endl;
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
