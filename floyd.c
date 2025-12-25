#include <stdio.h>
#define INF 999
int main()
{
 int n, i, j, k;
 int dist[10][10];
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
 scanf("%d", &dist[i][j]);
 if (i != j && dist[i][j] == 0)
 dist[i][j] = INF;
 }
 }
 for (k = 0; k < n; k++)
 {
 for (i = 0; i < n; i++)
 {
 for (j = 0; j < n; j++)
 {
 if (dist[i][k] + dist[k][j] < dist[i][j])
 dist[i][j] = dist[i][k] + dist[k][j];
 }
 }
 }
 printf("\nShortest distance matrix:\n");
 for (i = 0; i < n; i++)
 {
 for (j = 0; j < n; j++)
 {
 if (dist[i][j] == INF)
 printf("INF ");
 else
 printf("%3d ", dist[i][j]);
 }
 printf("\n");
 }
 return 0;
}
/*
OUTPUT:
Enter number of vertices (max 10): 3
Enter cost matrix:
0 4 11
6 0 2
3 999 0
Shortest distance matrix:
0 4 6
5 0 2
3 7 0*/
