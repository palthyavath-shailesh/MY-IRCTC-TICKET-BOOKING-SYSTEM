#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "login.h"
#include "struct.h"

/*
    return values:
    0 -> login failed
    1 -> normal user
    2 -> admin user
*/
int signin(LOGIN* head)
{
        int cnt = 0;          // login attempt count
        LOGIN log;            // local variable (no dynamic memory)
        LOGIN *temp = NULL;
	printf("::-------------------------------------------------------------------------::\n");
	printf("|                              LOGIN                                        |\n");
	printf("::-------------------------------------------------------------------------::\n");
name:
        printf("➤ Enter The Username : ");
        scanf("%s", log.username);

pass:
        printf("➤ Enter The password : ");
        scanf("%s", log.password);

        temp = head;

        while(temp != NULL)
        {
                /* Username match */
                if(strcmp(log.username, temp->username) == 0)
                {
                        /* Password match */
                        if(strcmp(log.password, temp->password) == 0)
                        {
				printf("::-------------------------------------------------------------------------::\n");
                                printf("|                              SUCCESSFULLY LOGGED IN                       |\n");
                                printf("                          WELCOME TO MY IRCTC %s\n",log.username);
				printf("::-------------------------------------------------------------------------::\n");
                                /* Admin check (hardcoded) */
                                if(strcmp(log.username, "shailesh") == 0)
                                        return 2;   // admin

                                return 1;          // normal user
                        }
                        else
                        {
                                printf("|                  |***      Incorrect password    ***|                     |\n");
				cnt++;
                                if(cnt < 3)
                                        goto pass;
                                break;
                        }
                }
                temp = temp->link;
        }

        /* Username not found or max attempts */
        cnt++;
        if(cnt < 3)
        {
                printf("|                    |***  Incorrect username   ***|                        |\n");
                goto name;
        }

        printf("| |***   You have reached max login attempts. Try again after 5min.  ***|   |\n");
	printf("::-------------------------------------------------------------------------::\n");

        return 0;
}

