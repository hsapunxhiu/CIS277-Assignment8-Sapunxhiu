#include "RoomDispatch.h"

#include <cstddef>
#include <utility>

// Add private comparison and iterative sift-down helpers here.
// Choose by request count, then location, then room ID.

namespace {
    
// Returns true if `a` should be dispatched before `b`.
bool higherPriority(const RoomLoad& a, const RoomLoad& b) {
    // by request first, then by location, then by room ID
    if (a.openRequests != b.openRequests) {
        return a.openRequests > b.openRequests;
    }
    if (a.room.location != b.room.location) {
        return a.room.location < b.room.location;
    }
    return a.room.id < b.room.id;
}

// Iteratively restores the max-heap property starting at `index`.
void siftDown(std::vector<RoomLoad>& heap, std::size_t index) {
    const std::size_t size = heap.size();

    while (true) {
        const std::size_t left = 2 * index + 1;
        if (left >= size) {
            break; // No children left; reached a leaf.
        }

        const std::size_t right = left + 1;
        std::size_t bestChild = left;
        if (right < size && higherPriority(heap[right], heap[left])) {
            bestChild = right;
        }

        if (!higherPriority(heap[bestChild], heap[index])) {
            break; // Current node already has >= priority than both children.
        }

        std::swap(heap[index], heap[bestChild]);
        index = bestChild;
    }
}

} // namespace


void buildRoomHeap(std::vector<RoomLoad>& rooms) {
    // TODO: work from the last parent back to the root.
    if (rooms.size() < 2) {
        return;
    }

    // Start at the last parent node and sift down back to the root.
    std::size_t index = (rooms.size() - 2) / 2;
    while (true) {
        siftDown(rooms, index);
        if (index == 0) {
            break;
        }
        --index;
    }
}

std::optional<RoomLoad> takeBusiest(std::vector<RoomLoad>& heap) {
    // TODO: remove and return the root, then repair the remaining heap.
    if (heap.empty()) {
        return std::nullopt;
    }

    RoomLoad busiest = std::move(heap.front());

    if (heap.size() == 1) {
        heap.pop_back();
        return busiest;
    }

    heap.front() = std::move(heap.back());
    heap.pop_back();
    siftDown(heap, 0);

    return busiest;
}
