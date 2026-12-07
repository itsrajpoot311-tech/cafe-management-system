#ifndef CAFE_H
#define CAFE_H

#include <iostream>
#include <string>
using namespace std;

const int MAX_FOOD = 10;
const int MAX_ORDERS = 50;
const int MAX_ITEMS = 10;

// Food structure
struct Food
{
    int id;
    string name;
    float price;
};

// Customer order structure
struct Order
{
    int orderId;
    string customerName;
    string phone;

    int itemCount;
    int foodIds[MAX_ITEMS];
    string foodNames[MAX_ITEMS];
    float prices[MAX_ITEMS];
    int quantities[MAX_ITEMS];

    float total;
};

// Queue
struct OrderQueue
{
    Order data[MAX_ORDERS];
    int front;
    int rear;
    int count;
};

// Stack
struct OrderStack
{
    Order data[MAX_ORDERS];
    int top;
};

// Linked list node
struct Node
{
    Order data;
    Node* next;
};

// Global variables
extern Food menuItems[MAX_FOOD];
extern int menuCount;

extern OrderQueue pendingOrders;
extern OrderStack cancelledOrders;
extern Node* completedHead;

// Menu functions
void initializeMenu();
void displayMenu();
int searchFood(int id);
void sortMenuByPrice();

// Order functions
void placeOrder();
void processNextOrder();
void cancelNextOrder();
void displayPendingOrders();
void displayCompletedOrders();
void displayCancelledOrders();

// DSA functions
float calculateBill(Order order, int index);
bool enqueue(Order order);
bool dequeue(Order &order);
bool pushCancelled(Order order);
void addCompletedOrder(Order order);

#endif
