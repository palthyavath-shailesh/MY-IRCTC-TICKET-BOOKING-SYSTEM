#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "login.h"
#include"struct.h"
LOGIN* signup(LOGIN* head)
{
        int rpass;
        LOGIN *newlogin=NULL,*temp=NULL;

	// Allocate memory for new user
	newlogin=calloc(1,sizeof(LOGIN));

	temp=head;
	printf("\n");
        printf("::~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~::\n");
        printf("|-                              CREATE ACCOUNT                             -|\n");
        printf("|~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~|\n");
        printf("|                    Please enter your details below                        |\n");
        printf("|                  -----------------------------------                      |\n");
loginagain:
        rpass=0;
	printf("➤ Enter The Username : ");
        scanf("%s",newlogin->username);

	// Check for duplicate username
	while((temp)!=NULL)
	{
		if(!(strcmp(temp->username,newlogin->username)))
		{
			printf("|                |***  Username is already exist..  ***|                    |\n");
	 		goto loginagain;
		}
		temp=temp->link;
	}
        printf("➤ Enter The Password : ");
        while(1)
        {
                scanf("%s",newlogin->password);

		 // Maximum retry limit
                if(rpass==5)
                {
                        printf("\n|  |***  Max Attempt Reached Please Try Again After 5min.  ***|              |\n");
                        printf("::-------------------------------------------------------------------------::\n");
                        goto loginagain;
                }

		// Check password format
                if(passformatecheck(newlogin->password))
                {
			printf("::-------------------------------------------------------------------------::\n");
                        printf("|                      Account created successfully                         |\n");
			printf("::-------------------------------------------------------------------------::\n");
                        break;
                }
                else
                {
                        printf("|                  ***  Incorrect format   ***                              |\n");
                        printf("|  ***  Password Must contain 8 chars, A-Z, a-z, 0-9, special.   ***        |\n");
			printf("➤ Re-Enetr the password :");
                        rpass++;
                }
		
	}

	// Insert new node into linked list
	if(head==NULL)
	{
		head=newlogin;
	}
	else
	{
		temp=head;
		while((temp->link)!=NULL)
			temp=temp->link;
		temp->link=newlogin;
	}
	return head;
}

int passformatecheck(char *pass)
{
        int cap=0,lowr=0,numc=0,spl=0,charcnt=0;
        for(int i=0;pass[i]!='\0';i++)
        {
                charcnt++;
                if((pass[i]>=65)&&(pass[i]<=90))
                        cap=1;
                else if((pass[i]>=97)&&(pass[i]<=122))
                        lowr=1;
                else if((pass[i]>=48)&&(pass[i]<=57))
                        numc=1;
                else
                        spl=1;
        }
        if((cap==1)&&(lowr==1)&&(numc==1)&&(spl==1)&&(charcnt>=8))
                return 1;
        else
                return 0;
}
LOGIN* syncfile(LOGIN* head)
{
        LOGIN* newlogin=NULL,var,*temp=NULL;
        FILE* fptr=NULL;
        fptr=fopen("usr_logins.txt","r");
        if(fptr==NULL)
        {
                printf("Technical ERROR\n");
                return NULL;
        }
        while((fread(&var,sizeof(LOGIN),1,fptr))==1)
        {
                newlogin=calloc(1,sizeof(LOGIN));
                strcpy(newlogin->username,var.username);
                strcpy(newlogin->password,var.password);
                if(head==NULL)
                {
                        head=newlogin;
                }
                else
                {
                        temp=head;
                        while((temp->link)!=NULL)
                        {
                                temp=temp->link;
                        }
                        temp->link=newlogin;
                }
        }
        fclose(fptr);
        return head;
}
void savefile(LOGIN*head)
{
        FILE*fptr=NULL;
        LOGIN*temp=NULL;
        fptr=fopen("usr_logins.txt","w");
        temp=head;
        while(temp!=NULL)
        {
                fwrite(temp,sizeof(LOGIN),1,fptr);
                temp=temp->link;
        }
        fclose(fptr);
}

