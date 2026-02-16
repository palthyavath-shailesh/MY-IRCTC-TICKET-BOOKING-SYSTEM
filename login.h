#ifndef LOGIN_H
#define LOGIN_H

#include "struct.h"

LOGIN* signup(LOGIN* head);
int    signin(LOGIN* head);

LOGIN* syncfile(LOGIN* head);
void   savefile(LOGIN* head);

int passformatecheck(char *pass);

#endif

