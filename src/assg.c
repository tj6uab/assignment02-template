#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "assg.h"
#define INIT_CAP 16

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
    Node *n = malloc(sizeof(Node));
    n->x = x;
    n->y = y;
    n->g = g;
    n->h = h;
    n->f = g + h;
    n->parent = parent;
    return n;
}

void heap_init(MinHeap *heap) {
    heap->data = malloc(INIT_CAP * sizeof(Node *));
    heap->size = 0;
    heap->capacity = INIT_CAP;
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
    if (heap->size >= heap->capacity) {
        int newCap = heap->capacity * 2;
        Node **temp = realloc(heap->data, (size_t)newCap * sizeof(Node *));
        if (temp == NULL) { free(heap->data); exit(1); }
        heap->data = temp;
        heap->capacity = newCap;
    }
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
    for (int i = 0; i < heap->size; i++)
        free(heap->data[i]);
    free(heap->data);
    heap->data = NULL;
    heap->size = 0;
}

void closed_list_init(ClosedList *list) {
    list->data = malloc(INIT_CAP * sizeof(Node *));
    list->size = 0;
    list->capacity = INIT_CAP;
}

void closed_list_add(ClosedList *list, Node *node) {
    if (list->size >= list->capacity) {
        int newCap = list->capacity * 2;
        Node **temp = realloc(list->data, (size_t)newCap * sizeof(Node *));
        if (temp == NULL) { free(list->data); exit(1); }
        list->data = temp;
        list->capacity = newCap;
    }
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
    for (int i = 0; i < list->size; i++)
        free(list->data[i]);
    free(list->data);
    list->data = NULL;
    list->size = 0;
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

static int manhattan(int x, int y, int ex, int ey) {
    int dx = x > ex ? x - ex : ex - x;
    int dy = y > ey ? y - ey : ey - y;
    return dx + dy;
}

static void print_path(Node *goal, int pathCap) {
    Node **path = malloc(pathCap * sizeof(Node *));
    int len = 0;
    for (Node *p = goal; p != NULL; p = p->parent)
        path[len++] = p;
    for (int i = len - 1; i >= 0; i--)
        printf("%s(%d, %d)", i == len - 1 ? "" : " ", path[i]->x, path[i]->y);
    printf("\n");
    free(path);
}

int main(void) {
    char line[256];
    char *c;
    int sx, sy, ex, ey;

    printf("Start:\n");
    if (fgets(line, sizeof line, stdin) == NULL) return 0;
    strip_newline(line);
    c = line;
    sx = next_int(&c);
    sy = next_int(&c);
    printf("(%d, %d)\n", sx, sy);

    printf("End:\n");
    if (fgets(line, sizeof line, stdin) == NULL) return 0;
    strip_newline(line);
    c = line;
    ex = next_int(&c);
    ey = next_int(&c);
    printf("(%d, %d)\n", ex, ey);

    printf("Walls:\n");
    int capW = INIT_CAP;
    int *wx = malloc(capW * sizeof(int));
    int *wy = malloc(capW * sizeof(int));
    int *ww = malloc(capW * sizeof(int));
    int *wh = malloc(capW * sizeof(int));
    int nw = 0;
    while (fgets(line, sizeof line, stdin) != NULL) {
        strip_newline(line);
        if (strcmp(line, "done") == 0) {
            printf("done\n");
            break;
        }
        int has_digit = 0;
        for (int i = 0; line[i] != '\0'; i++)
            if ((line[i] >= '0' && line[i] <= '9') || line[i] == '-')
                has_digit = 1;
        if (!has_digit) continue;
        c = line;
        int x = next_int(&c);
        int y = next_int(&c);
        int w = next_int(&c);
        int h = next_int(&c);
        printf("(%d, %d), %d, %d\n", x, y, w, h);
        if (nw >= capW) {
            capW *= 2;
            wx = realloc(wx, capW * sizeof(int));
            wy = realloc(wy, capW * sizeof(int));
            ww = realloc(ww, capW * sizeof(int));
            wh = realloc(wh, capW * sizeof(int));
        }
        wx[nw] = x; wy[nw] = y; ww[nw] = w; wh[nw] = h;
        nw++;
    }

    int minX = sx, maxX = sx, minY = sy, maxY = sy;
    if (ex < minX) minX = ex;
    if (ex > maxX) maxX = ex;
    if (ey < minY) minY = ey;
    if (ey > maxY) maxY = ey;
    for (int i = 0; i < nw; i++) {
        int x2 = wx[i] + ww[i] - 1;
        int y2 = wy[i] + wh[i] - 1;
        if (wx[i] < minX) minX = wx[i];
        if (x2  > maxX) maxX = x2;
        if (wy[i] < minY) minY = wy[i];
        if (y2  > maxY) maxY = y2;
    }
    int gw = maxX - minX + 1;
    int gh = maxY - minY + 1;
    printf("SW Corner:\n");
    printf("(%d, %d), %d, %d\n", minX, minY, gw, gh);
    printf("Start Search:\n");
    char *blocked = calloc((size_t)gw * gh, sizeof(char));
    for (int i = 0; i < nw; i++) {
        for (int x = wx[i]; x <= wx[i] + ww[i] - 1; x++)
            for (int y = wy[i]; y <= wy[i] + wh[i] - 1; y++)
                blocked[(size_t)(y - minY) * gw + (x - minX)] = 1;
    }

    MinHeap open;
    ClosedList closed;
    heap_init(&open);
    closed_list_init(&closed);

    heap_insert(&open,
        create_node(sx, sy, 0, manhattan(sx, sy, ex, ey), NULL));

    int dx[4] = { -1, 1, 0, 0 };
    int dy[4] = { 0, 0, 1, -1 };

    while (1) {
        if (heap_is_empty(&open)) {
            printf("F\n");
            break;
        }
        Node *cur = heap_extract_min(&open);
        closed_list_add(&closed, cur);
        printf("(%d, %d)\n", cur->x, cur->y);

        if (cur->x == ex && cur->y == ey) {
            printf("G\n");
            printf("Path:\n");
            print_path(cur, closed.size);
            break;
        }
        printf("P\n");

        for (int k = 0; k < 4; k++) {
            int nx = cur->x + dx[k];
            int ny = cur->y + dy[k];
            if (nx < minX || nx > maxX || ny < minY || ny > maxY)
                continue;
            if (blocked[(size_t)(ny - minY) * gw + (nx - minX)])
                continue;
            if (closed_list_contains(&closed, nx, ny))
                continue;
            int new_g = cur->g + 1;
            int idx = heap_find(&open, nx, ny);
            if (idx != -1) {
                Node *nb = open.data[idx];
                if (new_g < nb->g)
                    heap_decrease_key(&open, idx, new_g, nb->h);
            } else {
                heap_insert(&open,
                    create_node(nx, ny, new_g,
                                manhattan(nx, ny, ex, ey), cur));
            }
        }
    }

    free(blocked);
    free(wx); free(wy); free(ww); free(wh);
    heap_free(&open);
    closed_list_free(&closed);
    return 0;
}
