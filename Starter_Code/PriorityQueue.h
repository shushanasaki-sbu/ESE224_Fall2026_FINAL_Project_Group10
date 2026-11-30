#ifndef PRIORITYQUEUE_H
#define PRIORITYQUEUE_H


template <typename T>
class PriorityQueue
{
private:
    int capacity;      // size of the array
    int count;         // elements currently in the heap
    T* data;           // the heap array

    void grow()        // double the array when it is full
    {
        T* bigger = new T[capacity * 2];
        for (int i = 0; i < count; i++)
            bigger[i] = data[i];
        delete[] data;
        data = bigger;
        capacity *= 2;
    }

    void siftUp(int i)       // move a new element up while it beats its parent
    {
        T item = data[i];
        while (i > 0) {
            int parent = (i - 1) / 2;
            if (!(data[parent] < item)) break;
            data[i] = data[parent];
            i = parent;
        }
        data[i] = item;
    }

    void siftDown(int i)     // move the root down while a child beats it
    {
        T item = data[i];
        while (true) {
            int left = 2 * i + 1;
            if (left >= count) break;
            int right = left + 1;
            int big = (right < count && data[left] < data[right]) ? right : left;
            if (!(item < data[big])) break;
            data[i] = data[big];
            i = big;
        }
        data[i] = item;
    }

public:
    PriorityQueue(int initialCapacity = 16)
        : capacity(initialCapacity > 0 ? initialCapacity : 1), count(0), data(nullptr)
    {
        data = new T[capacity];
    }

    ~PriorityQueue() { delete[] data; }

   
    PriorityQueue(const PriorityQueue&) = delete;
    PriorityQueue& operator=(const PriorityQueue&) = delete;

    void push(const T& value)          // O(log n)
    {
        if (count == capacity) grow();
        data[count] = value;
        siftUp(count);
        count++;
    }

    bool pop(T& out)                   // removes the largest; O(log n)
    {
        if (count == 0) return false;
        out = data[0];
        count--;
        if (count > 0) {
            data[0] = data[count];
            siftDown(0);
        }
        return true;
    }

    bool peek(T& out) const
    {
        if (count == 0) return false;
        out = data[0];
        return true;
    }

    bool isEmpty() const { return count == 0; }
    int size() const { return count; }
};

#endif