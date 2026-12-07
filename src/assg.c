/*milestone*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "assg.h"
#define CAP 100

static Node node_pool[CAP];
static int pool_used = 0;
static Node *open_storage[CAP];
static Node *closed_storage[CAP];

static int node_less(const Node *a, const Node *b) {
    if (a->f != b->f) return a->f < b->f;
    if (a->h != b->h) return a->h < b->h;
    if (a->x != b->x) return a->x < b->x;
    return a->y < b->y;
}

static void swap_nodes(MinHeap *heap, int i, int j) {
    Node *t = heap->data[i];
    heap->data[i] = heap->data[j];
    heap->data[j] = t;
}

Node* create_node(int x, int y, int g, int h, Node *parent) {
    if (pool_used >= CAP) return NULL;
    Node *n = &node_pool[pool_used];
    pool_used++;
    n->x = x;
    n->y = y;
    n->g = g;
    n->h = h;
    n->f = g + h;
    n->parent = parent;
    return n;
}

void heap_init(MinHeap *heap) {
    heap->data = open_storage;
    heap->size = 0;
    heap->capacity = CAP;
}

void heapify_up(MinHeap *heap, int index) {
    while (index > 0) {
        int parent = (index - 1) / 2;
        if (node_less(heap->data[index], heap->data[parent])) {
            swap_nodes(heap, index, parent);
            index = parent;
        } else {
            break;
        }
    }
}

void heapify_down(MinHeap *heap, int index) {
    while (1) {
        int left = 2 * index + 1;
        int right = 2 * index + 2;
        int smallest = index;
        if (left < heap->size &&
            node_less(heap->data[left], heap->data[smallest]))
            smallest = left;
        if (right < heap->size &&
            node_less(heap->data[right], heap->data[smallest]))
            smallest = right;
        if (smallest == index) break;
        swap_nodes(heap, index, smallest);
        index = smallest;
    }
}

void heap_insert(MinHeap *heap, Node *node) {
    if (node == NULL || heap->size >= heap->capacity) return;
    heap->data[heap->size] = node;
    heap->size++;
    heapify_up(heap, heap->size - 1);
}

Node* heap_extract_min(MinHeap *heap) {
    if (heap->size == 0) return NULL;
    Node *min = heap->data[0];
    heap->data[0] = heap->data[heap->size - 1];
    heap->size--;
    heapify_down(heap, 0);
    return min;
}

int heap_find(const MinHeap *heap, int x, int y) {
    for (int i = 0; i < heap->size; i++)
        if (heap->data[i]->x == x && heap->data[i]->y == y)
            return i;
    return -1;
}

void heap_decrease_key(MinHeap *heap, int index, int new_g, int new_h) {
    Node *n = heap->data[index];
    n->g = new_g;
    n->h = new_h;
    n->f = new_g + new_h;
    heapify_up(heap, index);
}

bool heap_is_empty(const MinHeap *heap) {
    return heap->size == 0;
}

void heap_free(MinHeap *heap) {
    (void)heap;
}

void closed_list_init(ClosedList *list) {
    list->data = closed_storage;
    list->size = 0;
    list->capacity = CAP;
}

void closed_list_add(ClosedList *list, Node *node) {
    if (node == NULL || list->size >= list->capacity) return;
    list->data[list->size] = node;
    list->size++;
}

bool closed_list_contains(const ClosedList *list, int x, int y) {
    for (int i = 0; i < list->size; i++)
        if (list->data[i]->x == x && list->data[i]->y == y)
            return true;
    return false;
}

void closed_list_free(ClosedList *list) {
    (void)list;
}

static int next_int(char **cursor) {
    char *p = *cursor;
    while (*p != '\0' &&
           !((*p >= '0' && *p <= '9') || *p == '-'))
        p++;
    int v = atoi(p);
    if (*p == '-') p++;
    while (*p >= '0' && *p <= '9')
        p++;
    *cursor = p;
    return v;
}

static void strip_newline(char *line) {
    size_t len = strlen(line);
    while (len > 0 && (line[len - 1] == '\n' || line[len - 1] == '\r')) {
        line[len - 1] = '\0';
        len--;
    }
}

int main(void) {
    MinHeap open;
    ClosedList closed;
    heap_init(&open);
    closed_list_init(&closed);

    char line[256];

    if (fgets(line, sizeof line, stdin) == NULL)
        return 0;

    while (fgets(line, sizeof line, stdin) != NULL) {
        strip_newline(line);
        if (strcmp(line, "done") == 0)
            break;
        int has_digit = 0;
        for (int i = 0; line[i] != '\0'; i++)
            if ((line[i] >= '0' && line[i] <= '9') || line[i] == '-')
                has_digit = 1;
        if (!has_digit)
            continue;
        char *c = line;
        int x = next_int(&c);
        int y = next_int(&c);
        int g = next_int(&c);
        int h = next_int(&c);
        heap_insert(&open, create_node(x, y, g, h, NULL));
    }

    while (fgets(line, sizeof line, stdin) != NULL) {
        strip_newline(line);
        if (line[0] != '[')
            continue;
        int is_open = (line[1] == 'O');
        char cmd = line[4];
        if (cmd == 'I') {
            int empty = is_open ? heap_is_empty(&open) : (closed.size == 0);
            printf("%s\n", empty ? "True" : "False");
        } else if (cmd == 'E') {
            Node *n = heap_extract_min(&open);
            if (n != NULL) {
                closed_list_add(&closed, n);
                printf("Extracted Node (%d, %d), f = %d, g = %d, h = %d\n",n->x, n->y, n->f, n->g, n->h);
            }
        } else if (cmd == 'F') {
            char *c = line + 4;
            int x = next_int(&c);
            int y = next_int(&c);
            int found = is_open ? (heap_find(&open, x, y) != -1) : closed_list_contains(&closed, x, y);
            printf("Node (%d, %d) has %sbeen found\n", x, y, found ? "" : "not ");
        } else if (cmd == 'D') {
            char *c = line;
            while (*c != '\0' && *c != '(')
                c++;
            if (*c == '(') c++;
            int x = next_int(&c);
            int y = next_int(&c);
            int new_g = next_int(&c);
            int idx = heap_find(&open, x, y);
            if (idx != -1) {
                Node *n = open.data[idx];
                heap_decrease_key(&open, idx, new_g, n->h);
                printf("Decreased key for Node (%d, %d): f = %d, g = %d, h = %d\n", n->x, n->y, n->f, n->g, n->h);
            }
        }
    }

    heap_free(&open);
    closed_list_free(&closed);
    return 0;
}
