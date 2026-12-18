#include<stdio.h>
#include<string.h>

struct node{
    char ch;
    int freq;
    struct node *left,*right;
};

struct newnode(char ch,int freq,struct node *left,struct node *right ){
    struct node *n=malloc(sizeof(struct node));
    n->ch=ch;
    n->freq=freq;
    n->left=left;
    n->right=right;
    return n;
}
int smallest(struct node *list[],int count){
    int min=0;
    for(int i=1;i<count;i++){
        if(list[i]->freq<list[min]->freq){
            min=i;
        }
    }
    return min;
}
void printcode(struct node *list,char code[],int depth){
    if(root->left==NULL && root->right==NULL){
        code[depth]='\0';
        printf("%c : %s\n",root->ch;code);
        
    }
}
