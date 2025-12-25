#include <stdio.h>
#define INF 999
void dijkstra(int n, int cost[10][10], int src)
{
 int dist[10], visited[10] = {0}, count, u = -1, v, min;
 for (int i = 0; i < n; i++)
 dist[i] = cost[src][i];
 visited[src] = 1;
 for (count = 1; count < n; count++)
 {
 min = INF;
 for (int i = 0; i < n; i++)
 {
 if (!visited[i] && dist[i] < min)
 {
 min = dist[i];
 u = i;
 }
 }
 if (u == -1)
 break;
 visited[u] = 1;
 for (v = 0; v < n; v++)
 {
 if (!visited[v] && dist[u] + cost[u][v] < dist[v])
 dist[v] = dist[u] + cost[u][v];
 }
 }
 printf("\nShortest distances from source %d:\n", src);
 for (int i = 0; i < n; i++)
 {
 if (dist[i] == INF)
 printf("To %d = Unreachable\n", i);
 else
 printf("To %d = %d\n", i, dist[i]);
 }
}
int main()
{
 int n, cost[10][10], src;
 printf("Enter number of vertices: ");
 scanf("%d", &n);
 printf("Enter cost matrix (use 0 for no edge except self-loops):\n");
 for (int i = 0; i < n; i++)
 {
 for (int j = 0; j < n; j++)
 {
 scanf("%d", &cost[i][j]);
 if (i != j && cost[i][j] == 0)
 cost[i][j] = INF;
 }
 }
 printf("Enter source vertex (0 to %d): ", n - 1);
 scanf("%d", &src);
 if (src < 0 || src >= n)
 {
 printf("Invalid source vertex.\n");
 return 1;
 }
 dijkstra(n, cost, src);
 return 0;
}
/*
OUTPUT:
Enter number of vertices: 4
Enter cost matrix:
0 5 999 10
999 0 3 999
999 999 0 1
999 999 999 0
Enter source vertex (0 to 3): 0
Shortest distances from source 0:
To 0 = 0
To 1 = 5
To 2 = 8
To 3 = 9*/
