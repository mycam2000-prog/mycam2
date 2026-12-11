#include "stdafx.h"
#include "Tree.h"
#include "offset.h"
 
/* 노드 생성 */
Node* CreateNode(ElementType newData)
{
    Node* newNode = (Node*) malloc(sizeof(Node));
 
    newNode->data = newData;
    newNode->leftChild = NULL;
    newNode->rightSibling = NULL;
     
    return newNode;
}
 
Node* CreateNode(int id,int parent,COffsetPolygon * newData)
{
    Node* newNode = (Node*) malloc(sizeof(Node));
 
		newNode->m_id = id;
		newNode->m_parent = parent;
    newNode->m_Offdata = new COffsetPolygon();
		int cnt = newData->GetSize();
		for(int i = 0; i < cnt; i++)
		{
			newNode->m_Offdata->Add(newData->GetAt(i));
		}
    newNode->leftChild = NULL;
    newNode->rightSibling = NULL;
     
    return newNode;
}
 
/* 노드 파괴 */
void DestroyNode(Node* node)
{
    free(node);
}
 
/* 트리 파괴(재귀함수) */
void DestroyTree(Node* root)
{
    // 루트의 형제가 존재한다면 형제를 파괴
    if(root->rightSibling != NULL)
        DestroyTree(root->rightSibling);
     
    // 루트의 자식이 존재한다면 자식을 파괴
    if(root->leftChild != NULL)
        DestroyTree(root->leftChild);
 
    root->rightSibling = NULL;
    root->leftChild = NULL;
     
    DestroyNode(root);
}
 
/* 자식노드 추가 */
void AddChildNode(Node* parent, Node* child)
{
    // 부모의 자식 노드가 존재하지 않는다면 추가
    if(parent->leftChild == NULL)
        parent->leftChild = child;
    else
    {
        // 부모의 자식 노드가 존재한다면
        // 자식 노드의 형제 노드에 연결
        Node* tempNode = parent->leftChild;
        while(tempNode->rightSibling != NULL)
            tempNode = tempNode->rightSibling;
 
        tempNode->rightSibling = child;
    }
}
 
/* 특정 레벨 출력 */
void PrintLevel(Node* node, int level)
{
    int depth = 0;
    Node* tempChild = node;
    Node* tempParent = node;
     
    // 레벨에 도달할때까지 반복
    while(depth <= level)
    {
        if(depth == level)
        {
            // 해당 레벨의 노드가 존재한다면
            while(tempChild != NULL)
            {
                // 데이터를 출력하고 형제 노드로 이동한다.
                printf("%c ", tempChild->data);
                tempChild = tempChild->rightSibling;
            }
 
            // 부모 노드의 형제 노드가 존재한다면 
            // 그 노드의 자식 노드들도 출력해줘야 한다.
            if(tempParent->rightSibling != NULL)
            {   
                tempParent = tempParent->rightSibling;
                tempChild = tempParent->leftChild;
            }
            // 부모 노드의 형제 노드가 존재하지 않으면 종료
            else
                break;
        }
        // 깊이와 레벨이 맞지 않으면
        else
        {
            // 부모노드를 저장하고
            tempParent = tempChild;
            // 한단계 내려간다.
            tempChild = tempChild->leftChild;
            depth++;
        }
    }
 
    printf("\n");
}
 
/* 트리 출력(재귀함수 사용) */
void PrintTree(Node* node, int depth)
{
    int i = 0;
    for(i = 0; i < depth; i++)
        printf(" ");
     
    printf("%c\n", node->data);
 
    if(node->leftChild != NULL)
        PrintTree(node->leftChild, depth + 1);
 
    if(node->rightSibling != NULL)
        PrintTree(node->rightSibling, depth);
}