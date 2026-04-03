#include "main.h"
#include<string.h>
#include "ctype.h"

int read_and_validate(int argc, char *argv[])
{
    if(argc != 4)
    {
        printf("\033[1;31mInvalid\033[0m\n");
        return FAILURE;
    }
    if(argv[1] == NULL) // OPERAND 1-> ANY VALUES=ONLY INTEGERS
    {
        printf("\033[1;31mInvalid input\033[0m\n");
        return FAILURE;

    }
    if(strlen(argv[2]) != 1 || (argv[2][0] != '+' && argv[2][0] != '-'
                                          && argv[2][0] != '*'
                                          &&  argv[2][0] != '/'))// OPERATORS '+','-','*','/'
        {
           return FAILURE;
          }
   if(!is_num(argv[3]))// OPERAND 2->ANY VALUES = ONLY INTERGERS
   {
    printf("\033[1;31mInvalid input\033[0m\n");
    return FAILURE;
   }
   printf("\033[1;33mValidation successful!\033[0m\n"); 
   return SUCCESS;

}
int is_num(char *str) // ALL ARE DIGITS  //Checks if string contains only digits.
{
    int i=0;
    if(str[i] == '\0')
    {
        return 0;
    }
    if( str[i] == '+' || str[i] =='-')
    {
        i++;
    }
    while(str[i])
    {
        if(!isdigit(str[i]))
        {
            return 0;
        }
        i++;
    }
    return 1;
}

int convert_string_to_list(const char *str, Dlist **head)// CONVERTING STRING TO LIST->CHARACTER TO INTERGERS
{                                                         //Convert number string into linked list.
    int i = 0;

    if (str[i] == '+' || str[i] == '-')
        i++;

    while (str[i] != '\0')
    {
        Dlist *new = malloc(sizeof(Dlist));//CREAT NEW NODE
        if (new == NULL)
            return FAILURE;

        new->data = str[i] - '0';
        new->prev = NULL;
        new->next = NULL;

        if (*head == NULL)//HEAD EQUAL TO NULL
        {
            *head = new;
        }
        else
        {
            Dlist *temp = *head;
            while (temp->next != NULL)
            {
                temp = temp->next;
            }
            temp->next = new;
            new->prev = temp;
        }

        i++;
    }

    return SUCCESS;
}
void print_list(Dlist *head)
{
    if(head == NULL)
    {
        printf("List is empty");
    }
    else
    {
        printf("head-> ");
        while(head)
        {
            printf("%d <-",head->data);

            head = head->next;
            if(head)
            {
                printf("-> ");
            }
        }
        printf("Tail\n"); 
    }
}

void print_number(Dlist *head)
{
    if (head == NULL)
    {
        printf("0\n");
        return;
    }

    while (head != NULL)
    {
        printf("%d", head->data);
        head = head->next;
    }
    printf("\n");
}


