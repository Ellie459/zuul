/*
  Ellie Goto
  12/06/2026
  This is zuul. You can move in and out from rooms and pick up items that exists in the room. You can also drop a item into a room.
  Your goal is to pick up all items from each rooms and then go to the meeting room. */

#include "room.h"

int main(void) {
  //introduces the game
  cout << "You are at a university." <<endl;
  cout <<"Your friends are expecting for you to come into the meeting room with 5 items (plushie, pizza, treasure box, rust remover, scissor) in your hand." <<endl;
  cout << "They will not want to see you not having all the items, so don't go into the meeting room if you don't have everything. good luck!" << endl;
  cout << endl;
  
  vector<Room *> roomList;
  vector<Item *> inventory;
  Room *current;
  
  // Creating Rooms // the number is for the roomList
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

  // Dropping Items into rooms
  roomList[2] -> dropItem(&plushie);
  roomList[8] -> dropItem(&treasurebox);
  roomList[11] -> dropItem(&pizza);
  roomList[14] -> dropItem(&scissor);
  roomList[15] -> dropItem(&rustremover);
  
  // Set the room goal
  roomList[13] -> setGoal(1);

  // Set Start point
  current = roomList[0];
  bool running = true;
  //starts the game
  while ((current -> isGoal() == 0) && (running == true)) {
    char option[STRINGSIZE];

    // couts the room's information and the items available
    current -> showMessage();
    current -> showItem();

    //couts all the commans that exists
    cout << endl;
    cout << "Commands:" << endl;
    cout << "\tNORTH SOUTH EAST WEST" << endl;
    cout << "\tPICK item" << endl;
    cout << "\tDROP item" << endl;
    cout << "\tINVENTORY" << endl;
    cout << "\tQUIT" << endl;
    cout << ">> ";

    //get user's command
    cin >> option;
    cout << endl;

    //if it was quit, it stopps the loop and then the game
    if (strcmp(option, "QUIT") == 0)
      {
	running = false;
      }

    // if it commanded once of the exits
    else if ((strcmp(option, "NORTH") == 0)
	     || (strcmp(option, "SOUTH") == 0)
	     || (strcmp(option, "EAST") == 0)
	     || (strcmp(option, "WEST") == 0))
      {
	//find the room connected to the selected exit
	Room *nextRoom = current -> checkExit(option);

	//go to the room
	if (nextRoom != NULL)
	  {
	    current = nextRoom;
	  }

	//if exit/room do not exist, it tells that it does not exist
	else
	  {
	    cout << "There is no exit on " << option << endl;
	  }
      }

    // if the user's command was INVENTORY
    else if (strcmp(option, "INVENTORY") == 0)
      {
	//if there was something in their inventory,
	//couts every single item and thier description
	if (inventory.size() > 0)
	  {
	    cout << "You have following items in the inventory." << endl;

	    for (int i = 0; i < inventory.size(); i++)
	      {
		cout << inventory[i] -> name << " : " << inventory[i] -> description << endl;
	      }
	  }
	//if user did not have any items in their inventory, it tells them that they do not have anything
	else
	  {
	    cout << "You don't have any items in the inventory." << endl;
	  }
      }

    //if the command was PICK
    else if (strcmp(option, "PICK") == 0)
      {
	//gets the name of the item that the user want to pick
	char itemName[STRINGSIZE];
	cin >> itemName;
	//searches for the item in the room
	Item *newItem = current -> pickItem(itemName);

	// if the item exists, it adds it into inventory
	if (newItem != (Item *)NULL)
	  {
	    inventory.push_back(newItem);
	  }
	// if item did not exists, it tells the user that there are no such item in the room
	else
	  {
	    cout << "There is no " << itemName << " in this room." << endl;
	  }
      }

    //if the command was DROP
    else if (strcmp(option, "DROP") == 0)
      {
	//gets the name of the item that user wants to drop
	char itemName[STRINGSIZE];
	cin >> itemName;
	Item *newItem = (Item *)NULL;

	bool found = false;

	//searches the item requested from user in the inventory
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

	//if item was found, release it into the room out from inventory
	if (newItem != (Item *)NULL)
	  {
	    current -> dropItem(newItem);
	  }

	//if not tell the user that no such item exists in the inventory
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
      cout << "Your fiends are ashamed at you." << endl;
    }
  // if you reached the goal but did not collect all items
  else if (inventory.size() < 5)
    {
      current -> showMessage();

      cout << "You've reached the goal, but you've collected only " << inventory.size() << " items." << endl;
      cout << "Your friends are disappointed at you." << endl;
    }
  //if you collected all items and went to the goal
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
