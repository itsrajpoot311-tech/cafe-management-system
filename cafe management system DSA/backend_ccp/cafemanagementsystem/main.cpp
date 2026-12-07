#include "cafe.h"

// Global variables
Food menuItems[MAX_FOOD];
int menuCount = 0;

OrderQueue pendingOrders = {{}, 0, -1, 0};
OrderStack cancelledOrders = {{}, -1};

Node* completedHead = NULL;

int main()
{
    initializeMenu();

    int choice;

    do
    {
        cout << "\n================================";
        cout << "\n       CAFE MANAGEMENT SYSTEM";
        cout << "\n================================";

        cout << "\n1. Display Food Menu";
        cout << "\n2. Search Food";
        cout << "\n3. Sort Food by Price";
        cout << "\n4. Place Customer Order";
        cout << "\n5. Process Next Order";
        cout << "\n6. Cancel Next Order";
        cout << "\n7. View Pending Orders";
        cout << "\n8. View Completed Orders";
        cout << "\n9. View Cancelled Orders";
        cout << "\n10. Exit";

        cout << "\n\nEnter your choice: ";
        cin >> choice;

        switch(choice)
        {
            case 1:
                displayMenu();
                break;

            case 2:
            {
                int id;

                cout << "\nEnter Food ID: ";
                cin >> id;

                int index = searchFood(id);

                if(index != -1)
                {
                    cout << "\nFood Found!";
                    cout << "\nName: " << menuItems[index].name;
                    cout << "\nPrice: Rs. " << menuItems[index].price;
                }
                else
                {
                    cout << "\nFood not found!";
                }

                break;
            }

            case 3:
                sortMenuByPrice();
                displayMenu();
                break;

            case 4:
                placeOrder();
                break;

            case 5:
                processNextOrder();
                break;

            case 6:
                cancelNextOrder();
                break;

            case 7:
                displayPendingOrders();
                break;

            case 8:
                displayCompletedOrders();
                break;

            case 9:
                displayCancelledOrders();
                break;

            case 10:
                cout << "\nThank you for visiting!";
                break;

            default:
                cout << "\nInvalid choice!";
        }

    } while(choice != 10);

    return 0;
}
