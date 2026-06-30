#include <iostream>
#include <string>

class ATM {
private:
    float balance = 550.0f;
    float maxi_amount = 500.0f;

public:
    float amount = 0.0f;
    float service_charge = 0.0f;
    std::string option;

    // Constructor
    ATM(float amount) {
        this->amount = amount;
        this->service_charge = 0.0f;
    }

    float get_maxi() {
        return maxi_amount;
    }

    float get_balance() {
        return balance;
    }

    
    void process_withdrawal() {
        
        if (amount < 0) {
            std::cout << "Invalid Amount. Please enter a positive value.\n";
            return; 
        }

        if (amount > maxi_amount) {
            std::cout << "You are not eligible to withdraw this amount. Max limit is " << maxi_amount << ".\n";
            return; 
        }

        
        if (amount > 300) {
            service_charge = 0.04f * (amount - 300);
        } else {
            service_charge = 0.0f;
        }

        
        if ((amount + service_charge) > balance) {
            std::cout << "Insufficient balance.\n";
            std::cout << "Do you want to withdraw anyway? (Y / N): ";
            std::cin >> option;

            if (option == "Y" || option == "y") {
                service_charge = 0.25f * amount; // Overdraft rule
            } else {
                std::cout << "Transaction cancelled.\n";
                return; 
            }
        }

        
        balance = balance - amount - service_charge;
        
        // 5. Print the receipt
        display_deduction();
    }

    void display_deduction() {
        std::cout << "\n--- Transaction Summary ---\n";
        std::cout << "Amount withdrawn  : $" << amount << std::endl;
        std::cout << "Service charge    : $" << service_charge << std::endl;
        std::cout << "Remaining balance : $" << balance << std::endl;
        std::cout << "---------------------------\n";
    }
};

int main() {
    float user_amount;
    std::cout << "Enter amount to withdraw: ";
    std::cin >> user_amount;

    ATM myATM(user_amount);
    
    
    myATM.process_withdrawal(); 

    return 0;
}