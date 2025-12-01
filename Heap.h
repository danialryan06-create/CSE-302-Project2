#ifndef HEAP_H
#define HEAP_H
#include <vector>
#include <iostream>
using namespace std;

struct Team {
    string teamID;
    int wins;
    int attendance;
};

class Heap {
private:
    vector<Team> items;

    void heapifyUp(int index) {
        while (index > 0) {
            int parent = (index - 1) / 2;

            if (items[index].wins > items[parent].wins) {
                swap(items[index], items[parent]);
                index = parent;
            } else {
                break;
            }
        }
    }

    void heapifyDown(int index) {
        int size = items.size();
        while (true) {
            int left = 2 * index + 1;
            int right = 2 * index + 2;
            int largest = index;

            if (left < size && items[left].wins > items[largest].wins)
                largest = left;
            if (right < size && items[right].wins > items[largest].wins)
                largest = right;

            if (largest != index) {
                swap(items[index], items[largest]);
                index = largest;
            } else break;
        }
    }

public:
    void insert(const Team& t) {
        items.push_back(t);
        heapifyUp(items.size() - 1);
    }

    bool empty() const {
        return items.empty();
    }

    Team extractMax() {
        Team maxItem = items[0];
        items[0] = items.back();
        items.pop_back();
        heapifyDown(0);
        return maxItem;
    }
};

#endif
