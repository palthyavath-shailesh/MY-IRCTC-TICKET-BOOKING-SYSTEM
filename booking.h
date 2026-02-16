#ifndef BOOKING_H
#define BOOKING_H

#include "struct.h"


void reserve_ticket(void);
void cancel_ticket(void);


void waitinglist(void);

int print_trn_seats(USRDTLS *details, int nofseats);
USRDTLS* datalink(USRDTLS *newdetails, USRDTLS *details);

USRDTLS* syncdata(USRDTLS* details, int wtglist);
void savedata(USRDTLS* details, int wtglist);


void booking_details(void);

#endif

