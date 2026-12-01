#include "room.h"

Room::Room(const char *newname)
{
  strcpy(name, newname);
  goal = 0;
  message[0] = '\0';
  items.clear();
  exits.clear();
}

Room::~Room()
{}

void Room::setMessage(const char *newmessage) {
  strcpy(message, newmessage);
}

void Room::showMessage(void) {
  if (message[0] != '\0') {
    cout << "Here is " << message << endl;
  }

  cout << "There are exits:" << endl;

  for (const auto& pair : exits) {
    std::cout << "\t" << pair.first << std::endl;
    }
}
  
void Room::setExit(const char *exitName, Room *next) {
  char *p;
  
  p = new char[STRINGSIZE];
  // Copy
  strcpy(p, exitName);
  // Push
  exits[p] = next;
}

void Room::setGoal(int newgoal) {
  goal = newgoal;
}

int Room::isGoal(void) {
  return goal;
}

void Room::dropItem(const char *newitem) {
  char *p;

  // Allocate new area
  p = new char[STRINGSIZE];
  // Copy
  strcpy(p, newitem);
  // Push
  items.push_back(p);
}

void Room::pickItem(const char *newitem) {

  for (int i = 0; i < items.size(); i++)
    {
      if (strcmp(items[i], newitem) == 0)
	{
	  // Relese allocated region
	  delete items[i];
	  // Remove it
	  items.erase(items.begin() + i);
	}
    }
}

void Room::showItem(void) {

  if (items.size() > 0) {
    cout << "Items ";

    for (int i = 0; i < items.size(); i++)
      {
	cout << " " << items[i] << endl;
      }
    cout << endl;

  } else {
    cout << "No items in this room" << endl;
  }
}
