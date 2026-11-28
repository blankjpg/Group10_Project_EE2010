#include <iostream>
#include <cassert>
#include "ApplePayPayment.h"
#include "CardPayment.h"

// TIP To <b>Run</b> code, press <shortcut actionId="Run"/> or click the <icon src="AllIcons.Actions.Execute"/> icon in the gutter.
void testApplePayPayment()
{
    ApplePayPayment payment(2.0, "token123", 1 );
    assert(payment.processPayment() == true);

}

void testCardPayment()
{
    //CY01 - Valid Card Payment
    CardPayment payment(2.0, "1234", 1 );
    assert(payment.processPayment() == true);
}

int main() {
    std::cout<< "helloe timone";
    // TIP Press <shortcut actionId="RenameElement"/> when your caret is at the <b>lang</b> variable name to see how CLion can help you rename it.
    auto lang = "C++";
    std::cout << "Hello and welcome to " << lang << "!\n";

    for (int i = 1; i <= 5; i++) {
        // TIP Press <shortcut actionId="Debug"/> to start debugging your code. We have set one <icon src="AllIcons.Debugger.Db_set_breakpoint"/> breakpoint for you, but you can always add more by pressing <shortcut actionId="ToggleLineBreakpoint"/>.
        std::cout << "i = " << i << std::endl;
    }

    testApplePayPayment();
    std::cout << "Apple Pay test passed.\n";

    testCardPayment();
    std::cout << "Card Payment test passed.\n";

    return 0;
    // TIP See CLion help at <a href="https://www.jetbrains.com/help/clion/">jetbrains.com/help/clion/</a>. Also, you can try interactive lessons for CLion by selecting 'Help | Learn IDE Features' from the main menu.
}