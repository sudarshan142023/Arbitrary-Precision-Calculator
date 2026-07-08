#include "2head.h"

int multiplication(Dlist *head1, Dlist *head2,Dlist **res_head,Dlist *tail1, Dlist *tail2,Dlist **res_tail)
{
    Dlist *temp_result_head = NULL;
    Dlist *temp_result_tail = NULL;

    int shift = 0;

    while (tail2)
    {
        Dlist *partial_head = NULL;
        Dlist *partial_tail = NULL;

        int carry = 0;
        Dlist *temp1 = tail1;

        while (temp1)
        {
            int product = temp1->data * tail2->data + carry;

            insert(&partial_head, &partial_tail, product % 10);

            carry = product / 10;

            temp1 = temp1->prev;
        }

        if (carry)
            insert(&partial_head, &partial_tail, carry);

        for (int i = 0; i < shift; i++)
            insert(&partial_tail, &partial_tail, 0);

        Dlist *new_head = NULL;
        Dlist *new_tail = NULL;

        addition(temp_result_head,partial_head,&new_head,get_tail(temp_result_head),get_tail(partial_head),&new_tail);

        free_list(&temp_result_head);
        free_list(&partial_head);

        temp_result_head = new_head;
        temp_result_tail = new_tail;

        tail2 = tail2->prev;
        shift++;
    }

    *res_head = temp_result_head;
    *res_tail = temp_result_tail;

    return SUCCESS;
}