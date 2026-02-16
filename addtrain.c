#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "train.h"
#include "struct.h"

TRAIN* addtrain(TRAIN* trninfo)
{
        TRAIN *newtrain = NULL, *temp = NULL;
        int len;

        newtrain = calloc(1, sizeof(TRAIN));
	printf("::-------------------------------------------------------------------------::\n");
	printf("|                            ADDING  TRAIN                                  |\n");
	printf("::-------------------------------------------------------------------------::\n");

name:
        printf("➤ Enter the train name : ");
        fgets(newtrain->train_name, sizeof(newtrain->train_name), stdin);
        len = strlen(newtrain->train_name);
        newtrain->train_name[len - 1] = '\0';

number:
        printf("➤ Enter the train number : ");
        scanf("%s", newtrain->train_number);

date:
        while(1)
        {
                printf("➤ ENTER THE DATE\n");
                printf("          ➤ day: ");
                scanf("%d", &newtrain->tdate.day);
                printf("          ➤ month: ");
                scanf("%d", &newtrain->tdate.month);
                printf("          ➤ year: ");
                scanf("%d", &newtrain->tdate.year);

                if(newtrain->tdate.day > 31 ||
                   newtrain->tdate.month > 12 ||
                  (newtrain->tdate.year != 2025 &&
                   newtrain->tdate.year != 2026))
                        printf("                          |***  INVALID DATE PLEASE RE-  ***|  \n");
                else
                        break;
        }

        /* Check for duplicate schedule */
        temp = trninfo;
        while(temp != NULL)
        {
                if(strcmp(temp->train_name, newtrain->train_name) == 0 &&
                   strcmp(temp->train_number, newtrain->train_number) == 0 &&
                   temp->tdate.month == newtrain->tdate.month &&
                   temp->tdate.year == newtrain->tdate.year)
                {
                        if((newtrain->tdate.day - temp->tdate.day) < 3)
                        {
                                printf("                       |***  ON THIS DATE ALREADY SCHEDULED  ***|\n");
                                getchar();
                                goto name;
                        }
                }
                temp = temp->link;
        }

        printf("➤ ENTER YOUR JOURNEY\n");
        printf("             ➤ from: ");
        scanf("%s", newtrain->source);
        printf("             ➤ to: ");
        scanf("%s", newtrain->destination);

        printf("➤ ENTER NUMBER OF SEATS : ");
        scanf("%d", &newtrain->no_ofseats);

        newtrain->avail_seats = newtrain->no_ofseats;
        newtrain->seats_info.total_seats = newtrain->no_ofseats;
        newtrain->seats_info.waiting_list = 20;
        newtrain->seats_info.current_booking_seat_number = 0;

        /* Insert train into list */
        if(trninfo == NULL)
        {
                trninfo = newtrain;
        }
        else
        {
                temp = trninfo;
                while(temp->link != NULL)
                        temp = temp->link;
                temp->link = newtrain;
        }
	printf("::-------------------------------------------------------------------------::\n");
        printf("|                       TRAIN ADDED SUCCESSFULLY                            |\n");
        printf("::-------------------------------------------------------------------------::\n");

        return trninfo;
}

