#include <stdio.h>
#define SIZE 10
int main()
{
 int hash[SIZE];
 for (int i = 0; i < SIZE; i++)
 hash[i] = -1;
 int n, key, h;
 printf("Enter number of elements: ");
 scanf("%d", &n);
 if (n > SIZE)
 {
 printf("Too many elements. Max allowed is %d.\n", SIZE);
 return 1;
 }
 for (int i = 0; i < n; i++)
 {
 printf("Enter key: ");
 scanf("%d", &key);
 h = key % SIZE;
 while (hash[h] != -1)
 h = (h + 1) % SIZE;
 hash[h] = key;
 }
 printf("Hash Table:\n");
 for (int i = 0; i < SIZE; i++)
 printf("%d --> %d\n", i, hash[i]);
 return 0;
}
/*
OUTPUT:
Enter number of elements: 5
Enter key: 12
Enter key: 25
Enter key: 35
Enter key: 26
Enter key: 17
Hash Table:
0 --> -1
1 --> -1
2 --> 12
3 --> 25
4 --> 35
5 --> 26
6 --> 17
7 --> -1
8 --> -1
9 --> -1*/
