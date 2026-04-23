#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define SIZE 10000

// Generate sorted array
void generateArray(int arr[], int n) {
    for (int i = 0; i < n; i++)
        arr[i] = i * 2; // even numbers 0, 2, 4, ...
}

// ── Linear Search ──────────────────────────────────────────
int linearSearch(int arr[], int n, int target) {
    for (int i = 0; i < n; i++)
        if (arr[i] == target) return i;
    return -1;
}

// ── Binary Search ──────────────────────────────────────────
int binarySearch(int arr[], int n, int target) {
    int low = 0, high = n - 1;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (arr[mid] == target) return mid;
        else if (arr[mid] < target) low = mid + 1;
        else high = mid - 1;
    }
    return -1;
}

// ── Hashing (simple hash table with chaining) ─────────────
#define TABLE_SIZE 20011

typedef struct Node {
    int key;
    int index;
    struct Node* next;
} Node;

Node* hashTable[TABLE_SIZE];

void initHashTable() {
    memset(hashTable, 0, sizeof(hashTable));
}

int hashFunction(int key) {
    return abs(key) % TABLE_SIZE;
}

void hashInsert(int key, int index) {
    int h = hashFunction(key);
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->key = key;
    newNode->index = index;
    newNode->next = hashTable[h];
    hashTable[h] = newNode;
}

int hashSearch(int key) {
    int h = hashFunction(key);
    Node* curr = hashTable[h];
    while (curr) {
        if (curr->key == key) return curr->index;
        curr = curr->next;
    }
    return -1;
}

void freeHashTable() {
    for (int i = 0; i < TABLE_SIZE; i++) {
        Node* curr = hashTable[i];
        while (curr) {
            Node* tmp = curr;
            curr = curr->next;
            free(tmp);
        }
        hashTable[i] = NULL;
    }
}

// ── Timing helper ──────────────────────────────────────────
double getElapsedMs(struct timespec start, struct timespec end) {
    return (end.tv_sec - start.tv_sec) * 1000.0
         + (end.tv_nsec - start.tv_nsec) / 1e6;
}

// ── Main ───────────────────────────────────────────────────
int main() {
    int arr[SIZE];
    generateArray(arr, SIZE);

    int choice;
    printf("\n===== SEARCH ALGORITHM MENU =====\n");
    printf("a. Linear Search\n");
    printf("b. Binary Search\n");
    printf("c. Hashing\n");
    printf("==================================\n");
    printf("Make your choice (a/b/c): ");

    char ch;
    scanf(" %c", &ch);

    int target;
    printf("Enter the value to search: ");
    scanf("%d", &target);

    struct timespec time1, time2;
    int result = -1;
    double elapsed = 0;

    switch (ch) {
        case 'a':
            clock_gettime(CLOCK_MONOTONIC, &time1);
            result = linearSearch(arr, SIZE, target);
            clock_gettime(CLOCK_MONOTONIC, &time2);
            elapsed = getElapsedMs(time1, time2);
            printf("\n[Linear Search]\n");
            break;

        case 'b':
            clock_gettime(CLOCK_MONOTONIC, &time1);
            result = binarySearch(arr, SIZE, target);
            clock_gettime(CLOCK_MONOTONIC, &time2);
            elapsed = getElapsedMs(time1, time2);
            printf("\n[Binary Search]\n");
            break;

        case 'c':
            initHashTable();
            // Build hash table first (not counted in search time)
            for (int i = 0; i < SIZE; i++)
                hashInsert(arr[i], i);
            clock_gettime(CLOCK_MONOTONIC, &time1);
            result = hashSearch(target);
            clock_gettime(CLOCK_MONOTONIC, &time2);
            elapsed = getElapsedMs(time1, time2);
            freeHashTable();
            printf("\n[Hashing Search]\n");
            break;

        default:
            printf("Invalid choice!\n");
            return 1;
    }

    if (result != -1)
        printf("Value %d found at index %d\n", target, result);
    else
        printf("Value %d not found.\n", target);

    printf("Time taken: %.6f ms\n", elapsed);

    // ── Compare all three ──────────────────────────────────
    printf("\n===== COMPARING ALL ALGORITHMS =====\n");
    double times[3];
    const char* names[] = {"Linear Search", "Binary Search", "Hashing"};

    // Linear
    clock_gettime(CLOCK_MONOTONIC, &time1);
    linearSearch(arr, SIZE, target);
    clock_gettime(CLOCK_MONOTONIC, &time2);
    times[0] = getElapsedMs(time1, time2);

    // Binary
    clock_gettime(CLOCK_MONOTONIC, &time1);
    binarySearch(arr, SIZE, target);
    clock_gettime(CLOCK_MONOTONIC, &time2);
    times[1] = getElapsedMs(time1, time2);

    // Hashing
    initHashTable();
    for (int i = 0; i < SIZE; i++) hashInsert(arr[i], i);
    clock_gettime(CLOCK_MONOTONIC, &time1);
    hashSearch(target);
    clock_gettime(CLOCK_MONOTONIC, &time2);
    times[2] = getElapsedMs(time1, time2);
    freeHashTable();

    printf("%-20s %s\n", "Algorithm", "Time (ms)");
    printf("%-20s %s\n", "---------", "---------");
    for (int i = 0; i < 3; i++)
        printf("%-20s %.6f ms\n", names[i], times[i]);

    // Find fastest
    int fastest = 0;
    for (int i = 1; i < 3; i++)
        if (times[i] < times[fastest]) fastest = i;
    printf("\nFastest: %s\n", names[fastest]);

    return 0;
}