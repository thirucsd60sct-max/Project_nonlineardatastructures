#include <stdio.h>
#define INF 999
int find(int parent[], int i)
{
 while (parent[i] != i)
 i = parent[i];
 return i;
}
void unionSet(int parent[], int i, int j)
{
 int a = find(parent, i);
 int b = find(parent, j);
 parent[a] = b;
}
int main()
{
 int n, cost[10][10], parent[10];
 printf("Enter number of vertices (max 10): ");
 scanf("%d", &n);
 if (n <= 0 || n > 10)
 {
 printf("Invalid number of vertices.\n");
 return 1;
 }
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
 for (int i = 0; i < n; i++)
 parent[i] = i;
 int edges = 0, total = 0;
 printf("\nEdges in MST:\n");
 while (edges < n - 1)
 {
 int min = INF, a = -1, b = -1;
 for (int i = 0; i < n; i++)
 {
 for (int j = 0; j < n; j++)
 {
 if (find(parent, i) != find(parent, j) && cost[i][j] < min)
 {
 min = cost[i][j];
 a = i;
 b = j;
 }
 }
 }
 if (a == -1 || b == -1 || min == INF)
 {
 printf("Graph is disconnected. MST cannot be formed completely.\n");
 break;
 }
 unionSet(parent, a, b);
 printf("%d - %d : %d\n", a, b, min);
 total += min;
 edges++;
 cost[a][b] = cost[b][a] = INF;
 }
 printf("Total cost = %d\n", total);
 return 0;
}
/*
OUTPUT:
Enter number of vertices (max 10): 4
Enter cost matrix:
0 5 0 10
5 0 3 0
0 3 0 1
10 0 1 0
Edges in MST:
2 - 3 : 1
1 - 2 : 3
0 - 1 : 5
Total cost = 9*/
