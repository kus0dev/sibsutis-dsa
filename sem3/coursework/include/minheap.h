#ifndef MINHEAP_H
#define MINHEAP_H

// one heap element: priority and vertex number
typedef struct minheap_item {
    int key;            // priority (distance)
    int value;          // vertex number
} minheap_item;

// min-heap of (key, value) pairs
typedef struct minheap {
    minheap_item *items;    // heap array
    int size;               // current number of elements
    int capacity;           // allocated capacity
} minheap;

// create an empty heap with initial capacity
minheap *minheap_create(int capacity);

// free all memory used by heap
void minheap_free(minheap *heap);

// insert a key-value pair, false on allocation error
_Bool minheap_push(minheap *heap, int key, int value);

// remove the minimum pair, false if the heap is empty
_Bool minheap_pop(minheap *heap, int *key, int *value);

#endif
