#include "room.h"
#include <vector>

int main(void)
{
  vector<Room *> roomList;

  roomList.push_back(new Room("1-20 lab"));
  roomList.push_back(new Room("hall"));

  for (size_t i = 0; i < roomList.size(); i++)
    {
      delete roomList[i];
    }

  return 0;
}
