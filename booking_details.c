#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "booking.h"
#include "struct.h"

void booking_details()
{
	char trn_num[10];
	int day,month,year,seat_num;
	USRDTLS *details=NULL,*temp=NULL;
	details=syncdata(details,0);
	printf("::-------------------------------------------------------------------------::\n");
	printf("||                            	BOOKING DETAILS                            ||\n");
	printf("::-------------------------------------------------------------------------::\n");
	while(1)
	{
                printf("➤ Eneter the train number or 'E'(to exit from booking details window): ");
                scanf("%s",trn_num);
		if(trn_num[0]=='E')
			return;
        	while(1)
        	{
                	printf("ENTER THE DATE\n");
                	printf("       ➤ day:");
                	scanf("%d",&day);
                	printf("       ➤ month:");
                	scanf("%d",&month);
                	printf("       ➤ year:");
                	scanf("%d",&year);
                	if(((day)>31)||((month)>12)||(((year)!=2025)&&((year)!=2026)))
                        	printf("                      |***  INVALID DATE  ***|\n");
                	else
                        	break;
        	}
		printf("➤ Enetr the seat number : ");
		scanf("%d",&seat_num);
		temp=details;
		while(temp!=NULL)
		{
			if(!(strcmp(trn_num,temp->train_number)))
			{
				if((day==temp->date.day)&&(month==temp->date.month)&&(year==temp->date.year)\
						&&(temp->seatnumber==seat_num))
					break;
			}
			temp=temp->link;
		}
		if(temp==NULL)
		{
			printf("                         |***  DID NOT MATCH YOUR DETAILS  ***|\n");
		}
		else
		{
			printf("::-------------------------------------------------------------------------::\n");
			printf("      NAME             : %s\n",temp->name);
			printf("      AGE              : %s\n",temp->age);
			printf("      GENDER           : %s\n",temp->gender);
			printf("      TRAIN NUMBER     : %s\n",temp->train_number);
			printf("      SEAT NUMBER      : %d\n",temp->seatnumber);
			printf("      DATE(DD/MM/YYYY) : %d/%d/%d\n",temp->date.day,temp->date.month,temp->date.year);
			printf("::-------------------------------------------------------------------------::\n");
			//printf("%s        %d  %d   %d  %d  %s  %s  %s\n",temp->train_number,temp->date.day,\
					temp->date.month,temp->date.year,temp->seatnumber,\
					temp->name,temp->age,temp->gender);
		}
	}

}
