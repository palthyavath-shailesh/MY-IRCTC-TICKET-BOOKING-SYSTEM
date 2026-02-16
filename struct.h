#ifndef STRUCTURES_H
#define STRUCTURES_H

/* DATE STRUCTURE  */
typedef struct date
{
    int day;
    int month;
    int year;
} DATE;


/* SEATS STRUCTURE  */
typedef struct seats
{
    int total_seats;
    int waiting_list;
    int current_booking_seat_number;
} SEATS;


/* TRAIN STRUCTURE  */
typedef struct train
{
    char train_name[20];
    char train_number[10];
    DATE tdate;
    char source[15];
    char destination[15];
    int no_ofseats;
    SEATS seats_info;
    int avail_seats;
    struct train *link;
} TRAIN;


/* LOGIN STRUCTURE  */
typedef struct login
{
    char username[20];
    char password[20];
    struct login *link;
} LOGIN;


/* USER DETAILS STRUCTURE  */
typedef struct userdetails
{
    char train_number[10];
    DATE date;
    int seatnumber;
    char name[20];
    char age[3];
    char gender[6];
    struct userdetails *link;
} USRDTLS;

#endif

