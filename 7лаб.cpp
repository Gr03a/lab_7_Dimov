#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int** G;
int* NUM;
int N;

int** alloc_matrix(int n) {
    int** m = (int**)malloc(n * sizeof(int*));
    for (int i = 0; i < n; i++)
        m[i] = (int*)calloc(n, sizeof(int));
    return m;
}

void free_matrix(int** m, int n) {
    for (int i = 0; i < n; i++)
        free(m[i]);
    free(m);
}

void generate_graph(double p) {
    for (int i = 0; i < N; i++)
        for (int j = i + 1; j < N; j++)
            if ((double)rand() / RAND_MAX < p) {
                G[i][j] = 1;
                G[j][i] = 1;
            }
}

void print_matrix(void) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++)
            printf("%d ", G[i][j]);
        printf("\n");
    }
}

void DFS(int v) {
    NUM[v] = 1;
    printf("%d ", v + 1);
    for (int i = 0; i < N; i++)
        if (G[v][i] == 1 && NUM[i] == 0)
            DFS(i);
}

void DFS_traversal(int start) {
    for (int i = 0; i < N; i++) NUM[i] = 0;
    DFS(start);
    for (int v = 0; v < N; v++)
        if (NUM[v] == 0)
            DFS(v);
}

int** adj;
int* visited;

void build_adj_list(void) {
    adj = (int**)malloc(N * sizeof(int*));
    for (int i = 0; i < N; i++) {
        adj[i] = (int*)malloc((N + 1) * sizeof(int));
        adj[i][0] = 0;
        for (int j = 0; j < N; j++)
            if (G[i][j] == 1)
                adj[i][++adj[i][0]] = j;
    }
}

void free_adj_list(void) {
    for (int i = 0; i < N; i++) free(adj[i]);
    free(adj);
}

void DFS_list(int v) {
    visited[v] = 1;
    printf("%d ", v + 1);
    for (int k = 1; k <= adj[v][0]; k++) {
        int u = adj[v][k];
        if (!visited[u]) DFS_list(u);
    }
}

void DFS_list_traversal(int start) {
    visited = (int*)calloc(N, sizeof(int));
    DFS_list(start);
    for (int v = 0; v < N; v++)
        if (!visited[v])
            DFS_list(v);
    free(visited);
}

void DFS_iterative(int start) {
    int* vis = (int*)calloc(N, sizeof(int));
    int* stack = (int*)malloc(N * N * sizeof(int));
    int top = 0;

    stack[top++] = start;

    while (top > 0) {
        int v = stack[--top];
        if (vis[v]) continue;
        vis[v] = 1;
        printf("%d ", v + 1);
        for (int i = N - 1; i >= 0; i--)
            if (G[v][i] == 1 && !vis[i])
                stack[top++] = i;
    }

    for (int s = 0; s < N; s++) {
        if (vis[s]) continue;
        stack[top++] = s;
        while (top > 0) {
            int v = stack[--top];
            if (vis[v]) continue;
            vis[v] = 1;
            printf("%d ", v + 1);
            for (int i = N - 1; i >= 0; i--)
                if (G[v][i] == 1 && !vis[i])
                    stack[top++] = i;
        }
    }

    free(stack);
    free(vis);
}

int main(void) {
    double p_percent, p;
    int start;

    printf("Введите размер матрицы N: ");
    scanf("%d", &N);

    printf("Введите вероятность появления ребра (0..100): ");
    scanf("%lf", &p_percent);

    p = p_percent / 100.0;

    srand((unsigned)time(NULL));

    G = alloc_matrix(N);
    generate_graph(p);

    printf("\nМатрица смежности графа G:\n");
    print_matrix();

    printf("\nВведите стартовую вершину (1..%d): ", N);
    scanf("%d", &start);
    if (start < 1 || start > N) { printf("Ошибка: 1 <= start <= %d\n", N); return 1; }
    start -= 1;

    NUM = (int*)calloc(N, sizeof(int));
    printf("\nDFS рекурсивно (матрица смежности):\n");
    DFS_traversal(start);
    printf("\n");

    build_adj_list();
    printf("\nDFS рекурсивно (списки смежности):\n");
    DFS_list_traversal(start);
    printf("\n");

    printf("\nDFS нерекурсивно (матрица смежности):\n");
    DFS_iterative(start);
    printf("\n");

    free_adj_list();
    free_matrix(G, N);
    free(NUM);

    return 0;
}