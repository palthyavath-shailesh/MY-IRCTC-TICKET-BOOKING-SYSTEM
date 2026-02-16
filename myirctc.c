//myirctc.c

#include <stdio.h>
#include <stdlib.h>

//#include "struct.h"
#include "login.h"
#include "train.h"
#include "booking.h"


int main()
{
        int choice,acc;
	LOGIN*head=NULL;
	// Load user data from file into linked list
	head=syncfile(head);

	
	TRAIN*trninfo=NULL;
	// Load train information from file
	trninfo=synctrains(trninfo);
	printf("\n");
        printf("|***************************************************************************|\n");
        printf("||                           WELCOME TO MY IRCTC                           ||\n");
        printf("|***************************************************************************|\n");
	
        while(1)
        {
		printf("::~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~::\n");
		printf("||                                LOGIN MENU                               ||\n");
    		printf("|~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~|\n");
    		printf("|   1: Create New Account                                                   |\n");
    		printf("|   2: Existing User Login                                                  |\n");
    		printf("|   3: Exit Application                                 		    |\n");
    		printf("::-------------------------------------------------------------------------::\n");
    		printf("➤  Select Option : ");
		//printf("\n===== IRCTC LOGIN MENU =====\n");
                //printf("1:sign-up\n2:sign-in\n");

                scanf("%d",&choice);
                switch(choice)
                {
                        case 1:// Register a new user
			       head=signup(head);
			       savefile(head);
                               break;
			case 2:
			       // Sign-in existing user
               	    	       // signin() returns:
                      	       // 1 -> normal user
               		       // 2 -> admin
			       if(acc=signin(head))
			       {
				       if(acc==2)
					       trninfo=addtrain_info(trninfo);
				       if(acc==1)
				       		goto menu2; // Go to reservation menu
			       }
			       printf("|:-------------------------------------------------------------------------:|\n");
			       printf("|                         SUCCESSFULLY LOGGED OUT                           |\n");
			       printf("|:-------------------------------------------------------------------------:|\n");
			       break;
			case 3:
				       exit(0);
			default:
			       printf("                |***  PLEASE CHOOSE THE PROPER OPTION  ***|\n");
                }
        }
menu2:
	// Display available train list
	//printf("/*TRAIN LIST*/\n");
	print_trains(trninfo);
	while(1)
	{
		printf("::~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~::\n");
	    	printf("||                              BOOKING SYSTEM                             ||\n");
	    	printf("::~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~::\n");
	     	printf("|   1:  →  Reserve Ticket                                                   |\n");
		printf("|   2:  →  Cancel Ticket                                                    |\n");
                printf("|   3:  →  View Booking Details                                             |\n");
                printf("|   4:  →  Exit                                                             |\n");
                printf("|:-------------------------------------------------------------------------:|\n");
                printf("➤  Enter Choice : ");
		scanf("%d",&choice);
		switch(choice)
		{
			case 1:
				// Reserve a train ticket
				reserve_ticket();
				break;
			case 2:
				// Cancel booked ticket
				cancel_ticket();
				break;
			case 3:
				// Display booking details
				booking_details();
				break;
			case 4:
				// Exit from application
				exit(0);
			default:
				printf("|                |***  PLEASE CHOOSE THE PROPER OPTION  ***|                |\n");
		
		}
		
	}
}
