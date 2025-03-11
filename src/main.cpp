#include <iostream>
using namespace std;
#include "joueur.h"
#include "planete.h"

int main(){
    cout << "Hello World" << endl;
    float tab[2]= {1,2};
    Planete p(tab, 10, 5, 3);

    p.testRegression();
   
    return 0;
}