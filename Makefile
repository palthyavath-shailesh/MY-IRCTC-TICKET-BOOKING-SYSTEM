a.out: myirctc.o signup.o signin.o addtrain_info.o addtrain.o remove_train.o print_trains.o train_file.o reserve_ticket.o cancel_ticket.o booking_details.o
	gcc myirctc.o signup.o signin.o addtrain_info.o addtrain.o remove_train.o print_trains.o train_file.o reserve_ticket.o cancel_ticket.o booking_details.o

main.o: myirctc.c
	gcc -c myirctc.c -Iinclude

signup.o: signup.c
	gcc -c signup.c -Iinclude

signin.o: signin.c
	gcc -c signin.c -Iinclude

addtrain_info.o: addtrain_info.c
	gcc -c addtrain_info.c -Iinclude

