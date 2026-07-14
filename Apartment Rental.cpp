#include <iostream>     // cout, cin
#include <fstream>      // text files
#include <string>       // string
#include <iomanip>      // setw(), formatting
#include <vector>       // STL vector
#include <limits>       // cin.ignore()
#include <sstream>      // reading text files
using namespace std;

struct Apartment {
    string apartmentID;
    int floor;
    string apartmentType;
    double monthlyRent;
    string status;
    string amenities;
};

struct Tenant {
    string tenantID;
    string fullName;
    string contactNumber;
    string username;
    string password;
    string apartmentID;
    string contractDuration;
    string moveInDate;
};

struct Transaction {
    string transactionID;
    string tenantID;
    string apartmentID;
    double amountPaid;
    string paymentDate;
    string status;
};

struct TransactionNode {
    Transaction data;
    TransactionNode* next;
};

class ApartmentRentalSystem {
private:
    Apartment apartments[50];
    int apartmentCount = 0;

    vector<Tenant> tenants;

    TransactionNode* head = NULL;

    int currentTenant = -1;

public:
ApartmentRentalSystem();

    void mainMenu();

    bool adminLogin();
    bool tenantLogin();

    void adminMenu();
    void addApartment();
    void editApartment();
    void deleteApartment();
    void viewApartments();
    void searchApartment();
    void viewRenters();

    void customerMenu();
    void viewAvailableApartments();
    void rentApartment();
    void viewPaymentOptions();

    void tenantMenu();
    void myRental();
    void viewBills();
    void appendTransaction(Transaction transaction);
    void payBill();
    void transactionHistory();
    void vacateApartment();

    // File handling functions
    void loadApartments();
    void saveApartments();

    void loadTenants();
    void saveTenants();

    void loadTransactions();
    void saveTransactions();

    // Helper Functions
    int findApartment(string apartmentID);
    bool usernameExists(string username);
};

int main()
{
    ApartmentRentalSystem system;

    system.mainMenu();

    return 0;
}

// Constructor
// Loads all saved apartment, tenant, and transaction records
// when the program starts.
ApartmentRentalSystem::ApartmentRentalSystem() {
    loadApartments();
    loadTenants();
    loadTransactions();
}

// Displays the main menu and allows the user
// to choose between Admin, Customer, Tenant, or Exit.
void ApartmentRentalSystem::mainMenu() {
    int choice;
    do {
        cout << "\n=========================================\n";
        cout << "APARTMENT RENTAL SYSTEM\n";
        cout << "=========================================\n";
        cout << "[1] Admin\n";
        cout << "[2] Customer\n";
        cout << "[3] Tenant\n";
        cout << "[4] Exit\n";
        cout << "=========================================\n";

        cout << "\nEnter your choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            if (adminLogin()) {
                adminMenu();
            }
            break;

        case 2:
            customerMenu();
            break;

        case 3:
            if (tenantLogin()) {
                tenantMenu();
            }
            break;

        case 4:
            cout << "Thanks for using the Apartment Rental System. Goodbye!" << endl;
            break;

        default:
            cout << "Invalid choice. Please try again." << endl;

        }
    } while (choice != 4);
}

// Checks the administrator's username and password
// before allowing access to the Admin Menu.
bool ApartmentRentalSystem::adminLogin()
{
    string username, password;
    string fileUsername, filePassword;

    ifstream file("admin.txt");

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "\n========================================\n";
    cout << "ADMIN LOGIN\n";
    cout << "========================================\n";

    cout << endl;
    cout << "Enter Username: ";
    getline(cin, username);

    cout << "Enter Password: ";
    getline(cin, password);

    if (file.is_open())
    {
        getline(file, fileUsername);
        getline(file, filePassword);
        file.close();
    }

    if ((username == fileUsername && password == filePassword) ||
        (username == "admin" && password == "admin123"))
    {
        cout << "\nLogin Successful!\n";
        return true;
    }

    cout << "\nInvalid Username or Password.\n";
    return false;
}

