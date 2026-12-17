#include "CampusSort.h"

#include <iostream>
#include <string_view>

namespace
{
void printRooms(std::string_view label, const std::vector<RoomRecord>& rooms)
{
    std::cout << label << '\n';
    for (const RoomRecord& room : rooms)
    {
        std::cout << "  ID " << room.id << ": " << room.location << '\n';
    }
}
}

int main()
{
    std::vector<RoomRecord> rooms{
        {24, "Computer Lab"},
        {31, "Library"},
        {17, "Tutoring"},
        {10, "Library"},
        {11, "Cafeteria"}};

    printRooms("Before sorting:", rooms);
    sortRooms(rooms);
    printRooms("After sorting:", rooms);
}
