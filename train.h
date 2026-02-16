#ifndef TRAIN_H
#define TRAIN_H

#include "struct.h"


TRAIN* addtrain_info(TRAIN* trninfo);
TRAIN* addtrain(TRAIN* trninfo);
TRAIN* remove_train(TRAIN* trninfo);
void print_trains(TRAIN* trninfo);


TRAIN* synctrains(TRAIN* trninfo);
void savetrains(TRAIN* trninfo);

#endif

