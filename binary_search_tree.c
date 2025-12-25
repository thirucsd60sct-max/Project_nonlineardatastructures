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
 newNode->left=newNode->right=NULL;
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
 if (root==NULL)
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
 if (key<root->data)
 return search(root->left,key);
 else
 return search(root->right,key);
}
struct Node* insert(struct Node* root,int key)
{
 if (root==NULL)
 return createNode(key);
 if (key<root->data)
 root->left=insert(root->left,key);
 else if (key>root->data)
 root->right=insert(root->right,key);
 return root;
}
struct Node* findMin(struct Node* node)
{
 while (node&&node->left!=NULL)
 node=node->left;
 return node;
}
struct Node* findMax(struct Node* node)
{
 while (node&&node->right!=NULL)
 node=node->right;
 return node;
}
struct Node* deleteNode(struct Node* root,int key)
{
 if (root==NULL)
 return root;
 if (key<root->data)
 root->left=deleteNode(root->left,key);
 else if (key > root->data)
 root->right=deleteNode(root->right, key);
 else
 {
 if (root->left==NULL&&root->right==NULL)
 {
 free(root);
 return NULL;
 }
 else if (root->left==NULL)
 {
 struct Node* temp=root->right;
 free(root);
 return temp;
 }
 else if (root->right==NULL)
 {
 struct Node* temp=root->left;
 free(root);
 return temp;
 }
 struct Node* temp=findMin(root->right);
 root->data=temp->data;
 root->right=deleteNode(root->right,temp->data);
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
struct Node* deleteDeepest(struct Node* root)
{
 struct Node* d_node=getDeepestNode(root);
 if (d_node == NULL)
 return root;
 root=deleteNode(root,d_node->data);
 return root;
}
int countNodes(struct Node* root)
{
 if (root==NULL)
 return 0;
 return 1+countNodes(root->left)+countNodes(root->right);
}
int height(struct Node* root)
{
 if (root==NULL)
 return 0;
 int lh=height(root->left);
 int rh=height(root->right);
 return (lh>rh?lh:rh)+1;
}
void printLeafNodes(struct Node* root)
{
 if (root==NULL)
 return;
 if (root->left==NULL&&root->right==NULL)
 {
 printf("%d ",root->data);
 return;
 }
 printLeafNodes(root->left);
 printLeafNodes(root->right);
}
void printInternalNodes(struct Node* root)
{
 if (root == NULL)
 return;
 if (root->left!=NULL||root->right!=NULL)
 printf("%d ",root->data);
 printInternalNodes(root->left);
 printInternalNodes(root->right);
}
int main()
{
 struct Node* root=NULL;
 int choice,key;
 printf("\n\n--- Binary Search Tree Operations ---\n");
 printf("1. Insert Node\n");
 printf("2. Delete Node by Key\n");
 printf("3. Delete Deepest Node\n");
 printf("4. Inorder Traversal\n");
 printf("5. Preorder Traversal\n");
 printf("6. Postorder Traversal\n");
 printf("7. Search for a Node\n");
 printf("8. Count Total Nodes\n");
 printf("9. Tree Height\n");
 printf("10. Find Minimum Node\n");
 printf("11. Find Maximum Node\n");
 printf("12. Display Leaf Nodes\n");
 printf("13. Display Internal Nodes\n");
 printf("14. Exit\n");
 while(1)
 {
 printf("Enter your choice: ");
 scanf("%d",&choice);
 switch(choice)
 {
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
 case 3:
 root=deleteDeepest(root);
 printf("Deepest node deleted.\n");
 break;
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
 printf("Total Nodes: %d\n",countNodes(root));
 break;
 case 9:
 printf("Height of Tree: %d\n",height(root));
 break;
 case 10: {
 struct Node* minNode=findMin(root);
 if (minNode)
 printf("%d\n",minNode->data);
 else
 printf("Tree is empty.\n");
 break;
 }
 case 11: {
 struct Node* maxNode=findMax(root);
 if (maxNode)
 printf("Maximum Node: %d\n",maxNode->data);
 else
 printf("Tree is empty.\n");
 break;
 }
 case 12:
 printf("Leaf Nodes: ");
 printLeafNodes(root);
 printf("\n");
 break;
 case 13:
 printf("Internal Nodes: ");
 printInternalNodes(root);
 printf("\n");
 break;
 case 14:
 printf("Exiting...\n");
 exit(0);
 default:
 printf("Invalid choice! Try again.\n");
 }
 }
 return 0;
}
/*
OUTPUT:
--- Binary Search Tree Operations ---
1. Insert Node
2. Delete Node by Key
3. Delete Deepest Node
4. Inorder Traversal
5. Preorder Traversal
6. Postorder Traversal
7. Search for a Node
8. Count Total Nodes
9. Tree Height
10. Find Minimum Node
11. Find Maximum Node
12. Display Leaf Nodes
13. Display Internal Nodes
14. Exit
Enter your choice: 1
Enter value to insert: 5
Node inserted.
Enter your choice: 1
Enter value to insert: 4
Node inserted.
Enter your choice: 1
Enter value to insert: 8
Node inserted.
Enter your choice: 4
Inorder Traversal: 4 5 8
Enter your choice: 5
Preorder Traversal: 5 4 8
Enter your choice: 6
Postorder Traversal: 4 8 5
Enter your choice: 7
Enter value to search: 5
Node found.
Enter your choice: 8
Total Nodes: 3
Enter your choice: 9
Height of Tree: 2
Enter your choice: 10
Minimum Node: 4
Enter your choice: 11
Maximum Node: 8
Enter your choice: 12
Leaf Nodes: 4 8
Enter your choice: 13
Internal Nodes: 5
Enter your choice: 2
Enter value to delete: 4
Node deleted if it existed.
Enter your choice: 3
Deleting deepest node with value 8
Enter your choice: 14
Exiting…*/
