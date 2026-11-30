#include "room.h"

Room::Room(const char *newname)
{
  strcpy(name, newname);
  message[0] = '\0';
  item[0] = '\0';
  exits.clear();
}

Room::~Room()
{
}
      
