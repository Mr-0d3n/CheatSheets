#include "rat.h"
#include <iostream>

using namespace std;

int main()
{
    CRat *r1, *r2, *r3;
    r1 = new CRat();
    r1->squeak();
    CRat::showNum();
    r2 = new CRat();
    r3 = new CRat();
}