int addition(Dlist **head1, Dlist **head2, Dlist **result, Dlist **tail1,Dlist **tail2, Dlist **rtail)
{
    int carry=0;
    int res;
    Dlist *tail1_temp = *tail1;
    Dlist *tail2_temp = *tail2;

   while(tail1_temp != NULL || tail2_temp != NULL || carry != 0)
   {
      res = carry; 
        if(tail1_temp != NULL)
        {
            res += tail1_temp->data;      
            tail1_temp = tail1_temp->prev; 
        }

        if(tail2_temp != NULL)
        {
            res += tail2_temp->data;       
            tail2_temp = tail2_temp->prev;
        }
     carry=res /10;
     res=res %10;

     
   insert_first(result,rtail,res);
     
   }
   return SUCCESS;
}
int insert_first(Dlist **head, Dlist **tail, int data)
{
    Dlist *new = malloc(sizeof(Dlist));
    if (new == NULL)
    {
        printf("Memory allocation failed\n");
        return FAILURE;
    }

    new->data = data;
    new->prev = NULL;
    new->next = *head;

    if (*head == NULL)
    {
        *head = new;
        *tail = new;
    }
    else
    {
        (*head)->prev = new;
        *head = new;
    }

    return SUCCESS;
}
int subtraction(Dlist **head1, Dlist **head2, Dlist **result,Dlist **tail1, Dlist **tail2, Dlist **rtail)
     {
       Dlist *temp1 = *tail1;
       Dlist *temp2 = *tail2;
       int borrow = 0;
       int res;
       Dlist *larger = *head1;
       Dlist *smaller = *head2;
       int len1 = 0;
       int len2 = 0;
       int negative = 0;
        
       Dlist *temp=*head1;

       while(temp)
       {
        len1++;
        temp = temp->next;
       }
        
       temp = *head2;
       while(temp)
       {
        len2++;
        temp = temp->next;
       }
    
      if(len1 < len2)// CHECK VALUES LESSTHEN 

      {
        larger = *head2;
        smaller = *head1;
        temp1 = *tail2;
        temp2 = *tail1;
        negative=1;
      }
      else if(len1 == len2)//COMPARE TWO VALUES
      {
        Dlist *temp1 = *head1;
        Dlist *temp2 = *head2;
        while(temp1 && temp2)
        {
            if(temp1->data < temp2->data)
            {
            larger = *head2;
            smaller = *head1;
            temp1 = *tail2;
            temp2 = *tail1;
            negative=1;
            break;
            }
        else if(temp1->data > temp2->data)
        {
            break;
        }
        temp1 = temp1->next;
        temp2 = temp2->next;
      }
      }
      while(temp1)
      {
        res = temp1->data - borrow;
        if(temp2)
        {
            res = res - temp2->data;
            temp2 = temp2->prev;
        }
        if(res < 0)
        {
            res = res +10;
            borrow = 1;
        }
        else
        borrow = 0;
    insert_first(result, rtail, res);
    temp1 = temp1->prev;
      }
      while(*result && (*result)->data == 0 && (*result)->next)//REMOVE ZEROS
      {
         Dlist *del = *result;
        *result = (*result)->next;
        (*result)->prev = NULL;
         free(del);
      }
      if(negative)
      {
        printf("Result is negative\n");
      }
      return SUCCESS;
    }
int multiplication(Dlist **head1, Dlist **head2, Dlist **result,
                   Dlist **tail1, Dlist **tail2, Dlist **rtail) 
{
    Dlist *temp2 = *tail2;
    int count = 0;

    while (temp2 != NULL)
    {
        Dlist *temp1 = *tail1;
        Dlist *res1 = NULL;  //HEAD FOR RESULT   
        Dlist *restail1 = NULL; //tailr for result 
        int carry = 0;

        for (int i = 0; i < count; i++)
        {
            insert_first(&res1, &restail1, 0);
        }
        while (temp1 != NULL || carry != 0)
        {
            int val1 = (temp1 != NULL) ? temp1->data : 0;
            
            int product = (val1 * temp2->data) + carry;
            insert_first(&res1, &restail1, product % 10);
            carry = product / 10;

            if (temp1 != NULL) temp1 = temp1->prev;
        }

      
        if (*result == NULL)
        {
            
            *result = res1;
            *rtail = restail1;
        }
        else
        {
            Dlist *res_sum = NULL;
            Dlist *res_sum_tail = NULL;
            
            addition(result, &res1, &res_sum, rtail, &restail1, &res_sum_tail);
            
            
            *result = res_sum;
            *rtail = res_sum_tail;
        }

        count++;
        temp2 = temp2->prev;
    }
    return SUCCESS;
}
// int division(Dlist **head1, Dlist **head2, Dlist **result,Dlist **tail1, Dlist **tail2, Dlist **rtail)

// {
//     if(compare(*head1, *head2) < 0)
//     {
//         insert_first(result, rtail, 0);
//         return SUCCESS;
//     }

//     if(compare(*head1, *head2) == 0)
//     {
//         insert_first(result, rtail, 1);
//         return SUCCESS;
//     }

//     Dlist *temp_head = *head1;
//     Dlist *temp_tail = *tail1;

