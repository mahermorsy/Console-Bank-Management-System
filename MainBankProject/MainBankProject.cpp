#include <iostream>
#include <string>
#include "clsLoginscreen.h"
#include "clsTransferScreen.h"
#include "clsCurrency.h"
#include "clsUtil.h"


int main(){
	//clsTransferScreen::ShowTransferScreen();
	//To Test Login Screen While Loop To Allow User To Try Again If Login Failed
	//And To Allow User To Login Again After Logout
    while (true) {

        if (!clsLoginscreen::ShowLoginScreen()) {
            break;
        }
    }
    system("pause>0"); 

    clsUtil Object;
    cout << Object.MyMax<char>('y', 'c');

    clsInputValidate ValidateInputs; 
    cout<< "Is Number Between ? " << ValidateInputs.IsNumberBetween(10, 1, 20);
    float number;
    number = ValidateInputs.ReadNumber<float>();

    cout << "The Number You Entered Is : " << number << endl;
    return 0; 
   
}
