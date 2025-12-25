#include <stdio.h>
#include <stdlib.h>
struct Node
{
 int data;
 struct Node *left, *right;
};
struct Node* createNode(int data)
{
 struct Node* newNode=(struct Node*)malloc(sizeof(struct Node));
 newNode->data=data;
 newNode->left=newNode->right = NULL;
 return newNode;
}
void inorder(struct Node* root)
{
 if (root==NULL)
 return;
 inorder(root->left);
 printf("%d ",root->data);
 inorder(root->right);
}
void preorder(struct Node* root)
{
 if (root==NULL)
 return;
 printf("%d ",root->data);
 preorder(root->left);
 preorder(root->right);
}
void postorder(struct Node* root)
{
 if (root == NULL)
 return;
 postorder(root->left);
 postorder(root->right);
 printf("%d ",root->data);
}
int search(struct Node* root,int key)
{
 if (root==NULL)
 return 0;
 if (root->data==key)
 return 1;
 return search(root->left,key) || search(root->right,key);
}
struct Node* insert(struct Node* root,int key)
{
 if (root==NULL)
 return createNode(key);
 struct Node* queue[100];
 int front=0,rear=0;
 queue[rear++]=root;
 while (front<rear)
 {
 struct Node* temp=queue[front++];
 if (temp->left==NULL)
 {
 temp->left=createNode(key);
 break;
 }
 else
 queue[rear++]=temp->left;
 if (temp->right==NULL)
 {
 temp->right=createNode(key);
 break;
 }
 else
 queue[rear++]=temp->right;
 }
 return root;
}
struct Node* getDeepestNode(struct Node* root)
{
 if (root==NULL)
 return NULL;
 struct Node* queue[100];
 int front=0,rear=0;
 queue[rear++]=root;
 struct Node* temp=NULL;
 while (front<rear)
 {
 temp=queue[front++];
 if (temp->left)
 queue[rear++]=temp->left;
 if (temp->right)
 queue[rear++]=temp->right;
 }
 return temp;
}
void deleteDeepest(struct Node* root,struct Node* d_node) {
 if (root==NULL)
 return;
 struct Node* queue[100];
 int front=0,rear=0;
 queue[rear++]=root;
 while (front<rear)
 {
 struct Node* temp=queue[front++];
 if (temp==d_node)
 {
 temp=NULL;
 free(d_node);
 return;
 }
 if (temp->left)
 {
 if (temp->left==d_node)
 {
 temp->left=NULL;
 free(d_node);
 return;
 }
 else
 queue[rear++]=temp->left;
 }
 if (temp->right)
 {
 if (temp->right==d_node)
 {
 temp->right=NULL;
 free(d_node);
 return;
 }
 else
 queue[rear++]=temp->right;
 }
 }
}
struct Node* deleteNode(struct Node* root,int key)
{
 if (root==NULL)
 return NULL;
 if (root->left==NULL&&root->right==NULL)
 {
 if (root->data==key)
 {
 free(root);
 return NULL;
 }
 else
 return root;
 }
 struct Node* key_node=NULL;
 struct Node* queue[100];
 int front=0,rear=0;
 queue[rear++]=root;
 struct Node* temp;
 while (front<rear)
 {
 temp=queue[front++];
 if (temp->data==key)
 key_node=temp;
 if (temp->left)
 queue[rear++]=temp->left;
 if (temp->right)
 queue[rear++]=temp->right;
 }
 if (key_node!=NULL)
 {
 struct Node* d_node=getDeepestNode(root);
 key_node->data=d_node->data;
 deleteDeepest(root,d_node);
 }
 return root;
}
int main()
{
 struct Node* root=NULL;
 int choice,key;
 printf("\n\n--- Binary Tree Operations ---\n");
 printf("1. Insert Node\n");
 printf("2. Delete Node by Key\n");
 printf("3. Delete Deepest Node\n");
 printf("4. Inorder Traversal\n");
 printf("5. Preorder Traversal\n");
 printf("6. Postorder Traversal\n");
 printf("7. Search for a Node\n");
 printf("8. Exit\n");
 while(1)
 {
 printf("Enter your choice: ");
 scanf("%d", &choice);
 switch (choice) {
 case 1:
 printf("Enter value to insert: ");
 scanf("%d",&key);
 root=insert(root,key);
 printf("Node inserted.\n");
 break;
 case 2:
 printf("Enter value to delete: ");
 scanf("%d",&key);
 root=deleteNode(root,key);
 printf("Node deleted if it existed.\n");
 break;
 case 3: {
 struct Node* deepest=getDeepestNode(root);
 if (deepest!=NULL)
 {
 printf("Deleting deepest node with value %d\n",deepest->data);
 deleteDeepest(root,deepest);
 }
 else
 printf("Tree is empty. No node to delete.\n");
 break;
 }
 case 4:
 printf("Inorder Traversal: ");
 inorder(root);
 printf("\n");
 break;
 case 5:
 printf("Preorder Traversal: ");
 preorder(root);
 printf("\n");
 break;
 case 6:
 printf("Postorder Traversal: ");
 postorder(root);
 printf("\n");
 break;
 case 7:
 printf("Enter value to search: ");
 scanf("%d",&key);
 if (search(root,key))
 printf("Node found.\n");
 else
 printf("Node not found.\n");
 break;
 case 8:
 printf("Exiting...\n");
 exit(0);
 default:
 printf("Invalid choice! Try again.\n");
 }
 }
 return 0;
}
/*
OUTPUT :
--- Binary Tree Operations ---
1. Insert Node
2. Delete Node by Key
3. Delete Deepest Node
4. Inorder Traversal
5. Preorder Traversal
6. Postorder Traversal
7. Search for a Node
8. Exit
Enter your choice: 1
Enter value to insert: 100
Node inserted.
Enter your choice: 1
Enter value to insert: 150
Node inserted.
Enter your choice: 1
Enter value to insert: 50
Node inserted.
Enter your choice: 4
Inorder Traversal: 150 100 50
Enter your choice: 5
Preorder Traversal: 100 150 50
Enter your choice: 6
Postorder Traversal: 150 50 100
Enter your choice: 7
Enter value to search: 100
Node found.
Enter your choice: 2
Enter value to delete: 50
Node deleted if it existed.
Enter your choice: 3
Deleting deepest node with value 150
Enter your choice: 8
Exiting…*/
