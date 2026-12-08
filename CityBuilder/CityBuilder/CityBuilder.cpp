

#include <iostream>
#include <string>
#include <vector>
#include <map>

struct Item 
{
    int ID = 0;
    std::string Name = "";
};

class Inventory 
{
public:

    void AddItem(int id, int quantity);

    void RemoveItem(int id, int quantity);

    int FindResource(int id);

    bool IsRescourceValid(int id);

    std::string GetItemName(int id);

private:

    std::map<int, int> Items;

};


std::vector<Item> PossibleItems = { {1, "Logs"}, {2, "Planks"},{3, "Stone"}};
int main()
{
    std::cout << "Hello World!\n";
}


bool Inventory::IsRescourceValid(int id)
{
    for (Item& item : PossibleItems)
    {
        if (item.ID == id) return true;
    }
    return false;
}



void Inventory::AddItem(int id, int quantity)
{
    if (id < 0 || quantity < 0) return;
    if (!IsRescourceValid(id)) return;

    for (auto& item : Items)
    {
        if (item.first == id)
        {
            item.second += quantity;
            return;
        }
    }
    Items.emplace(id, quantity);
}


int Inventory::FindResource(int id)
{
    if (id < 0) return;
    if (!IsRescourceValid(id)) return;
    
    for (const auto& item : Items)
    {
        if (item.first == id)
        {
            return item.second;
        }
    }
    return -1;
}