// Verifies the tenant's login credentials and
// stores the currently logged-in tenant.
bool ApartmentRentalSystem::tenantLogin() {
    string username, password;
    string fileUsername, filePassword;

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "========================================\n";
    cout << "TENANT LOGIN\n";
    cout << "========================================\n";

    cout << endl;
    cout << "Enter Username: ";
    getline(cin, username);

    cout << "Enter Password: ";
    getline(cin, password);

    for (int i = 0; i < tenants.size(); i++) {
        if (tenants[i].username == username && 
            tenants[i].password == password) {
            cout << "\nLogin Successful!\n";

            currentTenant = i;
            return true;
            }
}
    cout << "\nInvalid Username or Password.\n";
    return false;
}

// Displays all customer functions including
// viewing and renting available apartments.
void ApartmentRentalSystem::customerMenu() {
    int choice;

    do {
        cout << "\n=========================================\n";
        cout << "CUSTOMER MENU\n";
        cout << "=========================================\n";
        cout << "[1] View Available Apartments\n";
        cout << "[2] Rent Apartment\n";
        cout << "[3] View Payment Options\n";
        cout << "[4] Back to Main Menu\n";
        cout << "=========================================\n";

        cout << endl;
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            viewAvailableApartments();
            break;

        case 2:
            rentApartment();
            break;

        case 3:
            viewPaymentOptions();
            break;

        case 4:
            cout << "Returning to Main Menu..." << endl;
            break;

        default:
            cout << "Invalid choice. Please try again." << endl;
        }
    } while (choice != 4);
}

// Displays all apartment records stored in the system.
void ApartmentRentalSystem::viewAvailableApartments() {
    bool found = false;

    cout << "\n==============================================================\n";
    cout << "AVAILABLE APARTMENTS\n";
    cout << "==============================================================\n";


    cout << left << setw(12) << "ID" 
         << setw(8) << "FLOOR"
         << setw(15) << "TYPE"
         << setw(12) << "RENT"
         << setw(12) << "AMENITIES"
         << endl;

    cout << "--------------------------------------------------------------\n";

    for (int i = 0; i < apartmentCount; i++) {
        if (apartments[i].status == "Available") {
            cout << left << setw(12) << apartments[i].apartmentID
                 << setw(8) << apartments[i].floor
                 << setw(15) << apartments[i].apartmentType
                 << setw(12) << apartments[i].monthlyRent
                 << apartments[i].amenities
                 << endl;
            found = true;
        }
    }

    if (!found) {
        cout << "No available apartments found." << endl;
    }
}

// Allows a customer to rent an available apartment,
// creates a tenant account, and updates apartment status.
void ApartmentRentalSystem::rentApartment() {
    string apartmentID;

    cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Clear input buffer

    cout << "\n=========================================\n";
    cout << "RENT APARTMENT\n";
    cout << "=========================================\n";
    
    cout << endl;
    cout << "Enter Apartment ID to rent: ";
    getline(cin, apartmentID);

    int index = findApartment(apartmentID);
    if (index == -1) {
        cout << "\nApartment not found." << endl;
        return;
    } 
    cout << endl;
    if (apartments[index].status == "Available") {
        cout << "Appartment ID: " << apartments[index].apartmentID << endl;
        cout << "Floor: " << apartments[index].floor << endl;
        cout << "Apartment Type: " << apartments[index].apartmentType << endl;
        cout << "Monthly Rent: " << apartments[index].monthlyRent << endl;
        cout << "Amenities: " << apartments[index].amenities << endl;
        cout << "Status: " << apartments[index].status << endl;
    }
    else {
        cout << "\nApartment is not available for rent." << endl;
        return;
    }

    cout << endl;
    cout << "Are you sure you want to rent this apartment? (Y/N): ";
    char confirm;
    Tenant newTenant;

    cin >> confirm;

    cout << endl;
    if (confirm == 'Y' || confirm == 'y') {
        cout << "Full Name: ";
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Clear input buffer
        getline(cin, newTenant.fullName);

        cout << "Contact Number: ";
        cin >> newTenant.contactNumber;

        cout << "Username: ";
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Clear input buffer
        getline(cin, newTenant.username);
        
        if (usernameExists(newTenant.username)) {
            cout << "Username already exists.\n";
            return;
        }

        cout << "Password: ";
        getline(cin, newTenant.password);

        cout << "Contract Duration" << endl;
        cout << "[1] 6 months" << endl;
        cout << "[2] 12 months" << endl;
        cout << "Enter your choice: ";

        int durationChoice;
        cin >> durationChoice;

        if (durationChoice == 1) {
            newTenant.contractDuration = "6 months";
        } else if (durationChoice == 2) {
            newTenant.contractDuration = "12 months";
        } else {
            cout << "Invalid choice. Defaulting to 6 months." << endl;
            newTenant.contractDuration = "6 months";
        }

        cout << "Move-in Date (YYYY-MM-DD): ";
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Clear input buffer
        getline(cin, newTenant.moveInDate);

        newTenant.tenantID = "T" + to_string(tenants.size() + 1);
        newTenant.apartmentID = apartments[index].apartmentID;

        apartments[index].status = "Occupied";
        tenants.push_back(newTenant);

        saveApartments(); 
        saveTenants();

        cout << "\n=========================================\n";
        cout << "Apartment rented successfully!\n";
        cout << "Your Tenant ID is: " << newTenant.tenantID << endl;
        cout << "Please login using your username and password.\n";
        cout << "=========================================\n";
    } else {
        cout << "Renting canceled." << endl;
    }


}

