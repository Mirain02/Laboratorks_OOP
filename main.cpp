#include <clocale>
#ifdef _WIN32
#include <cstdlib>
#endif
#include "subj.h"

int main()
{
#ifdef _WIN32
    system("chcp 65001 > nul");
#else
    setlocale(LC_ALL, "ru_RU.UTF-8");
#endif

    SubjList myList;
    myList.run();
    return 0;
}