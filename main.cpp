//
//  main.cpp
//  Assignment5
//
//  Created by Harvy Barsoom on 5/24/20.
//  Copyright © 2020 Harvy Barsoom. All rights reserved.
//

#include <iostream>
#include "Account.h"
#include "Action.h"
#include "BSTree.h"
#include "Manager.h"
#include <iomanip>


int main(int argc, const char * argv[]) {

    // Usage: ./firm [accounts-file] [transactions-file]
    // Defaults to the sample files in data/ when no files are given.
    if (argc != 1 && argc != 3) {
        cerr << "usage: " << argv[0] << " [accounts-file transactions-file]" << endl;
        return 2;
    }
    const char* accountPath = (argc == 3) ? argv[1] : "data/accounts.txt";
    const char* actionPath  = (argc == 3) ? argv[2] : "data/transactions.txt";

//manager object used to build tree
    Manager m;

    ifstream accountInfo(accountPath), actionInfo(actionPath);
    if (!accountInfo) {
        cerr << "Could not open " << accountPath << endl;
        return 2;
    }
    if (!actionInfo) {
        cerr << "Could not open " << actionPath << endl;
        return 2;
    }

    m.buildTree(accountInfo);
    m.buildQueue(actionInfo);

    m.runQueue();
    m.printEndOfDayReport();
    
    return 0;
}