// Displays the available payment methods.
void ApartmentRentalSystem::viewPaymentOptions() {
    cout << "\n=========================================\n";
    cout << "PAYMENT OPTIONS\n";
    cout << "=========================================\n";
    cout << endl;
    cout << "Accepted Payment Methods: \n";
    cout << "1. Cash (Admin)\n";
    cout << "2. Gcash\n";
    cout << "3. Bank Transfer\n";
    cout << "--------------------------------------------\n";
    cout << "Note:" << endl;
    cout << "Payments must be verified by the Admin Office before they are officially recorded.\n";
    cout << "Thank you.\n";
}

// Displays all administrator functions
// such as apartment management and renter management.
void ApartmentRentalSystem::adminMenu() {
    int choice;

    do {
        cout << "\n=========================================\n";
        cout << "ADMIN MENU\n";
        cout << "=========================================\n";
        cout << "[1] Add Apartment\n";
        cout << "[2] Edit Apartment\n";
        cout << "[3] Delete Apartment\n";
        cout << "[4] View Apartments\n";
        cout << "[5] Search Apartment\n";
        cout << "[6] View Renters\n";
        cout << "[7] Logout\n";
        cout << "=========================================\n";

        cout << "\nEnter your choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            addApartment();
            break;

        case 2:
            editApartment();
            break;

        case 3:
            deleteApartment();
            break;

        case 4:
            viewApartments();
            break;

        case 5:
            searchApartment();
            break;

        case 6:
            viewRenters();
            break;

        case 7:
            cout << "Logging out..." << endl;
            break;

        default:
            cout << "Invalid choice. Please try again." << endl;
        }
    } while (choice != 7);
}

// Adds a new apartment record into the array
// and saves it to the apartments text file.
void ApartmentRentalSystem::addApartment() {
    if (apartmentCount >= 50) {
        cout << "Cannot add more apartments. Maximum limit reached." << endl;
        return;
    }

    cout << "\n=========================================\n";
    cout << "ADD APARTMENT\n";
    cout << "=========================================\n";

    cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Clear input buffer
    
    cout << "\nApartment ID: ";
    getline(cin, apartments[apartmentCount].apartmentID);

    if (findApartment(apartments[apartmentCount].apartmentID) != -1) {
        cout << "Apartment ID already exists. Please use a unique ID." << endl;
        return;
    }

    cout << "Floor: ";
    cin >> apartments[apartmentCount].floor;

    cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Clear input buffer

    cout << "Apartment Type: ";
    getline(cin, apartments[apartmentCount].apartmentType);

    cout << "Monthly Rent: ";
    cin >> apartments[apartmentCount].monthlyRent;

    cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Clear input buffer

    cout << "Amenities: ";
    getline(cin, apartments[apartmentCount].amenities);

    apartments[apartmentCount].status = "Available";

    apartmentCount++;

    saveApartments(); // Save changes to file

    cout << "\nApartment added successfully!" << endl;
}

