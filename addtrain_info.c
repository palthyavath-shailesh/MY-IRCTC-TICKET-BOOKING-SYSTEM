#include <stdio.h>
#include <stdlib.h>

#include "train.h"
#include "struct.h"
TRAIN* addtrain_info(TRAIN*trninfo)
{
	int choice;
	while(1)
	{
		printf("::~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~::\n");
	        printf("||                          TRAIN MANAGEMENT MENU                          ||\n");
        	printf("::~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~::\n");
       		printf("|  1: Add train                                                             |\n");
        	printf("|  2: Remove train                                                          |\n");
        	printf("|  3: print train details                                                   |\n");
        	printf("|  4: logout                                                                |\n");
        	printf("::-------------------------------------------------------------------------::\n");

		printf("➤ Enter your choice : ");
		scanf("%d",&choice);
		getchar();
		switch(choice)
		{
			case 1:
				trninfo=addtrain(trninfo);
				savetrains(trninfo);
				break;
			case 2:
				trninfo=remove_train(trninfo);
				savetrains(trninfo);
				break;
			case 3:
				print_trains(trninfo);
				break;
			case 4:
				return trninfo;
		}
	}
}
