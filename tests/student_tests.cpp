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

bool sameRecords(const std::vector<RoomRecord>& a,
                 const std::vector<RoomRecord>& b)
{
    if (a.size() != b.size())
    {
        return false;
    }
    for (std::size_t i = 0; i < a.size(); ++i)
    {
        if (a[i].id != b[i].id || a[i].location != b[i].location)
        {
            return false;
        }
    }
    return true;
}

void check(const std::string& name,
           std::vector<RoomRecord> input,
           const std::vector<RoomRecord>& expected)
{
    sortRooms(input);
    const bool passed = sameRecords(input, expected);
    if (!passed)
    {
        ++failures;
    }
    std::cout << (passed ? "PASS " : "FAIL ") << name
              << "\n  expected: " << describe(expected)
              << "\n  actual:   " << describe(input) << '\n';
}
}

int main()
{
    check("five-record example",
          {{24, "Computer Lab"}, {31, "Library"}, {17, "Tutoring"},
           {10, "Library"}, {11, "Cafeteria"}},
          {{11, "Cafeteria"}, {24, "Computer Lab"}, {10, "Library"},
           {31, "Library"}, {17, "Tutoring"}});

    check("empty vector", {}, {});

    check("one room", {{5, "Gym"}}, {{5, "Gym"}});

    check("already sorted",
          {{1, "Art"}, {2, "Bookstore"}, {3, "Gym"}},
          {{1, "Art"}, {2, "Bookstore"}, {3, "Gym"}});

    check("reverse sorted",
          {{3, "Gym"}, {2, "Bookstore"}, {1, "Art"}},
          {{1, "Art"}, {2, "Bookstore"}, {3, "Gym"}});

    check("empty name, ID zero, repeats, case and spaces",
          {{9, "lab"}, {8, "Lab"}, {7, ""}, {100, "Lab"}, {0, ""},
           {6, " Lab"}, {20, "Lab"}},
          {{0, ""}, {7, ""}, {6, " Lab"}, {8, "Lab"}, {20, "Lab"},
           {100, "Lab"}, {9, "lab"}});

    std::cout << (failures == 0 ? "All tests passed." : "Some tests failed.")
              << '\n';
    return failures == 0 ? 0 : 1;
}
