#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "booking.h"
#include "train.h"
#include "struct.h"

/* Global variables used across booking */
int wtglist;
int cnt, scnt, ncnt;
int tempday, tempmonth, tempyear;
int availseats;
char tempTrn_num[10];

void reserve_ticket(void)
{
	printf("::-------------------------------------------------------------------------::\n");
	printf("||                         TICKET RESERVATION                              ||\n");
	printf("::-------------------------------------------------------------------------::\n");
        USRDTLS *details = NULL, *newdetails = NULL, *tempdet = NULL;
        TRAIN *trninfo = NULL, info;

        int n_seats_toreserve, tktcnt = 0, i;
        int tseats = 0, ntkt = 0;

        /* Initialize globals */
        wtglist = 0;
        cnt = 0; scnt = 1; ncnt = 1;

        /* Load train and booking data */
        trninfo = synctrains(trninfo);
        details = syncdata(details, wtglist);

        newdetails = calloc(1, sizeof(USRDTLS));

        /* ===== Current date ===== */
        time_t t = time(NULL);
        struct tm *rdate = localtime(&t);

        /* ===== Train & date validation ===== */
        while(1)
        {
                FILE *fptr = fopen("train_list.txt", "r");

                printf("➤ Enter the train number : ");
                scanf("%s", newdetails->train_number);
                strcpy(tempTrn_num, newdetails->train_number);

                while(1)
                {
                        printf("➤ ENTER THE DATE (dd/mm/yyyy)\n");
			printf("               ➤ DAY : ");
                        scanf("%d",&newdetails->date.day);
			printf("               ➤ MONTH : ");
			scanf("%d",&newdetails->date.month);
			printf("               ➤ YEAR : ");
			scanf("%d",&newdetails->date.year);

                        tempday = newdetails->date.day;
                        tempmonth = newdetails->date.month;
                        tempyear = newdetails->date.year;

                        if(tempday > 31 || tempmonth > 12 ||
                          (tempyear != 2025 && tempyear != 2026))
                                printf("|                        |***  INVALID DATE  ***|                           |\n");
                        else
                                break;
                }

                while(fread(&info, sizeof(TRAIN), 1, fptr) == 1)
                {
                        cnt = 0;

                        if(strcmp(info.train_number, tempTrn_num) == 0)
                        {
                                cnt = 2;

                                if(info.tdate.day == tempday &&
                                   info.tdate.month == tempmonth &&
                                   info.tdate.year == tempyear)
                                {
                                        if(!((tempday - rdate->tm_mday) <= 3 &&
                                             (tempday - rdate->tm_mday) > 0))
                                        {
                                                cnt = 3;
                                                break;
                                        }
                                        else
                                        {
                                                availseats = info.avail_seats;
                                                cnt = 1;
                                                break;
                                        }
                                }
                        }
                }
                fclose(fptr);

                if(cnt == 1)
                        break;
                else if(cnt == 2)
                        printf("|                |***   Train not scheduled on this date  ***|              |\n");
                else if(cnt == 3)
                        printf("|                       |***  Reservation time over  ***|                   |\n");
                else
                        printf("|                       |***  Train number not found  ***|                  |\n");
        }

        /* ===== Display seats ===== */
        int booked = print_trn_seats(details, availseats);
        tseats = availseats;
        availseats -= booked;
	printf(" NO OF AVAILABLE SEATS: %d\n",availseats);

        if(!availseats)
        {
                printf("|                      |***  ALL SEATS BOOKED ***|                          |\n");
                printf("|  --> Continue with waiting list?                                          |\n");
		printf("|           1.YES  2.NO                                                     |\n➤ ");
                int ch;
                scanf("%d", &ch);
                if(ch == 1)
                        waitinglist();
                return;
        }

        /* ===== Booking tickets ===== */
        printf("➤ ENTER NUMBER OF SEATS TO RESERVE : ");
        scanf("%d", &n_seats_toreserve);

        for(i = n_seats_toreserve; i && availseats; i--)
        {
                ntkt++;
                tktcnt = 1;

                strcpy(newdetails->train_number, tempTrn_num);
                newdetails->date.day = tempday;
                newdetails->date.month = tempmonth;
                newdetails->date.year = tempyear;

                printf("➤ Enter passenger %d name: ", ntkt);
                scanf("%s", newdetails->name);

                printf("➤ Enter passenger %d age: ", ntkt);
                scanf("%s", newdetails->age);

                while(1)
                {
                        printf("➤ Enter gender (male/female): ");
                        scanf("%s", newdetails->gender);
                        if(!strcmp(newdetails->gender, "male") || !strcmp(newdetails->gender, "female"))
                                break;
			printf("|                        |***  INVALID GENDER  ***|                         |\n");
                }

                /* Seat selection */
                while(1)
                {
                        printf("➤ Enter seat number: ");
                        scanf("%d", &newdetails->seatnumber);

                        if(newdetails->seatnumber > tseats)
                                continue;

                        tempdet = details;
                        while(tempdet)
                        {
                                if(!strcmp(tempdet->train_number, tempTrn_num) &&
                                   tempdet->seatnumber == newdetails->seatnumber)
                                        break;
                                tempdet = tempdet->link;
                        }
                        if(tempdet == NULL)
                                break;
                }

                details = datalink(newdetails, details);
                newdetails = calloc(1, sizeof(USRDTLS));
                availseats--;
        }

        if(tktcnt)
        {
                savedata(details, wtglist);
		printf("::-------------------------------------------------------------------------::\n");
                printf("|*                     TICKETS BOOKED SUCCESSFULLY                         *|\n");
		printf("::-------------------------------------------------------------------------::\n");

        }
}

