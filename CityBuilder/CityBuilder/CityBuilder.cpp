
#include <iostream>
#include <string>
#include <vector>
#include "Inventory.h"
#include "TestRunner.h"

int main()
{
    Inventory i;
    std::cout << "Query: " << i.GetItemName(1) << " " << i.FindResource(1) << std::endl;
    std::cout << "Add item: " << i.GetItemName(1) << " " << i.AddItem(1, 10) << std::endl;
    std::cout << "Add item: " << i.GetItemName(1) << " " << i.AddItem(1, 5) << std::endl;
    i.PrintInventory();

    std::cout << "Remove item: " << i.GetItemName(1) << " " << i.RemoveItem(1, 6) << std::endl;
    i.PrintInventory();
    std::cout << "Remove item: " << i.GetItemName(1) << " " << i.RemoveItem(1, 20) << std::endl;
    i.PrintInventory();

    std::cout << "Add item: " << i.GetItemName(1) << " " << i.AddItem(1, -5) << std::endl;
    i.PrintInventory();

    std::cout << "Add item: " << i.GetItemName(999) << " " << i.AddItem(999, 1) << std::endl;
    std::cout << "Query: " << i.GetItemName(999) << " " << i.FindResource(999) << std::endl;
    std::cout << "Add item: " << i.GetItemName(3) << " " << i.AddItem(3, 4) << std::endl;

    std::cout << "m" << std::endl;
    std::vector<std::pair<int, int>> m;
    m.push_back({ 1,4 });
    m.push_back({ 3,2 });

    i.HandleRecipe(m);
    i.PrintInventory();
    std::cout << std::endl;

    std::cout << "n" << std::endl;
    std::vector<std::pair<int, int>> n;
    n.push_back({ 1,6 });
    n.push_back({ 3,3 });

    i.HandleRecipe(n);
    i.PrintInventory();
    std::cout << std::endl;

    std::cout << "t" << std::endl;
    std::vector<std::pair<int, int>> t;

    i.HandleRecipe(t);
    i.PrintInventory();
    std::cout << std::endl;

    std::cout << "k" << std::endl;
    std::vector<std::pair<int, int>> k;
    k.push_back({ 1,3 });
    k.push_back({ 1,4 });

    i.HandleRecipe(k);
    i.PrintInventory();
    std::cout << std::endl;
}