// Updates the information of an existing apartment.
void ApartmentRentalSystem::editApartment() {
    string apartmentID;

    cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Clear input buffer

    cout << "\n=========================================\n";
    cout << "EDIT AAPARTMENT\n";
    cout << "=========================================\n";
    cout << "\nEnter Apartment ID to edit: ";
    getline(cin, apartmentID);

    int index = findApartment(apartmentID);
    if (index == -1) {
        cout << "\nApartment not found." << endl;
        return;
    } 

    cout << "Current details of the apartment:\n";
    cout << "-----------------------------------------------\n";
    cout << "Apartment ID: " << apartments[index].apartmentID << endl;
    cout << "Floor: " << apartments[index].floor << endl;
    cout << "Apartment Type: " << apartments[index].apartmentType << endl;
    cout << "Monthly Rent: " << apartments[index].monthlyRent << endl;
    cout << "Amenities: " << apartments[index].amenities << endl;
    cout << "Status: " << apartments[index].status << endl;

    cout << "\nEnter new details:\n";

    cout << "Floor: ";
    cin >> apartments[index].floor;

    cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Clear input buffer

    cout << "Apartment Type: ";
    getline(cin, apartments[index].apartmentType);

    cout << "Monthly Rent: ";
    cin >> apartments[index].monthlyRent;

    cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Clear input buffer

    cout << "Amenities: ";
    getline(cin, apartments[index].amenities);

    saveApartments(); // Save changes to file

    cout << "\nApartment details updated successfully!" << endl;
}

// Removes an apartment record from the array
// and updates the text file.
void ApartmentRentalSystem::deleteApartment() {
    string apartmentID;

    cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Clear input buffer
    cout << "\n=========================================\n";
    cout << "DELETE APARTMENT\n";
    cout << "=========================================\n";
    cout << "\nEnter Apartment ID to delete: ";
    getline(cin, apartmentID);

    int index = findApartment(apartmentID);
    if (index == -1) {
        cout << "\nApartment not found." << endl;
        return;
    }

    for (int i = index; i < apartmentCount - 1; i++) {
        apartments[i] = apartments[i + 1];
    }
    apartmentCount--;

    saveApartments(); // Save changes to file

    cout << "\nApartment deleted successfully!" << endl;
}

// Displays all apartment records stored in the system.
void ApartmentRentalSystem::viewApartments() {
    if (apartmentCount == 0) {
        cout << "\nNo apartments available." << endl;
        return;
    }

    cout << "\n=================================================================================\n";
    cout << "VIEW APARTMENTS\n";
    cout << "=================================================================================\n";

    cout << left << setw(12) << "ID" 
         << setw(8) << "FLOOR"
         << setw(15) << "TYPE"
         << setw(12) << "RENT"
         << setw(12) << "STATUS" << "AMENITIES"
         << endl;

    cout << "---------------------------------------------------------------------------------\n";

    for (int i = 0; i < apartmentCount; i++) {
        cout << left << setw(12) << apartments[i].apartmentID
             << setw(8) << apartments[i].floor
             << setw(15) << apartments[i].apartmentType
             << setw(12) << apartments[i].monthlyRent
             << setw(12) << apartments[i].status
             << apartments[i].amenities
             << endl;
    }
}

// Searches for an apartment using its Apartment ID.
void ApartmentRentalSystem::searchApartment() {
    string apartmentID;

    cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Clear input buffer

    cout << "\n=========================================\n";
    cout << "SEARCH APARTMENT\n";
    cout << "=========================================\n";
    cout << "\nEnter Apartment ID to search: ";
    getline(cin, apartmentID);

    int index = findApartment(apartmentID);

    if (index == -1) {
        cout << "\nApartment not found." << endl;
        return;
    } cout << "\nApartment found:\n";
    cout << "-----------------------------------------------\n";
    cout << "Apartment ID: " << apartments[index].apartmentID << endl;
    cout << "Floor: " << apartments[index].floor << endl;
    cout << "Apartment Type: " << apartments[index].apartmentType << endl;
    cout << "Monthly Rent: " << apartments[index].monthlyRent << endl;
    cout << "Status: " << apartments[index].status << endl;
    cout << "Amenities: " << apartments[index].amenities << endl;
}