void waitinglist()
{
        int n_seats_toreserve,ntkt=0,i,nwl;
	wtglist=1;
	USRDTLS *wldetails=NULL,*wlnewdetails=NULL,*temp=NULL;

	wldetails=syncdata(wldetails,wtglist);

	//checking no of waiting list ticket reserved
        if(wldetails==NULL)
                nwl=0;
        else
        {
                temp=wldetails;
                while(temp!=NULL)
                {
                        nwl=temp->seatnumber;
                        temp=temp->link;
                }
        }
        printf("➤ NO OF RESERVED WAITING LIST IS : %d\n",nwl);

        printf("➤ ENETER THE NUMBER OF SEATS TO RESERVE : ");
        scanf("%d",&n_seats_toreserve);

        for(i=n_seats_toreserve;i;i--)
        {
		ntkt++;
		wlnewdetails=calloc(1,sizeof(USRDTLS));
                strcpy(wlnewdetails->train_number,tempTrn_num);
                wlnewdetails->date.day=tempday;
                wlnewdetails->date.month=tempmonth;
                wlnewdetails->date.year=tempyear;
                wlnewdetails->seatnumber=++nwl;
                printf("➤ Eneter person%dname:  ",ntkt);
                scanf("%s",wlnewdetails->name);
                printf("➤ Eneter person%d age:  ",ntkt);
                scanf("%s",wlnewdetails->age);
                while(1)
                {
                        printf("➤ enetr person%d gender(male/female):  ",ntkt);
                        scanf("%s",wlnewdetails->gender);
                        if((!(strcmp(wlnewdetails->gender,"male")))||(!(strcmp(wlnewdetails->gender,"female"))))
                                break;
                        else
                                printf("|                 |***  Not a valid gender  ***|                            |\n");
                }
                wldetails=datalink(wlnewdetails,wldetails);
        }
	savedata(wldetails,wtglist);
	printf("::-------------------------------------------------------------------------::\n");
	printf("|*          YOUR TICKETS SUCCESSFULLY BOOKED IN WAITING LIST               *|\n");
	printf("::-------------------------------------------------------------------------::\n");


}
int print_trn_seats(USRDTLS *details,int nofseats)
{
	int bkd=0;
	USRDTLS *tempdet=NULL;
	printf("|                       ----------------------------                        |\n");
	printf("|                            *:AVAILABLE SEATS:*                            |\n");
	printf("|			----------------------------			    |\n");
        for(int i=1;i<=nofseats;i++)
        {
                tempdet=details;
                cnt=0;
                while(tempdet!=NULL)
                {
                        if(!(strcmp(tempdet->train_number,tempTrn_num)))
                        {
                                if((((tempdet->date.month)==tempmonth)&&((tempdet->date.year)==tempyear)&&
                                                     ((tempdet->date.day)==tempday)))
                                {
                                        if(tempdet->seatnumber==i)
					{
                                                cnt=1;
						bkd++;
					}
                                }
                        }
                        tempdet=tempdet->link;
                }
                if(cnt==0)
                {

                          printf("%02d ",i);
                          scnt++;
                        if(scnt%3==0)
                        {
                                if(ncnt%2==1)
                                        printf("          ");
                                else
                                        printf("\n");
                        //      printf("%d ",i);
                                ncnt++;
                        }
                }
                else
                {
                        scnt++;
                        printf("%2c ",'-');
                        if(scnt%3==0)
                        {
                                if(ncnt%2==1)
                                        printf("          ");
                                else
                                        printf("\n");
                        //      printf("%d ",i);
                                ncnt++;
                        }

                }
        }
        printf("\n--[(-)booked]\n");
	return bkd;
}
USRDTLS* datalink(USRDTLS *newdetails,USRDTLS *details)
{
	USRDTLS*temp=NULL,*prev=NULL;
		if(details==NULL)
                {
                        details=newdetails;
                }
		else if(details->link==NULL)
		{
			if((details->seatnumber)<(newdetails->seatnumber))
				details->link=newdetails;
			else
			{
				newdetails->link=details;
			        details=newdetails;
			}
		}
                else
                {
                        temp=details;
		//	prev=details;
                        while(temp!=NULL)
                        {
				//prev=temp;
                                //temp=temp->link;
				if((temp->seatnumber)>(newdetails->seatnumber))
				{
					newdetails->link=temp;
					if(prev!=NULL)
						prev->link=newdetails;
					else
						details=newdetails;
					break;
				}
				else
				{
					if(temp->link==NULL)
					{
						temp->link=newdetails;
						break;
					}

				}
				prev=temp;
                                temp=temp->link;
                        }
                }
		//free(temp,prev);
		return details;
}
USRDTLS* syncdata(USRDTLS* details,int wtglist)
{
        USRDTLS* newdetails=NULL,var,*temp=NULL;
        FILE* fptr=NULL;
	if(wtglist==1)
	{
		fptr=fopen("waiting_list.txt","r");
	}
	else
	{
        	fptr=fopen("booking_list.txt","r");
	}
        if(fptr==NULL)
        {
                printf("Technical ERROR\n");
                exit(0);
        }
        while((fread(&var,sizeof(USRDTLS),1,fptr))==1)
        {
                newdetails=calloc(1,sizeof(USRDTLS));
                //strcpy(newtrain->train_name,var.train_name);
                //strcpy(newtrain->train_number,var.train_number);
                *newdetails=var;
                newdetails->link=NULL;
		details=datalink(newdetails,details);
        }
        fclose(fptr);
        return details;
}
void savedata(USRDTLS* details,int wtglist)
{
        FILE*fptr=NULL;
        USRDTLS*temp=NULL;
	if(wtglist==1)
                fptr=fopen("waiting_list.txt","w");
        else
                fptr=fopen("booking_list.txt","w");
        temp=details;
        while(temp!=NULL)
        {
                fwrite(temp,sizeof(USRDTLS),1,fptr);
                temp=temp->link;
        }
        fclose(fptr);
}
