#ifndef ROOM_H
#define ROOM_H

#include <cstring>
#include <map>

using namespace std;

#define STRINGSIZE 80

//declares class room
class Room
{
  //protected variables
 protected:
  char name[STRINGSIZE];
  char message[STRINGSIZE];
  char item[STRINGSIZE];
  map<char[STRINGSIZE], Room*> exits;

 public:
  //Constructor room object with room name
  Room(const char *roomname);

  //Destructor
  virtual ~Room();
};

#endif
