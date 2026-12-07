// checks and define room_h
#ifndef ROOM_H
#define ROOM_H

#include <vector>
#include <cstring>
#include <iostream>
#include <map>

using namespace std;

#define STRINGSIZE	80

// To compare strings in the map
struct StringCompare {
    bool operator()(const char* a, const char* b) const {
        return std::strcmp(a, b) < 0;
    }
};

//stores the information of the item
typedef struct
{
    char name[STRINGSIZE];
    char description[STRINGSIZE];
} Item;

// declares class room
class Room
{
 // protected variables
 protected:
  char roomname[STRINGSIZE];
  int goal;
  char flavortext[STRINGSIZE];
  vector<Item *> items;
  map<char *, Room*, StringCompare> exits;
  
 public:
  // Constructor room object with room name
  Room(const char *name, const char *flavor);
  // Destructor
  virtual ~Room();

  void setGoal(int newgoal);
  int isGoal(void);

  void setExit(const char *exitName, Room *next);
  Room *checkExit(char *exitName);

  void showMessage(void);

  void dropItem(Item *newItem);
  Item *pickItem(const char *itemName);
  void showItem(void);
  
};

#endif
