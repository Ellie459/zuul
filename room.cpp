#include "room.h"

Room::Room(const char *name, const char *flavor)
{
  strcpy(roomname,   name);
  strcpy(flavortext, flavor);
  goal = 0;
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

void Room::showMessage(void)
{

  cout << endl;
  cout << "You are in the " << roomname << ".";

  if (flavortext[0] != '\0')
    {
      cout << " " << flavortext;
    }
  cout << endl;

  cout << "There are exits:" << endl;

  for (const auto& pair : exits) {
    std::cout << pair.first << std::endl;
    }
}
  
void Room::setExit(const char *exitName, Room *next)
{
  char *p;
  
  p = new char[STRINGSIZE];
  // Copy
  strcpy(p, exitName);
  // Push
  exits[p] = next;
}

Room *Room::checkExit(char *exitName)
{
  return exits[exitName];
}

void Room::setGoal(int newgoal)
{
  goal = newgoal;
}

int Room::isGoal(void)
{
  return goal;
}

void Room::dropItem(Item *newItem)
{
  items.push_back(newItem);
}

Item *Room::pickItem(const char *itemName)
{
  Item *releaseItem = NULL;

  for (int i = 0; i < items.size(); i++)
    {
      if (strcmp(items[i] -> name, itemName) == 0)
	{
	  // Relese allocated region
	  releaseItem = items[i];
	  // Remove it
	  items.erase(items.begin() + i);
	  break;
	}
    }
  return releaseItem;
}

void Room::showItem(void)
{
  if (items.size() > 0)
    {
    if (items.size() == 1)
      {
	cout << "There is a " << items[0] -> name << " here." << endl;
      }
    else
      {
	cout << "There are ";
	for (int i = 0; i < items.size(); i++)
	  {
	    cout << " " << items[i];
	  }
	cout << endl;
      }
    }
  else
    {
      cout << "No items in this room." << endl;
    }
}
