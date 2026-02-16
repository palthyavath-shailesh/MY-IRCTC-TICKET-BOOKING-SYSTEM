#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "train.h"
#include "struct.h"


TRAIN* remove_train(TRAIN* trninfo)
{
        TRAIN *temp = trninfo, *prev = NULL;
        char trn_num[10];
        int day, month, year;

	printf("::-------------------------------------------------------------------------::\n");
	printf("|                              REMOVING TRAIN                               |\n");
	printf("::-------------------------------------------------------------------------::\n");
        while(1)
        {
                printf("➤ Enter the train number to remove : ");
                scanf("%s", trn_num);

                while(1)
                {
                        printf("➤ ENTER THE DATE\n");
                        printf("           ➤ day: ");
                        scanf("%d", &day);
                        printf("           ➤ month: ");
                        scanf("%d", &month);
                        printf("           ➤ year: ");
                        scanf("%d", &year);

                        if(day > 31 || month > 12 ||
                          (year != 2025 && year != 2026))
                                printf("                             |***  INVALID DATE  ***|\n");
                        else
                                break;
                }

                temp = trninfo;
                prev = NULL;

                while(temp != NULL)
                {
                        if(strcmp(temp->train_number, trn_num) == 0 &&
                           temp->tdate.day == day &&
                           temp->tdate.month == month &&
                           temp->tdate.year == year)
                        {
                                /* Remove node */
                                if(prev == NULL)
                                        trninfo = temp->link;
                                else
                                        prev->link = temp->link;

                                free(temp);

				printf("::-------------------------------------------------------------------------::\n");
                                printf("|*                            TRAIN REMOVED SUCCESSFULLY                   *|\n");
				printf("::-------------------------------------------------------------------------::\n");
                                return trninfo;
                        }
                        prev = temp;
                        temp = temp->link;
                }
                printf("                        |***  Train not found. Re-enter details.  ***|\n");
        }
}

