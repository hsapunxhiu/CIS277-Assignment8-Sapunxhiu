#include "RoomDispatch.h"

#include <cassert>
#include <iostream>
#include <vector>

int main() {
    std::vector<RoomLoad> rooms{
        {{31, "Library"}, 5},
        {{10, "Library"}, 5},
        {{24, "Computer Lab"}, 5},
        {{42, "Advising"}, 9},
        {{15, "Computer Lab"}, 5}
    };

    const std::vector<RoomLoad> expected{
        {{42, "Advising"}, 9},
        {{15, "Computer Lab"}, 5},
        {{24, "Computer Lab"}, 5},
        {{10, "Library"}, 5},
        {{31, "Library"}, 5}
    };

    buildRoomHeap(rooms);

    for (std::size_t i = 0; i < expected.size(); ++i) {
        const auto next = takeBusiest(rooms);
        assert(next.has_value());

        std::cout << next->room.id << " | " << next->room.location
                  << " | " << next->openRequests << '\n';

        assert(next->room.id == expected[i].room.id);
        assert(next->room.location == expected[i].room.location);
        assert(next->openRequests == expected[i].openRequests);
    }

    assert(!takeBusiest(rooms).has_value());
    assert(rooms.empty());

    std::cout << "PASS: Tied-count dispatch order matched expected output.\n";
    return 0;
}
