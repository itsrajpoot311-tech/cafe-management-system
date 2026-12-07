#include "cafe.h"

// Initialize 10 food items
void initializeMenu()
{
    menuCount = 10;

    menuItems[0] = {101, "Zinger Burger", 450};
    menuItems[1] = {102, "Chicken Burger", 350};
    menuItems[2] = {103, "Pizza Slice", 250};
    menuItems[3] = {104, "French Fries", 200};
    menuItems[4] = {105, "Club Sandwich", 400};
    menuItems[5] = {106, "Chicken Pasta", 550};
    menuItems[6] = {107, "Shawarma", 250};
    menuItems[7] = {108, "Cold Coffee", 300};
    menuItems[8] = {109, "Chocolate Shake", 350};
    menuItems[9] = {110, "Alfredo Pasta", 600};
}

// Display food menu
void displayMenu()
{
    cout << "\n========== FOOD MENU ==========\n";

    cout << "\nID\tFood Name\t\tPrice\n";

    for(int i = 0; i < menuCount; i++)
    {
        cout << menuItems[i].id << "\t"
             << menuItems[i].name << "\t\t"
             << menuItems[i].price << endl;
    }
}

// Linear Search
int searchFood(int id)
{
    for(int i = 0; i < menuCount; i++)
    {
        if(menuItems[i].id == id)
        {
            return i;
        }
    }

    return -1;
}

// Bubble Sort
void sortMenuByPrice()
{
    for(int i = 0; i < menuCount - 1; i++)
    {
        for(int j = 0; j < menuCount - i - 1; j++)
        {
            if(menuItems[j].price > menuItems[j + 1].price)
            {
                Food temp = menuItems[j];

                menuItems[j] = menuItems[j + 1];

                menuItems[j + 1] = temp;
            }
        }
    }

    cout << "\nFood menu sorted by price!";
}
