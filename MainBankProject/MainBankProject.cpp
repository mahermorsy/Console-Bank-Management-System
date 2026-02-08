#include <iostream>
#include <string>
#include "clsLoginscreen.h"
#include "clsTransferScreen.h"
#include "clsCurrency.h"
#include "clsUtil.h"


int main(){
    
    while (true) {

        if (!clsLoginscreen::ShowLoginScreen()) {
            break;
        }
    }
    system("pause>0"); 

    clsUtil Object;
    cout << Object.MyMax<char>('y', 'c');

    clsInputValidate Objeeeee; 
    cout<< "IS Number Between ? " << Objeeeee.IsNumberBetween(10, 1, 20);
    float number;
    number = Objeeeee.ReadNumber<float>();

    cout << "The Number You Entered Is : " << number << endl;
    return 0; 
   
}
