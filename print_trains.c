#include <stdio.h>

#include "train.h"
#include "struct.h"

void print_trains(TRAIN* trninfo)
{
        TRAIN *temp = trninfo;
	printf("::~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~::\n");
	printf("|                              TRAIN LIST                                   |\n");
	printf("|~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~|\n");
        printf("| %-15s %-15s %-12s %-15s %-13s|\n",
               "Train Name", "Train Number", "Date", "From", "To");
        printf("|---------------------------------------------------------------------------|\n");

        while(temp != NULL)
        {
                printf("| %-15s %-15s %02d/%02d/%-4d %-15s %-15s|\n",
                       temp->train_name,
                       temp->train_number,
                       temp->tdate.day,
                       temp->tdate.month,
                       temp->tdate.year,
                       temp->source,
                       temp->destination);
                temp = temp->link;
        }
	printf("|---------------------------------------------------------------------------|\n");
}

