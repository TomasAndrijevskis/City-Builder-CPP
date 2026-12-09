
#pragma once

#include <vector>
#include <map>
#include <string>

class Inventory
{
public:

    int AddItem(int id, int quantity);

    int RemoveItem(int id, int quantity);

    bool HandleRecipe(const std::vector<std::pair<int, int>>& RequiredItems);

    void PrintInventory();

    int FindResource(int id);

    bool IsRescourceValid(int id);

    std::string GetItemName(int id);

private:

    std::map<int, int> Items;
};