#include "cafe.h"
#include <fstream>

// Recursive bill calculation
float calculateBill(Order order, int index)
{
    if(index == order.itemCount)
    {
        return 0;
    }

    return (order.prices[index] * order.quantities[index])
           + calculateBill(order, index + 1);
}

// Queue insertion
bool enqueue(Order order)
{
    if(pendingOrders.count == MAX_ORDERS)
    {
        cout << "\nOrder queue is full!";
        return false;
    }

    pendingOrders.rear =
        (pendingOrders.rear + 1) % MAX_ORDERS;

    pendingOrders.data[pendingOrders.rear] = order;

    pendingOrders.count++;

    return true;
}

// Queue deletion
bool dequeue(Order &order)
{
    if(pendingOrders.count == 0)
    {
        return false;
    }

    order = pendingOrders.data[pendingOrders.front];

    pendingOrders.front =
        (pendingOrders.front + 1) % MAX_ORDERS;

    pendingOrders.count--;

    return true;
}

// Stack insertion
bool pushCancelled(Order order)
{
    if(cancelledOrders.top == MAX_ORDERS - 1)
    {
        cout << "\nCancelled order stack is full!";
        return false;
    }

    cancelledOrders.top++;

    cancelledOrders.data[cancelledOrders.top] = order;

    return true;
}

// Linked List insertion
void addCompletedOrder(Order order)
{
    Node* newNode = new Node;

    newNode->data = order;
    newNode->next = NULL;

    if(completedHead == NULL)
    {
        completedHead = newNode;
    }
    else
    {
        Node* temp = completedHead;

        while(temp->next != NULL)
        {
            temp = temp->next;
        }

        temp->next = newNode;
    }
}

// Place customer order
void placeOrder()
{
    Order newOrder;

    static int nextOrderId = 1001;

    newOrder.orderId = nextOrderId++;

    cout << "\nEnter Customer Name: ";
    cin >> ws;
    getline(cin, newOrder.customerName);

    cout << "Enter Phone Number: ";
    getline(cin, newOrder.phone);

    displayMenu();

    cout << "\nHow many different food items? ";
    cin >> newOrder.itemCount;

    if(cin.fail() || newOrder.itemCount < 1 ||
       newOrder.itemCount > MAX_ITEMS)
    {
        cin.clear();
        cin.ignore(10000, '\n');

        cout << "\nInvalid number of items!";
        return;
    }

    for(int i = 0; i < newOrder.itemCount; i++)
    {
        int id;
        int quantity;

        cout << "\nEnter Food ID: ";
        cin >> id;

        int index = searchFood(id);

        if(index == -1)
        {
            cout << "Invalid Food ID. Try again.\n";
            i--;
            continue;
        }

        cout << "Enter Quantity: ";
        cin >> quantity;

        if(cin.fail() || quantity <= 0)
        {
            cin.clear();
            cin.ignore(10000, '\n');

            cout << "Invalid quantity. Try again.\n";
            i--;
            continue;
        }

        newOrder.foodIds[i] = menuItems[index].id;
        newOrder.foodNames[i] = menuItems[index].name;
        newOrder.prices[i] = menuItems[index].price;
        newOrder.quantities[i] = quantity;
    }

    newOrder.total = calculateBill(newOrder, 0);

    if(enqueue(newOrder))
    {
        cout << "\nOrder placed successfully!";
        cout << "\nOrder ID: " << newOrder.orderId;
        cout << "\nTotal Bill: Rs. " << newOrder.total;
    }
}

// Process next order
void processNextOrder()
{
    Order order;

    if(!dequeue(order))
    {
        cout << "\nNo pending orders!";
        return;
    }

    cout << "\nOrder processed successfully!";
    cout << "\nCustomer: " << order.customerName;
    cout << "\nOrder ID: " << order.orderId;
    cout << "\nTotal: Rs. " << order.total;

    addCompletedOrder(order);

    ofstream file("orders.txt", ios::app);

    if(file.is_open())
    {
        file << "Order ID: " << order.orderId
             << " | Customer: " << order.customerName
             << " | Total: Rs. " << order.total
             << endl;

        file.close();
    }
}

// Cancel next pending order
void cancelNextOrder()
{
    Order order;

    if(pendingOrders.count == 0)
    {
        cout << "\nNo pending order to cancel!";
        return;
    }

    if(cancelledOrders.top == MAX_ORDERS - 1)
    {
        cout << "\nCancelled order stack is full!";
        return;
    }

    dequeue(order);

    pushCancelled(order);

    cout << "\nOrder cancelled successfully!";
    cout << "\nCustomer: " << order.customerName;
    cout << "\nOrder ID: " << order.orderId;
}

// Display pending orders
void displayPendingOrders()
{
    if(pendingOrders.count == 0)
    {
        cout << "\nNo pending orders!";
        return;
    }

    cout << "\n========== PENDING ORDERS ==========\n";

    int index = pendingOrders.front;

    for(int i = 0; i < pendingOrders.count; i++)
    {
        cout << "\nOrder ID: "
             << pendingOrders.data[index].orderId;

        cout << "\nCustomer: "
             << pendingOrders.data[index].customerName;

        cout << "\nTotal: Rs. "
             << pendingOrders.data[index].total;

        cout << "\n-----------------------";

        index = (index + 1) % MAX_ORDERS;
    }
}

// Display completed orders
void displayCompletedOrders()
{
    if(completedHead == NULL)
    {
        cout << "\nNo completed orders!";
        return;
    }

    cout << "\n========== COMPLETED ORDERS ==========\n";

    Node* temp = completedHead;

    while(temp != NULL)
    {
        cout << "\nOrder ID: " << temp->data.orderId;

        cout << "\nCustomer: "
             << temp->data.customerName;

        cout << "\nTotal: Rs. "
             << temp->data.total;

        cout << "\n-----------------------";

        temp = temp->next;
    }
}

// Display cancelled orders
void displayCancelledOrders()
{
    if(cancelledOrders.top == -1)
    {
        cout << "\nNo cancelled orders!";
        return;
    }

    cout << "\n========== CANCELLED ORDERS ==========\n";

    for(int i = cancelledOrders.top; i >= 0; i--)
    {
        cout << "\nOrder ID: "
             << cancelledOrders.data[i].orderId;

        cout << "\nCustomer: "
             << cancelledOrders.data[i].customerName;

        cout << "\n-----------------------";
    }
}
