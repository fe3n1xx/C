#include <stddef.h>
#include <unistd.h>
#include <stdio.h>
#include <string.h>
#include "newalloc.h"

block_header_t *head = NULL;

// Ask for memory
// sbrk(bytes);

// MALLOC CLONE (MEMMAN - MEMory MANager)
void *memman(size_t amt) {
    // check amt has a value
    if (amt == 0) {
        printf("Please add a value to memman");
        return NULL;
    }

    // align amt to a multiple of 8
    size_t aligned = ((amt + 8 - 1) / 8) * 8;

    // loop

    block_header_t *curr = head;
    while (curr != NULL) {
        if (curr->is_free == 1 && curr->size >= aligned) {
            curr->is_free = 0;
            return (void *)(curr + 1);
        } else {
            curr = curr->next;
        }
    }
    // Ask os for the memory
    void *ptr = sbrk(sizeof(block_header_t) + aligned);

    // check if sbrk failed
    if (ptr == (void *)-1) {
        printf("MEMMAN - Failed to get memory\n");
        return NULL;
    }

    // block header
    block_header_t *header = (block_header_t*)ptr;
    header->size = aligned;
    header->is_free = 0;
    header->next = NULL;

    // if first allocation
    if (head == NULL) {
        head = header;
    } else {
        block_header_t *curr = head;
        while(curr->next != NULL) {
            curr = curr->next; // Step to next block
        }
        curr->next = header; // Attatch the new block @ the end
    }



    // return pointer to caller
    return (void *)(header + 1);
}

void memfree(void *ptr) {
    // check if null
    if (ptr == NULL) {
        printf("Pointer NULL or doesn't exist\n");
        return;
    }

    // make ptr a block_header_t
    block_header_t *header = (block_header_t *)ptr - 1;

    // set header as free
    header->is_free = 1;
}

void *memcalloc(size_t num, size_t size) {
    size_t sum = num * size;
    void *ptr = memman(sum);

    if (ptr == NULL) {
        printf("MEMCALLOC - Pointer NULL ir diesn't exist\n");
        return NULL;
    } 

    memset(ptr, 0, sum);
    return ptr;
}

void *memrealloc(void *ptr, size_t new_size) {
    //
    if (ptr == NULL) {
        return memman(new_size);
    }
    if (new_size == 0) {
        memfree(ptr);
        return NULL;
    }
    block_header_t *header = (block_header_t *)ptr - 1;
    if (header->size >= new_size) {
        return ptr;
    }
    void *new_ptr = memman(new_size);
    memcpy(new_ptr, ptr, header->size);
    memfree(ptr);
    return new_ptr;
}