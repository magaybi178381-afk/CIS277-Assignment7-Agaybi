#include "CampusSort.h"

#include <iostream>
#include <string>

namespace
{
int failures = 0;

std::string describe(const std::vector<RoomRecord>& rooms)
{
    std::string text = "[";
    for (const RoomRecord& room : rooms)
    {
        if (text.size() > 1)
        {
            text += ", ";
        }
        text += std::to_string(room.id) + " \"" + room.location + "\"";
    }
    return text + "]";
}
