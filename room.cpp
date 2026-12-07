#include "room.h"

//initializes a room object
Room::Room(const char *name, const char *flavor)
{
  strcpy(roomname,   name);
  strcpy(flavortext, flavor);
  goal = 0;

  //clears items and exits
  items.clear();
  exits.clear();
}

Room::~Room()
{
  // Clearing items
  items.clear();

  // Clear exits. Need loop to delete allocated region
  for (auto it = exits.begin(); it != exits.end(); ) {
    delete it -> first;
    it = exits.erase(it);
  }  
}

// couts the room's name, description, and the exits avaliable
void Room::showMessage(void)
{

  cout << endl;

  // cout the room name
  cout << "You are in the " << roomname << ".";

  // couts the description
  if (flavortext[0] != '\0')
    {
      cout << " " << flavortext;
    }
  cout << endl;


  // couts the exits that exist
  cout << "There are exits:" << endl;

  for (const auto& pair : exits) {
    cout << pair.first << endl;
    }
}


//adds exits to a room and connects to other rooms
void Room::setExit(const char *exitName, Room *next)
{
  char *p;
  
  p = new char[STRINGSIZE];
  // Copy
  strcpy(p, exitName);
  // Push
  exits[p] = next;
}


// searches for room and returns it to connect it
Room *Room::checkExit(char *exitName)
{
  return exits[exitName];
}


//sets if it is a room or a goal room
void Room::setGoal(int newgoal)
{
  goal = newgoal;
}

//returns the goal status of the room
int Room::isGoal(void)
{
  return goal;
}

//adds an item to a room
void Room::dropItem(Item *newItem)
{
  items.push_back(newItem);
}

//searches for item in a room and removes it
Item *Room::pickItem(const char *itemName)
{
  Item *releaseItem = NULL;

  //searches for the item in the room
  for (int i = 0; i < items.size(); i++)
    {
      if (strcmp(items[i] -> name, itemName) == 0)
	{
	  // Relese allocated region
	  releaseItem = items[i];
	  // Remove it
	  items.erase(items.begin() + i);
	}
    }
  return releaseItem;
}

//couts all the items existing in the room
void Room::showItem(void)
{

  //if item exits in the room
  if (items.size() > 0)
    {
      //if there was only 1 item
    if (items.size() == 1)
      {
	//couts that item
	cout << "There is a " << items[0] -> name << " here." << endl;
      }
    //if there was more
    else
      {
	//couts all of the items existing in this room
	cout << "There are ";
	for (int i = 0; i < items.size(); i++)
	  {
	    cout << " " << items[i];
	  }
	cout << endl;
      }
    }
  //couts this when there is no item in this room.
  else
    {
      cout << "No items in this room." << endl;
    }
}
