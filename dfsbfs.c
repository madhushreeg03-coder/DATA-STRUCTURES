dfsbfs.c
100%
/* Graph traversals: BFS and DFS on an adjacency matrix
   Example graph from Unit-4 (7 vertices, 0..6).
   Neighbours are examined in increasing vertex number. */
#include <stdio.h>
#define MAX 7

/* ---------- Breadth-First Search (queue) ---------- */
void bfs(int adj[][MAX], int n, int start)
{
    int queue[MAX], front = 0, rear = -1;
    int visited[MAX] = {0};
    int v, i;

    queue[++rear] = start;          /* enqueue start   */
    visited[start] = 1;             /* mark on enqueue */

    while (front <= rear) {         /* queue not empty */
        v = queue[front++];         /* dequeue         */
        printf("%d ", v);
        for (i = 0; i < n; i++)
            if (adj[v][i] && !visited[i]) {
                queue[++rear] = i;  /* enqueue neighbour */
                visited[i] = 1;
            }
    }
}

/* ---------- Depth-First Search (explicit stack) ---------- */
void dfs(int adj[][MAX], int n, int start)
{
    int stack[MAX], top = -1;
    int visited[MAX] = {0};
    int v, i;

    stack[++top] = start;           /* push start */
    visited[start] = 1;
    printf("%d ", start);

    while (top != -1) {
        v = stack[top];             /* peek at top */
        for (i = 0; i < n; i++)     /* first unvisited neighbour */
            if (adj[v][i] && !visited[i]) break;
        if (i < n) {                /* go deeper */
            visited[i] = 1;
            printf("%d ", i);
            stack[++top] = i;
        } else
            top--;                  /* dead end: pop (backtrack) */
    }
}

/* ---------- Depth-First Search (recursive, textbook Program 6.1 style) ---------- */
int visited_r[MAX];

void dfs_rec(int adj[][MAX], int n, int v)
{
    int i;
    visited_r[v] = 1;
    printf("%d ", v);
    for (i = 0; i < n; i++)
        if (adj[v][i] && !visited_r[i])
            dfs_rec(adj, n, i);
}

int main(void)
{
    int adj[MAX][MAX] = {
        /*0 1 2 3 4 5 6 */
        {0,1,0,1,0,0,0},  /* 0 */
        {1,0,1,1,0,1,1},  /* 1 */
        {0,1,0,1,1,1,0},  /* 2 */
        {1,1,1,0,1,0,0},  /* 3 */
        {0,0,1,1,0,0,1},  /* 4 */
        {0,1,1,0,0,0,0},  /* 5 */
        {0,1,0,0,1,0,0}   /* 6 */
    };

    printf("BFS from 0: ");
    bfs(adj, MAX, 0);
    printf("\nDFS from 0: ");
    dfs(adj, MAX, 0);
    printf("\nRecursive DFS from 0: ");
    dfs_rec(adj, MAX, 0);
    printf("\n");
    return 0;
}
