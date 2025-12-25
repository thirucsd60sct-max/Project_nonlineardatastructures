#include <stdio.h>
#include <stdlib.h>
#define MAX 100
struct Heap
{
 int arr[MAX];
 int size;
};
void swap(int *a,int *b)
{
 int temp=*a;
 *a=*b;
 *b=temp;
}
void insertMinHeap(struct Heap *h,int val)
{
 if(h->size==MAX)
 {
 printf("MinHeap is full\n");
 return;
 }
 int i=h->size;
 h->arr[i]=val;
 h->size++;
 while(i!=0 && h->arr[(i-1)/2]>h->arr[i])
 {
 swap(&h->arr[(i-1)/2],&h->arr[i]);
 i=(i-1)/2;
 }
}
int extractMin(struct Heap *h)
{
 if(h->size==0)
 {
 printf("MinHeap is empty\n");
 return -1;
 }
 int root=h->arr[0];
 h->arr[0]=h->arr[h->size-1];
 h->size--;
 int i=0;
 while(1)
 {
 int left=2*i+1,right=2*i+2,smallest=i;
 if(left<h->size && h->arr[left]<h->arr[smallest])
 smallest=left;
 if(right<h->size && h->arr[right]<h->arr[smallest])
 smallest=right;
 if(smallest!=i)
 {
 swap(&h->arr[i],&h->arr[smallest]);
 i=smallest;
 }
 else
 break;
 }
 return root;
}
int peekMin(struct Heap *h)
{
 if(h->size==0)
 {
 printf("MinHeap is empty\n");
 return -1;
 }
 return h->arr[0];
}
void insertMaxHeap(struct Heap *h,int val)
{
 if(h->size==MAX)
 {
 printf("MaxHeap is full\n");
 return;
 }
 int i=h->size;
 h->arr[i]=val;
 h->size++;
 while(i!=0 && h->arr[(i-1)/2]<h->arr[i])
 {
 swap(&h->arr[(i-1)/2],&h->arr[i]);
 i=(i-1)/2;
 }
}
int extractMax(struct Heap *h)
{
 if(h->size==0)
 {
 printf("MaxHeap is empty\n");
 return -1;
 }
 int root=h->arr[0];
 h->arr[0]=h->arr[h->size-1];
 h->size--;
 int i=0;
 while(1)
 {
 int left=2*i+1,right=2*i+2,largest=i;
 if(left<h->size && h->arr[left]>h->arr[largest])
 largest=left;
 if(right<h->size && h->arr[right]>h->arr[largest])
 largest=right;
 if(largest!=i)
 {
 swap(&h->arr[i],&h->arr[largest]);
 i=largest;
 }
 else
 break;
 }
 return root;
}
int peekMax(struct Heap *h)
{
 if(h->size==0)
 {
 printf("MaxHeap is empty\n");
 return -1;
 }
 return h->arr[0];
}
void displayHeap(struct Heap *h)
{
 if(h->size==0)
 {
 printf("Heap is empty\n");
 return;
 }
 for(int i=0;i<h->size;i++)
 printf("%d ",h->arr[i]);
 printf("\n");
}
int main()
{
 struct Heap minHeap={.size=0};
 struct Heap maxHeap={.size=0};
 int choice,val;
 printf("\n--- Min Heap Operations ---\n");
 printf("1. Insert in MinHeap\n");
 printf("2. Extract Min from MinHeap\n");
 printf("3. Peek Min from MinHeap\n");
 printf("4. Display MinHeap\n\n");
 printf("\n--- Max Heap Operations ---\n");
 printf("5. Insert in MaxHeap\n");
 printf("6. Extract Max from MaxHeap\n");
 printf("7. Peek Max from MaxHeap\n");
 printf("8. Display MaxHeap\n");
 printf("9. Exit\n");
 while(1)
 {
 printf("Enter your choice: ");
 scanf("%d",&choice);
 switch(choice)
 {
 case 1:
 printf("Enter value to insert in MinHeap: ");
 scanf("%d",&val);
 insertMinHeap(&minHeap,val);
 break;
 case 2:
 val=extractMin(&minHeap);
 if(val!=-1)
 printf("Extracted Min: %d\n",val);
 break;
 case 3:
 val=peekMin(&minHeap);
 if(val!=-1)
 printf("Min element: %d\n",val);
 break;
 case 4:
 printf("MinHeap elements: ");
 displayHeap(&minHeap);
 break;
 case 5:
 printf("Enter value to insert in MaxHeap: ");
 scanf("%d",&val);
 insertMaxHeap(&maxHeap,val);
 break;
 case 6:
 val=extractMax(&maxHeap);
 if(val!=-1)
 printf("Extracted Max: %d\n",val);
 break;
 case 7:
 val=peekMax(&maxHeap);
 if(val!=-1)
 printf("Max element: %d\n",val);
 break;
 case 8:
 printf("MaxHeap elements: ");
 displayHeap(&maxHeap);
 break;
 case 9:
 printf("Exiting...\n");
 exit(0);
 default:
 printf("Invalid choice, try again.\n");
 }
 }
 return 0;
}
/*
OUTPUT:
--- Min Heap Operations ---
1. Insert in MinHeap\n");
2. Extract Min from MinHeap\n");
3. Peek Min from MinHeap\n");
4. Display MinHeap\n\n");
--- Max Heap Operations ---\n");
5. Insert in MaxHeap\n");
6. Extract Max from MaxHeap\n");
7. Peek Max from MaxHeap\n");
8. Display MaxHeap\n");
9. Exit
Enter your choice: 1
Enter value to insert in MinHeap: 11
Enter your choice: 1
Enter value to insert in MinHeap: 22
Enter your choice: 1
Enter value to insert in MinHeap: 33
Enter your choice: 1
Enter value to insert in MinHeap: 44
Enter your choice: 1
Enter value to insert in MinHeap: 55
Enter your choice: 3
Min element: 11
Enter your choice: 2
Extracted Min: 11
Enter your choice: 4
MinHeap elements: 22 33 44 55
Enter your choice: 1
Enter value to insert in MaxHeap: 5
Enter your choice: 1
Enter value to insert in MaxHeap: 3
Enter your choice: 1
Enter value to insert in MaxHeap: 1
Enter your choice: 1
Enter value to insert in MaxHeap: 2
Enter your choice: 1
Enter value to insert in MaxHeap: 4
Enter your choice: 3
Max element: 5
Enter your choice: 2
Extracted Max: 5
Enter your choice: 4
MaxHeap elements: 4 3 2 1
Enter your choice: 9
Exiting…*/
