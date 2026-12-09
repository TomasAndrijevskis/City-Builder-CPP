
#include "Inventory.h"
#include <iostream>
#include <string>
#include <map>
#include <algorithm>
#include <climits>

struct Item
{
    int ID = 0;
    std::string Name = "";
};


std::vector<Item> PossibleItems = { {1, "Logs"}, {2, "Planks"},{3, "Stone"} };

bool Inventory::IsRescourceValid(int id)
{
    for (Item& item : PossibleItems)
    {
        if (item.ID == id) return true;
    }
    return false;
}

std::string Inventory::GetItemName(int id)
{
    for (Item& item : PossibleItems)
    {
        if (item.ID == id) return item.Name;
    }
    return " ";
}

int Inventory::AddItem(int id, int quantity)
{
    if (id < 0 || quantity <= 0) return 0;
    if (!IsRescourceValid(id)) return 0;

    for (auto& item : Items)
    {
        if (item.first == id)
        {
            if (item.second > INT_MAX - quantity) return 0;
            item.second += quantity;
            return quantity;
        }
    }
    Items.emplace(id, quantity);
    return quantity;
}

int Inventory::RemoveItem(int id, int quantity)
{
    if (id < 0 || quantity <= 0) return 0;
    if (!IsRescourceValid(id)) return 0;
    for (auto& item : Items)
    {
        if (item.first == id)
        {
            if (item.second < quantity) return 0;
            else
            {
                item.second -= quantity;
                return quantity;
            }
        }
    }
    return 0;
}

bool Inventory::HandleRecipe(const std::vector<std::pair<int, int>>& RequiredItems)
{
    for (auto& item : RequiredItems)
    {
        if (item.first < 0 || item.second <= 0) return false;
        if (!IsRescourceValid(item.first)) return false;
    }
    std::map<int, int> tempMap;

    for (auto& item : RequiredItems)
    {
        auto foundItem = tempMap.find(item.first);

        if (foundItem == tempMap.end()) tempMap.insert({ item.first, item.second });
        else
        {
            if (foundItem->second > INT_MAX - item.second) return false;
            foundItem->second += item.second;
        }
    }
    bool HasAllItems = true;
    for (auto& item : tempMap)
    {
        int quantity = FindResource(item.first);
        if (quantity < 0) return false;
        if (quantity < item.second) HasAllItems = false;
    }
    if (!HasAllItems) return false;
    for (auto& item : tempMap)
    {
        RemoveItem(item.first, item.second);
    }
    return true;
}

void Inventory::PrintInventory()
{
    std::cout << "==========" << std::endl;
    std::cout << "Inventory:" << std::endl;
    for (auto& item : Items)
    {
        if (item.first > 0)  std::cout << GetItemName(item.first) << " " << item.second << std::endl;
        else continue;
    }
}

int Inventory::FindResource(int id)
{
    if (id < 0) return -1;
    if (!IsRescourceValid(id)) return -1;

    for (const auto& item : Items)
    {
        if (item.first == id)
        {
            return item.second;
        }
    }
    return 0;
}