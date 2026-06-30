/*
        问题：给你一个链表的头节点 head 和一个特定值 x ，请你对链表进行分隔，
        使得所有 小于 x 的节点都出现在 大于或等于 x 的节点之前。
        你应当 保留 两个分区中每个节点的初始相对位置。

    示例1：
        输入：head = [1,4,3,2,5,2], x = 3
        输出：[1,2,2,4,3,5]
    示例 2：

        输入：head = [2,1], x = 2
        输出：[1,2]

*/



#include<stdio.h>
#include<stdlib.h>



struct ListNode {
    int val;
    struct ListNode* next;
};


struct ListNode* partition(struct ListNode* head, int x) {
    if (head == NULL || head->next == NULL)
        return head;
    struct ListNode* pre = (struct ListNode*)malloc(sizeof(struct ListNode));
    struct ListNode* curp = pre;
    struct ListNode* aft = (struct ListNode*)malloc(sizeof(struct ListNode));
    struct ListNode* cura = aft;
    struct ListNode* curr = head;

    while (curr != NULL)
    {

        if (curr->val >= x)
        {
            cura->next = curr;
            cura = cura->next;
        }
        else
        {
            curp->next = curr;
            curp = curp->next;
        }
        curr = curr->next;
    }
    cura->next = NULL;
    curp->next = aft->next;
    free(aft);
    struct ListNode* result = pre->next;
    free(pre);
    return result;




}