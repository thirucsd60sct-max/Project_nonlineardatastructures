#include <stdio.h>
#include <stdlib.h>
struct Node
{
 int data,height;
 struct Node *left, *right;
};
int getHeight(struct Node* N)
{
 if (N==NULL)
 return 0;
 return N->height;
}
int max(int a,int b)
{
 return (a>b)?a:b;
}
struct Node* createNode(int key)
{
 struct Node* node=(struct Node*)malloc(sizeof(struct Node));
 node->data=key;
 node->left=node->right=NULL;
 node->height=1;
 return node;
}
struct Node* rightRotate(struct Node* y)
{
 struct Node* x=y->left;
 struct Node* T2=x->right;
 x->right=y;
 y->left=T2;
 y->height=max(getHeight(y->left),getHeight(y->right))+1;
 x->height=max(getHeight(x->left),getHeight(x->right))+1;
 return x;
}
struct Node* leftRotate(struct Node* x)
{
 struct Node* y=x->right;
 struct Node* T2=y->left;
 y->left=x;
 x->right=T2;
 x->height=max(getHeight(x->left),getHeight(x->right))+1;
 y->height=max(getHeight(y->left),getHeight(y->right))+1;
 return y;
}
int getBalance(struct Node* N)
{
 if (N==NULL)
 return 0;
 return getHeight(N->left)-getHeight(N->right);
}
struct Node* insert(struct Node* node,int key)
{
 if (node==NULL)
 return createNode(key);
 if (key<node->data)
 node->left=insert(node->left,key);
 else if (key>node->data)
 node->right=insert(node->right,key);
 else
 return node;
 node->height=1+max(getHeight(node->left),getHeight(node->right));
 int balance=getBalance(node);
 if (balance>1&&key<node->left->data)
 return rightRotate(node);
 if (balance<-1&&key>node->right->data)
 return leftRotate(node);
 if (balance>1&&key>node->left->data)
 {
 node->left=leftRotate(node->left);
 return rightRotate(node);
 }
 if (balance<-1&&key<node->right->data)
 {
 node->right=rightRotate(node->right);
 return leftRotate(node);
 }
 return node;
}
struct Node* minValueNode(struct Node* node)
{
 struct Node* current=node;
 while (current->left!=NULL)
 current=current->left;
 return current;
}
struct Node* deleteNode(struct Node* root,int key)
{
 if (root==NULL)
 return root;
 if (key<root->data)
 root->left=deleteNode(root->left,key);
 else if (key>root->data)
 root->right=deleteNode(root->right,key);
 else
 {
 if (root->left==NULL||root->right==NULL)
 {
 struct Node* temp=root->left?root->left:root->right;
 if (temp==NULL)
 {
 temp=root;
 root=NULL;
 }
 else
 *root=*temp;
 free(temp);
 }
 else
 {
 struct Node* temp=minValueNode(root->right);
 root->data=temp->data;
 root->right=deleteNode(root->right,temp->data);
 }
 }
 if (root==NULL)
 return root;
 root->height=1+max(getHeight(root->left),getHeight(root->right));
 int balance=getBalance(root);
 if (balance>1&&getBalance(root->left)>=0)
 return rightRotate(root);
 if (balance>1&&getBalance(root->left)<0)
 {
 root->left=leftRotate(root->left);
 return rightRotate(root);
 }
 if (balance<-1&&getBalance(root->right)<=0)
 return leftRotate(root);
 if (balance<-1&&getBalance(root->right)>0)
 {
 root->right=rightRotate(root->right);
 return leftRotate(root);
 }
 return root;
}
void inorder(struct Node* root)
{
 if (root!=NULL)
 {
 inorder(root->left);
 printf("%d ",root->data);
 inorder(root->right);
 }
}
void preorder(struct Node* root)
{
 if (root!=NULL)
 {
 printf("%d ",root->data);
 preorder(root->left);
 preorder(root->right);
 }
}
void postorder(struct Node* root)
{
 if (root!=NULL)
 {
 postorder(root->left);
 postorder(root->right);
 printf("%d ",root->data);
 }
}
int search(struct Node* root,int key)
{
 if (root==NULL)
 return 0;
 if (root->data==key)
 return 1;
 if (key<root->data)
 return search(root->left,key);
 return search(root->right,key);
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
 return root->height;
}
struct Node* maxValueNode(struct Node* node)
{
 struct Node* current=node;
 while (current->right!=NULL)
 current=current->right;
 return current;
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
 if (root==NULL)
 return;
 if (root->left!=NULL||root->right!=NULL)
 printf("%d ",root->data);
 printInternalNodes(root->left);
 printInternalNodes(root->right);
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
 if (d_node)
 {
 printf("Deleting deepest node with value %d\n",d_node->data);
 root=deleteNode(root,d_node->data);
 }
 return root;
}
int main()
{
 struct Node* root=NULL;
 int choice,key;
 printf("\n\n--- AVL Tree Operations ---\n");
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
 scanf("%d", &choice);
 switch (choice)
 {
 case 1:
 printf("Enter value to insert: ");
 scanf("%d",&key);
 root = insert(root,key);
 printf("Node inserted and balanced.\n");
 break;
 case 2:
 printf("Enter value to delete: ");
 scanf("%d",&key);
 root = deleteNode(root,key);
 printf("Node deleted (balanced).\n");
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
 case 10:
 {
 struct Node* minNode=minValueNode(root);
 if (minNode)
 printf("Minimum Node: %d\n",minNode->data);
 else
 printf("Tree is empty.\n");
 break;
 }
 case 11:
 {
 struct Node* maxNode=maxValueNode(root);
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
--- AVL Tree Operations ---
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
Enter value to insert: 17
Node inserted.
Enter your choice: 1
Enter value to insert: 24
Node inserted.
Enter your choice: 1
Enter value to insert: 36
Node inserted.
Enter your choice: 1
Enter value to insert: 43
Node inserted.
Enter your choice: 1
Enter value to insert: 50
Node inserted.
Enter your choice: 4
Inorder Traversal: 17 24 36 43 50
Enter your choice: 5
Preorder Traversal: 24 17 43 36 50
Enter your choice: 6
Postorder Traversal: 17 36 50 43 24
Enter your choice: 7
Enter value to search:50
Node found.
Enter your choice: 8
Total Nodes: 5
Enter your choice: 9
Height of Tree: 3
Enter your choice: 10
Minimum Node: 17
Enter your choice: 11
Maximum Node: 50
Enter your choice: 12
Leaf Nodes: 17 36 50
Enter your choice: 13
Internal Nodes: 24 43
Enter your choice: 2
Enter value to delete: 43
Node deleted if it existed.
Enter your choice: 3
Deleting deepest node with value 50
Enter your choice: 2
Enter value to delete: 24
Node deleted if it existed.
Enter your choice: 2
Enter value to delete: 17
Node deleted if it existed.
Enter your choice: 3
Deleting deepest node with value 36
Enter your choice: 14
Exiting…*/