//     int count = 0;

//     while(compare(temp_head, *head2) >= 0)
//     {
//         Dlist *sub_res = NULL;
//         Dlist *sub_tail = NULL;

//         subtraction(&temp_head, head2, &sub_res,&temp_tail, tail2, &sub_tail);

//         temp_head = sub_res;
//         temp_tail = sub_tail;

//         count++;
//     }

//     while(count > 0)
//     {
//         insert_first(result, rtail, count % 10);
//         count /= 10;
//     }

//     return SUCCESS;
// }
// int compare(Dlist *head1, Dlist *head2)
// {
//     int len1 = 0, len2 = 0;
//     Dlist *temp;

//     temp = head1;
//     while(temp)
//     {
//         len1++;
//         temp = temp->next;
//     }

//     temp = head2;
//     while(temp)
//     {
//         len2++;
//         temp = temp->next;
//     }

//     if(len1 > len2)
//         return 1;
//     else if(len1 < len2)
//         return -1;

//     while(head1 && head2)
//     {
//         if(head1->data > head2->data)
//             return 1;
//         else if(head1->data < head2->data)
//             return -1;

//         head1 = head1->next;
//         head2 = head2->next;
//     }

//     return 0;
// }
int division(Dlist **head1, Dlist **head2, Dlist **result,
             Dlist **tail1, Dlist **tail2, Dlist **rtail)
{
   
    if((*head2)->data == 0 && (*head2)->next == NULL)
    {
        printf("Error: Division by zero\n");
        return FAILURE;
    }

   
    if(compare(*head1, *head2) < 0)
    {
        insert_first(result, rtail, 0);
        return SUCCESS;
    }

 
    Dlist *temp_head = NULL;
    Dlist *temp_tail = NULL;
    Dlist *temp = *head1;

    while(temp)
    {
        insert_last(&temp_head, &temp_tail, temp->data);
        temp = temp->next;
    }

    insert_first(result, rtail, 0);

    Dlist *one = NULL;
    Dlist *one_tail = NULL;
    insert_first(&one, &one_tail, 1);

    while(compare(temp_head, *head2) >= 0)
    {
        Dlist *sub_res = NULL;
        Dlist *sub_tail = NULL;

        subtraction(&temp_head, head2, &sub_res,
                    &temp_tail, tail2, &sub_tail);


        free_list(&temp_head, &temp_tail);

        temp_head = sub_res;
        temp_tail = sub_tail;

       
        Dlist *new_res = NULL;
        Dlist *new_tail = NULL;

        addition(result, &one, &new_res,
                 rtail, &one_tail, &new_tail);

        free_list(result, rtail);

        *result = new_res;
        *rtail = new_tail;
    }
     free_list(&one, &one_tail);
    return SUCCESS;
}
int compare(Dlist *head1, Dlist *head2)
{
    int len1 = 0, len2 = 0;
    Dlist *temp;

    temp = head1;
    while(temp)
    {
        len1++;
        temp = temp->next;
    }

    temp = head2;
    while(temp)
    {
        len2++;
        temp = temp->next;
    }

    if(len1 > len2)
        return 1;
    else if(len1 < len2)
        return -1;

    while(head1 && head2)
    {
        if(head1->data > head2->data)
            return 1;
        else if(head1->data < head2->data)
            return -1;

        head1 = head1->next;
        head2 = head2->next;
    }

    return 0;
}
void insert_last(Dlist **head, Dlist **tail, int data)
{
    Dlist *new = malloc(sizeof(Dlist));
    new->data = data;
    new->next = NULL;
    new->prev = NULL;

    if(*head == NULL)
    {
        *head = *tail = new;
    }
    else
    {
        new->prev = *tail;
        (*tail)->next = new;
        *tail = new;
    }
}
void free_list(Dlist **head, Dlist **tail)
{
    Dlist *temp;

    while(*head)
    {
        temp = *head;
        *head = (*head)->next;
        free(temp);
    }

    *tail = NULL;
}