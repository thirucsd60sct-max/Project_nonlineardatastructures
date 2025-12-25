#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#define ALPHABET_SIZE 26
struct TrieNode
{
 struct TrieNode* children[ALPHABET_SIZE];
 bool isEndOfWord;
};
struct TrieNode* createNode()
{
 struct TrieNode* node=(struct TrieNode*)malloc(sizeof(struct TrieNode));
 node->isEndOfWord=false;
 for(int i=0;i<ALPHABET_SIZE;i++)
 node->children[i]=NULL;
 return node;
}
void insert(struct TrieNode* root,const char* word)
{
 struct TrieNode* current=root;
 for(int i=0;i<strlen(word);i++)
 {
 int index=word[i]-'a';
 if(current->children[index]==NULL)
 {
 current->children[index]=createNode();
 }
 current=current->children[index];
 }
 current->isEndOfWord=true;
}
bool search(struct TrieNode* root,const char* word) {
 struct TrieNode* current=root;
 for(int i=0;i<strlen(word);i++)
 {
 int index=word[i]-'a';
 if(current->children[index]==NULL)
 return false;
 current=current->children[index];
 }
 return (current!=NULL&&current->isEndOfWord);
}
bool isEmpty(struct TrieNode* node)
{
 for(int i=0;i<ALPHABET_SIZE;i++)
 {
 if(node->children[i]!=NULL)
 return false;
 }
 return true;
}
struct TrieNode* deleteHelper(struct TrieNode* root, const char* word, int depth)
{
 if(root == NULL)
 return NULL;
 if(depth == strlen(word))
 {
 if(root->isEndOfWord)
 root->isEndOfWord=false;
 if(isEmpty(root))
 {
 free(root);
 root = NULL;
 }
 return root;
 }
 int index=word[depth]-'a';
 root->children[index]=deleteHelper(root->children[index],word,depth+1);
 if(isEmpty(root)&&!root->isEndOfWord)
 {
 free(root);
 root=NULL;
 }
 return root;
}
void deleteWord(struct TrieNode* root,const char* word)
{
 deleteHelper(root, word, 0);
}
void displayHelper(struct TrieNode* root,char* wordArray,int level) {
 if(root->isEndOfWord)
 {
 wordArray[level]='\0';
 printf("%s\n",wordArray);
 }
 for(int i=0;i<ALPHABET_SIZE;i++)
 {
 if(root->children[i])
 {
 wordArray[level]=i+'a';
 displayHelper(root->children[i],wordArray,level+1);
 }
 }
}
void display(struct TrieNode* root) {
 char wordArray[100];
 displayHelper(root,wordArray,0);
}
int main()
{
 struct TrieNode* root=createNode();
 int choice;
 char word[100];
 printf("\n--- Trie Operations ---\n");
 printf("1. Insert Word\n");
 printf("2. Search Word\n");
 printf("3. Delete Word\n");
 printf("4. Display Trie Words\n");
 printf("5. Exit\n");
 while(1)
 {
 printf("Enter your choice: ");
 scanf("%d",&choice);
 switch(choice)
 {
 case 1:
 printf("Enter word to insert: ");
 scanf("%s", word);
 insert(root, word);
 break;
 case 2:
 printf("Enter word to search: ");
 scanf("%s", word);
 if(search(root, word))
 printf("Word \"%s\" found\n", word);
 else
 printf("Word \"%s\" not found\n", word);
 break;
 case 3:
 printf("Enter word to delete: ");
 scanf("%s", word);
 deleteWord(root, word);
 break;
 case 4:
 printf("Words stored in trie:\n");
 display(root);
 break;
 case 5:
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
--- Trie Operations ---
1. Insert Word
2. Search Word
3. Delete Word
4. Display Trie Words
5. Exit
Enter your choice: 1
Enter word to insert: Data
Enter your choice: 1
Enter word to insert: Structures
Enter your choice: 1
Enter word to insert: Sona
Enter your choice: 1
Enter word to insert: CSD
Enter your choice: 1
Enter word to insert: Department
Enter your choice: 2
Enter word to search: Sona
Word Sona found
Enter your choice: 4
Words stored in trie:
csd
data
department
sona
structures
Enter your choice: 3
Enter word to delete: CSD
Enter your choice: 3
Enter word to delete: Department
Enter your choice: 5
Exiting…*/
