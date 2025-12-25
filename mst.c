#include <stdio.h>
#define INF 999
int main()
{
 int n, i, j, visited[10] = {0}, cost[10][10], no_edge = 0, min, u = -1, v = -1, total = 0;
 printf("Enter number of vertices (max 10): ");
 scanf("%d", &n);
 if (n <= 0 || n > 10)
 {
 printf("Invalid number of vertices.\n");
 return 1;
 }
 printf("Enter cost matrix (use 0 for no edge except self-loops):\n");
 for (i = 0; i < n; i++)
 {
 for (j = 0; j < n; j++)
 {
 scanf("%d", &cost[i][j]);
 if (i != j && cost[i][j] == 0)
 cost[i][j] = INF;
 }
 }
 visited[0] = 1;
 printf("\nEdges in MST:\n");
 while (no_edge < n - 1)
 {
 min = INF;
 for (i = 0; i < n; i++)
 {
 if (visited[i])
 {
 for (j = 0; j < n; j++)
 {
 if (!visited[j] && cost[i][j] < min)
 {
 min = cost[i][j];
 u = i;
 v = j;
 }
 }
 }
 }
 if (min == INF)
 {
 printf("Graph is disconnected. MST cannot be formed completely.\n");
 break;
 }
 printf("%d - %d : %d\n", u, v, cost[u][v]);
 total += cost[u][v];
 visited[v] = 1;
 no_edge++;
 }
 printf("Total cost = %d\n", total);
 return 0;
}
/*
OUTPUT:
Enter number of vertices (max 10): 4
Enter cost matrix:
0 5 8 999
5 0 10 15
8 10 0 20
999 15 20 0
Edges in MST:
0 - 1 : 5
0 - 2 : 8
1 - 3 : 15
Total cost = 28*/
