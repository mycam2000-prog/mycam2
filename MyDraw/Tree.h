#ifndef _T_TREE_H_INCLUDED
#define _T_TREE_H_INCLUDED
#include <stdio.h>
#include <stdlib.h>
 
//#include "offset.h"

typedef char ElementType;
class COffsetPolygon;
typedef struct tagNode
{
		int m_id;
		int m_parent;
    ElementType data;
		COffsetPolygon * m_Offdata;
    struct tagNode* leftChild;      // 자식
    struct tagNode* rightSibling;   // 형제
} Node;
 
Node* CreateNode(ElementType newData);
Node* CreateNode(int id,int parent,COffsetPolygon * newData);
void DestroyNode(Node* node);
void DestroyTree(Node* root);
void AddChildNode(Node* parent, Node* child);
void PrintLevel(Node* node, int level);
void PrintTree(Node* node, int depth);
 
#endif