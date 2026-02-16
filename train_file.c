#include <stdio.h>
#include <stdlib.h>

#include "train.h"
#include "struct.h"


TRAIN* synctrains(TRAIN* trninfo)
{
        TRAIN *newtrain = NULL, var, *temp = NULL;
        FILE *fptr = fopen("train_list.txt", "r");

        if(fptr == NULL)
        {
                printf("Technical ERROR: Unable to open train_list.txt\n");
                return trninfo;
        }

        while(fread(&var, sizeof(TRAIN), 1, fptr) == 1)
        {
                newtrain = calloc(1, sizeof(TRAIN));
                *newtrain = var;
                newtrain->link = NULL;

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
        }

        fclose(fptr);
        return trninfo;
}


void savetrains(TRAIN* trninfo)
{
        FILE *fptr = fopen("train_list.txt", "w");
        TRAIN *temp = trninfo;

        if(fptr == NULL)
        {
                printf("Technical ERROR: Unable to write train_list.txt\n");
                return;
        }

        while(temp != NULL)
        {
                fwrite(temp, sizeof(TRAIN), 1, fptr);
                temp = temp->link;
        }

        fclose(fptr);
}