// Displays all tenants currently renting apartments.
void ApartmentRentalSystem::viewRenters() {
    if (tenants.empty()) {
        cout << "No renters found." << endl;
        return;
    }

    cout << "\n";

    cout << "================================================VIEW RENTERS================================================\n";
    cout << left << setw(12) << "TENANT ID" 
         << setw(30) << "FULL NAME"
         << setw(15) << "CONTACT"
         << setw(18) << "APARTMENT ID"
         << setw(18) << "TYPE"
         << setw(15) << "RENT"
         << setw(18) << "CONTRACT DURATION"
         << setw(12) << "MOVE-IN DATE"
         << endl;

    cout << "------------------------------------------------------------------------------------------------------------\n";

    for (int i = 0; i < static_cast<int>(tenants.size()); i++)
{
    int index = findApartment(tenants[i].apartmentID);

    cout << left
         << setw(12) << tenants[i].tenantID
         << setw(30) << tenants[i].fullName
         << setw(15) << tenants[i].contactNumber
         << setw(18) << tenants[i].apartmentID;

    if (index != -1)
    {
        cout << setw(18) << apartments[index].apartmentType
             << setw(15) << apartments[index].monthlyRent;
    }
    else
    {
        cout << setw(18) << "N/A"
             << setw(15) << "N/A";
    }

    cout << setw(18) << tenants[i].contractDuration
         << tenants[i].moveInDate
         << endl;
}
}

// Displays all tenant functions such as
// viewing rental details, bills, payments, and vacating.
void ApartmentRentalSystem::tenantMenu() {
    int choice;

    do {
        cout << "\n";
        cout << "\n=========================================\n";
        cout << "TENANT MENU\n";
        cout << "=========================================\n";
        cout << "[1] My Rental\n";
        cout << "[2] View Bills\n";
        cout << "[3] Pay Bill\n";
        cout << "[4] Transaction History\n";
        cout << "[5] Vacate Apartment\n";
        cout << "[6] Logout\n";
        cout << "=========================================\n";

        cout << "\nEnter your choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            myRental();
            break;

        case 2:
            viewBills();
            break;

        case 3:
            payBill();
            break;

        case 4:
            transactionHistory();
            break;

        case 5:
            vacateApartment();
            break;

        case 6:
            cout << "Logging out..." << endl;
            currentTenant = -1; // Reset current tenant
            break;

        default:
            cout << "Invalid choice. Please try again." << endl;
        }
}
    while (choice != 6);
}

// Displays the rental information of the
// currently logged-in tenant.
void ApartmentRentalSystem::myRental() {
    if (currentTenant == -1)
{
    cout << "\nNo tenant is currently logged in.\n";
    return;
}

int index = findApartment(tenants[currentTenant].apartmentID);

if (index == -1)
{
    cout << "\nApartment record not found.\n";
    return;
}

    cout << "\n=================MY RENTAL=================\n";

    cout << "Apartment ID: " << tenants[currentTenant].apartmentID << endl;
    cout << "Floor: " << apartments[index].floor << endl;
    cout << "Apartment Type: " << apartments[index].apartmentType << endl;
    cout << "Monthly Rent: PHP " << apartments[index].monthlyRent << endl;
    cout << "Amenities: " << apartments[index].amenities << endl;

    cout << "\n==============TENANT DETAILS==============\n";

    cout << "Tenant ID: " << tenants[currentTenant].tenantID << endl;
    cout << "Full Name: " << tenants[currentTenant].fullName << endl;
    cout << "Contact Number: " << tenants[currentTenant].contactNumber << endl;
    cout << "Apartment ID: " << tenants[currentTenant].apartmentID << endl;
    cout << "Contract Duration: " << tenants[currentTenant].contractDuration << endl;
    cout << "Move-in Date: " << tenants[currentTenant].moveInDate << endl;
}

// Displays the tenant's current monthly rental bill.
void ApartmentRentalSystem::viewBills() {
    if (currentTenant == -1)
{
    cout << "\nNo tenant is currently logged in.\n";
    return;
}

int index = findApartment(tenants[currentTenant].apartmentID);

if (index == -1)
{
    cout << "\nApartment record not found.\n";
    return;
}
    cout << "\n=================VIEW BILLS=================\n";
    cout << "Apartment ID: " << tenants[currentTenant].apartmentID << endl;
    cout << "Monthly Rent: PHP " << apartments[index].monthlyRent << endl;
    cout << endl;
    cout << "To settle this bill, please proceed to Pay Bill." << endl; // Placeholder for payment status

}

// Appends a new payment transaction to the
// linked list of transaction records.
void ApartmentRentalSystem::appendTransaction(Transaction transaction) {
    TransactionNode* newNode = new TransactionNode;

    newNode->data = transaction;
    newNode->next = NULL;

    if (!head)
    {
        head = newNode;
    }
    else
    {
        TransactionNode* nodePtr = head;

        while (nodePtr->next != NULL)
        {
            nodePtr = nodePtr->next;
        }

        nodePtr->next = newNode;
    }
}

