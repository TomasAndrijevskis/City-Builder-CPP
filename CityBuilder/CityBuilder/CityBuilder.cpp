

#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <algorithm>

struct Item 
{
    int ID = 0;
    std::string Name = "";
};

class Inventory 
{
public:

    int AddItem(int id, int quantity);

    int RemoveItem(int id, int quantity);

    void HandleRecipe(std::map<int, int> RequiredItems);

    void HandleRecipe(const std::vector<std::pair<int, int>> RequiredItems);

    void PrintInventory();

    int FindResource(int id);

    bool IsRescourceValid(int id);

    std::string GetItemName(int id);

private:

    std::map<int, int> Items;

};


std::vector<Item> PossibleItems = { {1, "Logs"}, {2, "Planks"},{3, "Stone"}};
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
    std::map<int, int> m;
    m.emplace(1, 4);
    m.emplace(3, 2);

    i.HandleRecipe(m);
    i.PrintInventory();
    std::cout << std::endl;

    std::cout << "n" << std::endl;
    std::map<int, int> n;
    n.emplace(1, 6);
    n.emplace(3, 3);

    i.HandleRecipe(n);
    i.PrintInventory();
    std::cout << std::endl;

    std::cout << "t" << std::endl;
    std::map<int, int> t;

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
    if (id < 0 || quantity < 0) return 0;
    if (!IsRescourceValid(id)) return 0;

    for (auto& item : Items)
    {
        if (item.first == id)
        {
            item.second += quantity;
            return quantity;
        }
    }
    Items.emplace(id, quantity);
    return quantity;
}

int Inventory::RemoveItem(int id, int quantity)
{
    if (id < 0 || quantity < 0) return 0;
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

void Inventory::HandleRecipe(std::map<int, int> RequiredItems)
{
    for (auto& item : RequiredItems)
    {
        if (item.first < 0) return;
        if (!IsRescourceValid(item.first)) return;
    }

    bool HasAllItems = true;
    for (auto& item : RequiredItems)
    {
        int quantity = FindResource(item.first);
        if (quantity <= 0) return;
        if (quantity <= item.second) HasAllItems = false;
        std::cout << "item " << GetItemName(item.first) << std::endl;
    }
    if (!HasAllItems) return;
    std::cout << "Enough items for recipe" <<std::endl;
    for (auto& item : RequiredItems)
    {
        RemoveItem(item.first, item.second);
    }
}

void Inventory::HandleRecipe(const std::vector<std::pair<int, int>> RequiredItems)
{
    for (auto& item : RequiredItems)
    {
        if (item.first < 0) return;
        if (!IsRescourceValid(item.first)) return;
    }
    int id = 0;
    for (auto& item : RequiredItems)
    {
        std::cout << GetItemName(item.first) << " " << item.second << std::endl;
    }
    
    std::map<int, int> tempMap;

    for (auto& item : RequiredItems)
    {
        auto foundItem = tempMap.find(item.first);

        if (foundItem == tempMap.end())
        {
            tempMap.insert({ item.first, item.second });
        }
        else
        {
            foundItem->second += item.second;
        }
    }
    bool HasAllItems = true;
    for (auto& item : tempMap)
    {
        int quantity = FindResource(item.first);
        if (quantity <= 0) return;
        if (quantity <= item.second) HasAllItems = false;
    }
    if (!HasAllItems) return;
    std::cout << "Enough items for recipe" << std::endl;
    for (auto& item : tempMap)
    {
        RemoveItem(item.first, item.second);
    }

}

void Inventory::PrintInventory()
{
    std::cout << "==========" << std::endl;
    std::cout << "Inventory:" << std::endl;
    for (auto& item : Items)
    {
        if (item.first > 0)  std::cout << GetItemName(item.first) << " " << item.second<< std::endl;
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