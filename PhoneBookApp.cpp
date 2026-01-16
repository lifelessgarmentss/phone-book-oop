#include "ConsoleUI.h"
#include "PostgresStorage.h"

int main()
{
    PostgresStorage db;

    ConsoleUI ui("contacts.txt");
    ui.run();
    return 0;
}
