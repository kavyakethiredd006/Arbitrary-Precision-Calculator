#include <stdio.h>
#include "main.h"
int main(int argc, char *argv[])
{
int ret = read_and_validate(argc, argv);
 if(ret == FAILURE)
    return FAILURE;

    Dlist *head1 = NULL;
    Dlist *head2 = NULL;
    Dlist *result = NULL;
    Dlist *tail1 = NULL;
    Dlist *tail2 = NULL;
    Dlist *rtail = NULL; 
    
    int sign1 = 1, sign2 = 1;

    if(argv[1][0] == '-') sign1 = -1;
    if(argv[3][0] == '-') sign2 = -1;
    convert_string_to_list(argv[1], &head1);
    convert_string_to_list(argv[3], &head2);

    printf("\033[1;31mLIST1\033[0m: ");
    print_list(head1);

    printf("\033[1;31mLIST2\033[0m: ");
    print_list(head2);

   
     char ch = argv[2][0];
      
     
switch(ch)
 {
    case '+':
      {
        tail1 = head1;
         while(tail1->next)
           tail1 = tail1->next;

         tail2 = head2;
           while(tail2->next) 
             tail2 = tail2->next;
           
           if(sign1 == sign2)
            {
              addition(&head1, &head2, &result, &tail1, &tail2, &rtail);
            }
            else
           {
             int cmp = compare(head1, head2);
              if(cmp >= 0)
              {
                subtraction(&head1, &head2, &result, &tail1, &tail2, &rtail);
              }
             else
              {
               subtraction(&head2, &head1, &result, &tail2, &tail1, &rtail);
              }
            }
             printf("\033[1;31mRESULT\033[0m: ");
              if(sign1 == -1 || sign2 == -1)
               {
                 result->data=result->data * -1;
               }
                 print_number(result);
                printf("\033[1;33maddition successful\033[0m\n");
                 break;
    }
    case '-':
{
    tail1 = head1;
    while(tail1->next)
    {
      tail1 = tail1->next;
    } 

    tail2 = head2;
    while(tail2->next) 
    {
      tail2 = tail2->next;
    }
    sign2 = -sign2;   // A - B = A + (-B)

    if(sign1 == sign2)
    {
        addition(&head1, &head2, &result, &tail1, &tail2, &rtail);
    }
    else
    {
        int cmp = compare(head1, head2);

        if(cmp >= 0)
        {
            subtraction(&head1, &head2, &result, &tail1, &tail2, &rtail);
            
        }
        else
        {
            subtraction(&head2, &head1, &result, &tail2, &tail1, &rtail);
           
        }
    }

    printf("\033[1;31mRESULT\033[0m: ");
   if(sign1 == -1 && sign2 == -1)
   {
    result->data=result->data * -1;
   }
  
    print_number(result);
    printf("\033[1;33msubtraction successful\033[0m\n");
    break;
}
     case '*':
{
    if (head1 == NULL || head2 == NULL)
    {
        printf("\033[1;31mList Empty\n");
        return FAILURE;
    }

    tail1 = head1;
    while (tail1->next)
    {
        tail1 = tail1->next;
    }
    tail2 = head2;
    while (tail2->next)
    {
        tail2 = tail2->next;
    }

    multiplication(&head1, &head2, &result, &tail1, &tail2, &rtail);

    printf("\033[1;31mRESULT\033[0m: ");

    if(sign1 == -1 || sign2 == -1)
      result->data=result->data * -1;

    
    print_number(result);
    printf("\033[1;33mMultiplication successful\033[0m\n");
    break;
}
          case '/':
          {
          if(head1 == NULL || head2 == NULL)
          {
            printf("\033[1;31mListList Empty\n");
            return FAILURE;
          }
          tail1 = head1;
          while(tail1->next != NULL)
          {
            tail1=tail1->next;
          }
          tail2=head2;
          while(tail2->next != NULL)
          {
            tail2=tail2->next;
          }

         division(&head1,&head2,&result,&tail1,&tail2,&rtail);

          printf("\033[1;31mRESULT\033[0m: ");
          if(sign1 == -1 || sign2 == -1)
   {
    result->data=result->data * -1;
   }
          print_number(result);
          printf("\033[1;33mdivision successful\033[0m\n");
         break;
        }
     default: 
               printf("Invalid operator\n");
                return FAILURE;
   }

  
 
  return SUCCESS;
 }
 