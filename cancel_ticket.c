#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "booking.h"
#include "struct.h"

void cancel_ticket(void)
{
        USRDTLS *details = NULL, *prev = NULL, *temp = NULL;
        USRDTLS *wldetails = NULL, *wltemp = NULL;

        char trn_num[10];
        int day, month, year, seat_num;
        int tcan_succ = 0;

        /* Load booking & waiting list data */
        details   = syncdata(details, 0);
        wldetails = syncdata(wldetails, 1);

        /* Current date */
        time_t t = time(NULL);
        struct tm *rdate = localtime(&t);

	printf("::-------------------------------------------------------------------------::\n");
	printf("|                            TICKET CANCEL SYSTEM                           |\n");
	printf("::-------------------------------------------------------------------------::\n");

        printf("➤ Enter the train number :");
        scanf("%s", trn_num);

        /* Date input */
        while(1)
        {
		printf("➤ ENTER THE DATE (dd/mm/yyyy)\n");
                printf("               ➤ DAY : ");
 	        scanf("%d",&day);
                printf("               ➤ MONTH : ");
		scanf("%d",&month);
		printf("               ➤ YEAR : ");
		scanf("%d",&year);


                if(day > 31 || month > 12 ||
                  (year != 2025 && year != 2026))
                        printf("                         |***  INVALID DATE ***|   \n");
                else
                        break;
        }

        printf("➤ Enter the seat number : ");
        scanf("%d", &seat_num);

        /* Search in confirmed bookings */
        temp = details;
        prev = NULL;

        while(temp != NULL)
        {
                if(strcmp(trn_num, temp->train_number) == 0 &&
                   day == temp->date.day &&
                   month == temp->date.month &&
                   year == temp->date.year &&
                   seat_num == temp->seatnumber)
                {
                        /* Cancellation time check (within 3 days) */
                        if(!(((day - rdate->tm_mday) <= 3) &&
                             ((day - rdate->tm_mday) > 0) &&
                             ((month - (rdate->tm_mon + 1)) == 0) &&
                             ((year - (rdate->tm_year + 1900)) == 0)))
                        {
                                printf("                      /*** CANCELING TIME IS OVER ***/\n");
                                return;
                        }
                        break;
                }
                prev = temp;
                temp = temp->link;
        }

        if(temp == NULL)
        {
                printf("                            |*** DID NOT MATCH YOUR DETAILS ***|\n");
                return;
        }

        /* Remove from confirmed list */
        if(prev == NULL)
                details = temp->link;
        else
                prev->link = temp->link;

        tcan_succ = 1;

        /* Promote from waiting list if present */
        if(tcan_succ && wldetails != NULL)
        {
                wltemp = wldetails;
                wldetails = wldetails->link;

                wltemp->seatnumber = seat_num;

                if(prev == NULL)
                {
                        wltemp->link = details;
                        details = wltemp;
                }
                else
                {
                        wltemp->link = prev->link;
                        prev->link = wltemp;
                }

                /* Shift remaining waiting list seat numbers */
                wltemp = wldetails;
                while(wltemp != NULL)
                {
                        wltemp->seatnumber--;
                        wltemp = wltemp->link;
                }
        }

        /* Save updated data */
        savedata(details, 0);
        savedata(wldetails, 1);
	printf("::-------------------------------------------------------------------------::\n");
        printf("|*                    TICKET CANCELED SUCCESSFULLY                         *|\n");
	printf("::-------------------------------------------------------------------------::\n");
}

