#include <stdio.h>
#include <stdlib.h>
#include "minheap.h"

// swap two heap elements
static void minheap_swap(minheap *heap, int i, int j) {
    minheap_item tmp = *(heap->items + i);
    *(heap->items + i) = *(heap->items + j);
    *(heap->items + j) = tmp;
}

// sift up: restore heap property from idx upwards
static void minheap_sift_up(minheap *heap, int idx) {
    while (idx > 0) {
        int parent = (idx - 1) / 2;
        if ((*(heap->items + parent)).key > (*(heap->items + idx)).key) {
            minheap_swap(heap, parent, idx);
            idx = parent;
        } else {
            break;
        }
    }
}

// sift down: restore heap property from idx downwards
static void minheap_sift_down(minheap *heap, int idx) {
    while (1) {
        int smallest = idx;
        int left = 2 * idx + 1;
        int right = 2 * idx + 2;

        if (left < heap->size &&
            (*(heap->items + left)).key < (*(heap->items + smallest)).key)
            smallest = left;
        if (right < heap->size &&
            (*(heap->items + right)).key < (*(heap->items + smallest)).key)
            smallest = right;

        if (smallest != idx) {
            minheap_swap(heap, idx, smallest);
            idx = smallest;
        } else {
            break;
        }
    }
}

// create an empty heap with initial capacity
minheap *minheap_create(int capacity) {
    if (capacity < 1) capacity = 1;
    minheap *heap = malloc(sizeof(*heap));
    if (!heap) {
        fprintf(stderr, "Allocation error\n");
        return NULL;
    }
    heap->items = malloc(capacity * sizeof(*heap->items));
    if (!heap->items) {
        fprintf(stderr, "Allocation error\n");
        free(heap);
        return NULL;
    }
    heap->size = 0;
    heap->capacity = capacity;
    return heap;
}

// free all memory used by heap
void minheap_free(minheap *heap) {
    if (!heap) return;
    free(heap->items);
    free(heap);
}

// insert a key-value pair, false on allocation error
_Bool minheap_push(minheap *heap, int key, int value) {
    if (!heap) return false;
    if (heap->size == heap->capacity) {
        int newcap = heap->capacity * 2;
        minheap_item *items = realloc(heap->items, newcap * sizeof(*items));
        if (!items) {
            fprintf(stderr, "Allocation error\n");
            return false;
        }
        heap->items = items;
        heap->capacity = newcap;
    }

    int idx = heap->size;
    (*(heap->items + idx)).key = key;
    (*(heap->items + idx)).value = value;
    heap->size++;
    minheap_sift_up(heap, idx);
    return true;
}

// remove the minimum pair, false if the heap is empty
_Bool minheap_pop(minheap *heap, int *key, int *value) {
    if (!heap || heap->size == 0) return false;
    *key = (*(heap->items)).key;
    *value = (*(heap->items)).value;

    heap->size--;
    if (heap->size > 0) {
        *(heap->items) = *(heap->items + heap->size);
        minheap_sift_down(heap, 0);
    }
    return true;
}