// Records the tenant's payment and
// stores it in the linked list.
void ApartmentRentalSystem::payBill() {
    if (currentTenant == -1)
    {
        cout << "\nNo tenant is currently logged in. \n";
        return;
    }

    int index = findApartment(tenants[currentTenant].apartmentID);
    
    if (index == -1)
    {
        cout << "\nApartment not found.\n";
        return;
    }

    cout << "\n=================PAY BILLS=================\n";
    cout << "Apartment ID: " << tenants[currentTenant].apartmentID << endl;
    cout << "Monthly Rent: PHP " << apartments[index].monthlyRent << endl;
    cout << "\nTotal Bill: PHP " << apartments[index].monthlyRent << endl;

    cout << "Confirm Payment [Y/N]: ";
    char confirm;

    cin >> confirm;

    if (confirm  == 'Y' || confirm == 'y') {
        Transaction newTransaction;

        newTransaction.transactionID = "TR" + to_string(1);
        newTransaction.tenantID = tenants[currentTenant].tenantID;
        newTransaction.apartmentID = tenants[currentTenant].apartmentID;
        newTransaction.amountPaid = apartments[index].monthlyRent;
        
        cout << "Payment Date (YYYY-MM-DD): ";

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        getline(cin, newTransaction.paymentDate);
        newTransaction.status = "PAID";

        appendTransaction(newTransaction);
        saveTransactions();
        cout << "\nPayment recorded successfully.\n";
        cout << "You may view your payment in Transaction History.\n";
        cout << "Please proceed to the Admin Office for final verification.\n";
    } else {
        cout << "Payment Cancelled.\n";
    }
}

// Traverses the linked list and displays
// the payment history of the current tenant.
void ApartmentRentalSystem::transactionHistory() {
    if (head == NULL) {
    cout << "\nNo transactions found.\n";
    return;
    } cout << "\n=================TRANSACTION HISTORY=================\n";

    TransactionNode* nodePtr = head;

    while (nodePtr != NULL)
    {
        if (nodePtr->data.tenantID == tenants[currentTenant].tenantID)
        {
            cout << "Transaction ID : " << nodePtr->data.transactionID << endl;
            cout << "Tenant ID      : " << nodePtr->data.tenantID << endl;
            cout << "Apartment ID   : " << nodePtr->data.apartmentID << endl;
            cout << "Amount Paid    : PHP " << nodePtr->data.amountPaid << endl;
            cout << "Payment Date   : " << nodePtr->data.paymentDate << endl;
            cout << "Status         : " << nodePtr->data.status << endl;
            cout << "-----------------------------------------------\n";
        }

        nodePtr = nodePtr->next;
    }
}

// Allows the tenant to vacate an apartment,
// updates the apartment status, and removes the tenant record.
void ApartmentRentalSystem::vacateApartment() {
    if (currentTenant == -1)
    {
        cout << "\nNo tenant is currently logged in. \n";
        return;
    }

    int index = findApartment(tenants[currentTenant].apartmentID);
    
    if (index == -1)
    {
        cout << "\nApartment not found.\n";
        return;
    }

    cout << "\n================VACATE APARTMENT=================\n";

    cout << "Apartment ID: " << tenants[currentTenant].apartmentID << endl;
    cout << "Floor: " << apartments[index].floor << endl;
    cout << "Apartment Type: " << apartments[index].apartmentType << endl;
    cout << "Monthly Rent: PHP " << apartments[index].monthlyRent << endl;
    cout << "Amenities: " << apartments[index].amenities << endl;
    cout << "-------------------------------------------\n";

    cout << "\nAre you sure to vacate [Y/N]?\n";
    char confirm;

    cin >> confirm;

    if (confirm == 'y' || confirm == 'Y') {
        apartments[index].status = "Available";
        
        tenants.erase(tenants.begin() + currentTenant);
        
        currentTenant = -1;
        
        saveApartments();
        saveTenants();
        
        cout << "\nSuccessfully Vacated!\n";
        cout << "Please proceed to the Admin Office to complete the checkout process.\n";

    } else {
        cout << "Cancelled!";
    }

}

