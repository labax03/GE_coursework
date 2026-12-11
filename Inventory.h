#pragma once

#include <string>
#include <vector>

enum class ItemType
{
    Bandage,
    Cog,
    Antidote
};

struct InventoryItem
{
    ItemType type;
    int quantity;
};

class Inventory
{
public:

    Inventory();

    void addItem(ItemType type, int quantity = 1);

    bool removeItem(ItemType type, int quantity = 1);

    bool hasItem(ItemType type, int quantity = 1) const;

    int getQuantity(ItemType type) const;

    static std::string getItemName(ItemType type);

    const std::vector<InventoryItem>& getItems() const;

    void reset();

private:

    std::vector<InventoryItem> items;
};