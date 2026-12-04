/*┌───────────────────────────────────────────────────────────────────────────┐*/
/*│                                                                           │*/
/*│  Transaction.cpp                                        ▒▒▒▒    ▒▒▒▒      │*/
/*│                                                         ▒▒▒▒    ▒▒▒▒      │*/
/*│  By: 0xK92JL4                                               ▒▒▒▒          │*/
/*│                                                           ▒▒▒▒▒▒▒▒        │*/
/*│  Created: 2026/11/20 23:02:25 by 0xK92JL4                 ▒▒▒▒▒▒▒▒        │*/
/*│  Updated: 2026/11/20 23:02:52 by 0xK92JL4                 ▒▒    ▒▒        │*/
/*│                                                                           │*/
/*└───────────────────────────────────────────────────────────────────────────┘*/

#include "db/Transaction.h"

Transaction::Transaction(Database &db)
    : _db(db)
    , _done(false)
{
    _db.exec("BEGIN");
}

Transaction::~Transaction()
{
    if (_done)
    {
        return;
    }
    try
    {
        _db.exec("ROLLBACK");
    }
    catch (...)
    {
        
    }
}

void Transaction::commit()
{
    _db.exec("COMMIT");
    _done = true;
}