// Reads apartment records from apartments.txt
// and loads them into the apartment array.
void ApartmentRentalSystem::loadApartments() {
    ifstream file("apartments.txt");
    if (!file.is_open()) {
      return;
    }

    apartmentCount = 0;

    while (file.good()) {
        getline (file, apartments[apartmentCount].apartmentID, ',');
        if (apartments[apartmentCount].apartmentID == "")
        {
            break;
        }

            file >> apartments[apartmentCount].floor;
            file.ignore();

            getline(file, apartments[apartmentCount].apartmentType, ',');

            file >> apartments[apartmentCount].monthlyRent;
            file.ignore();

            getline(file, apartments[apartmentCount].status, ',');

            getline(file, apartments[apartmentCount].amenities);

            apartmentCount++;
    }
       file.close();     
}

// Saves all apartment records from the array
// into apartments.txt.
void ApartmentRentalSystem::saveApartments() {
    ofstream file("apartments.txt");
    if (file.is_open()) {
        for (int i = 0; i < apartmentCount; i++) {
            file << apartments[i].apartmentID << ","
                 << apartments[i].floor << ","
                 << apartments[i].apartmentType << ","
                 << apartments[i].monthlyRent << ","
                 << apartments[i].status << ","
                 << apartments[i].amenities << endl;
        }
        file.close();
    }
}

// Reads tenant records from tenants.txt
// and loads them into the vector.
void ApartmentRentalSystem::loadTenants() {
    ifstream file("tenants.txt");
    if (!file.is_open()) {
        return;
    }

    tenants.clear();

    Tenant temp;

    while(getline(file, temp.tenantID, ',')) {
        getline(file, temp.fullName, ',');
        getline(file, temp.contactNumber, ',');
        getline(file, temp.username, ',');
        getline(file, temp.password, ',');
        getline(file, temp.apartmentID, ',');
        getline(file, temp.contractDuration, ',');
        getline(file, temp.moveInDate);

        tenants.push_back(temp);
    }
    file.close();
}

// Saves all tenant records from the vector
// into tenants.txt.
void ApartmentRentalSystem::saveTenants() {
    ofstream file("tenants.txt");
    if (!file.is_open()) {
        cout << "Error opening tenants.txt" << endl;
        return;
} for (int i = 0; i < tenants.size(); i++) {
        file << tenants[i].tenantID << ","
             << tenants[i].fullName << ","
             << tenants[i].contactNumber << ","
             << tenants[i].username << ","
             << tenants[i].password << ","
             << tenants[i].apartmentID << ","
             << tenants[i].contractDuration << ","
             << tenants[i].moveInDate << endl;
    }
    file.close();
}

// Reads transaction records from transactions.txt
// and rebuilds the linked list.
void ApartmentRentalSystem::loadTransactions() {
    ifstream file("transactions.txt");

    if (!file.is_open())
    {
        return;
    }

    Transaction temp;

    while (getline(file, temp.transactionID, ','))
    {
        getline(file, temp.tenantID, ',');
        getline(file, temp.apartmentID, ',');

        file >> temp.amountPaid;
        file.ignore();

        getline(file, temp.paymentDate, ',');
        getline(file, temp.status);

        appendTransaction(temp);
    }

    file.close();
}

// Saves all linked list transactions
// into transactions.txt.
void ApartmentRentalSystem::saveTransactions() {
    ofstream file("transactions.txt");

    if (!file.is_open())
    {
        return;
    }

    TransactionNode* nodePtr = head;

    while (nodePtr != NULL)
    {
        file << nodePtr->data.transactionID << ","
             << nodePtr->data.tenantID << ","
             << nodePtr->data.apartmentID << ","
             << nodePtr->data.amountPaid << ","
             << nodePtr->data.paymentDate << ","
             << nodePtr->data.status << endl;

        nodePtr = nodePtr->next;
    }

    file.close();
}

// Searches the apartment array using
// Apartment ID and returns its index.
int ApartmentRentalSystem::findApartment(string apartmentID)
{
    for (int i = 0; i < apartmentCount; i++) {
        if (apartments[i].apartmentID == apartmentID) {
            return i;
        }
    }
    return -1; // Apartment not found
}

// Checks if the entered username
// already exists in the tenant records.
bool ApartmentRentalSystem::usernameExists(string username){
    for (int i = 0; i < tenants.size(); i++)
    {
        if (tenants[i].username == username)
        {
            return true;
        }
    }

    return false;
}