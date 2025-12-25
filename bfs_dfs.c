#include <stdio.h>
int a[10][10], visited[10], n;
void dfs(int v)
{
 printf("%d ", v);
 visited[v] = 1;
 for (int i = 0; i < n; i++)
 {
 if (a[v][i] && !visited[i])
 dfs(i);
 }
}
void bfs(int start)
{
 int queue[10], front = 0, rear = 0;
 int visited2[10] = {0};
 printf("%d ", start);
 visited2[start] = 1;
 queue[rear++] = start;
 while (front < rear)
 {
 int v = queue[front++];
 for (int i = 0; i < n; i++)
 if (a[v][i] && !visited2[i])
 {
 printf("%d ", i);
 visited2[i] = 1;
 queue[rear++] = i;
 }
 }
}
int main()
{
 int start;
 printf("Enter number of vertices (max 10): ");
 scanf("%d", &n);
 if (n <= 0 || n > 10)
 {
 printf("Invalid number of vertices.\n");
 return 1;
 }
 printf("Enter adjacency matrix (1 for edge, 0 for no edge):\n");
 for (int i = 0; i < n; i++)
 {
 for (int j = 0; j < n; j++)
 scanf("%d", &a[i][j]);
 }
 printf("Enter start vertex (0 to %d): ", n - 1);
 scanf("%d", &start);
 if (start < 0 || start >= n)
 {
 printf("Invalid start vertex.\n");
 return 1;
 }
 for (int i = 0; i < n; i++)
 visited[i] = 0;
 printf("DFS Traversal: ");
 dfs(start);
 printf("\nBFS Traversal: ");
 bfs(start);
 return 0;
}
/*
OUTPUT:
Enter number of vertices: 4
Enter adjacency matrix (1 for edge, 0 for no edge):
0 1 1 0
1 0 0 1
1 0 0 1
0 1 1 0
Enter start vertex (0 to 4): 0
DFS Traversal: 0 1 3 2
BFS Traversal: 0 1 2 3*/
