#include "Inventory.h"

Inventory::Inventory() = default;

void Inventory::addItem(ItemType type, int quantity)
{
    if (quantity <= 0)
    {
        return;
    }

    for (auto& item : items)
    {
        if (item.type == type)
        {
            item.quantity += quantity;
            return;
        }
    }

    items.push_back({ type, quantity });
}

bool Inventory::removeItem(ItemType type, int quantity)
{
    if (quantity <= 0)
    {
        return false;
    }

    for (auto it = items.begin(); it != items.end(); ++it)
    {
        if (it->type == type)
        {
            if (it->quantity < quantity)
            {
                return false;
            }

            it->quantity -= quantity;

            if (it->quantity == 0)
            {
                items.erase(it);
            }

            return true;
        }
    }

    return false;
}

bool Inventory::hasItem(ItemType type, int quantity) const
{
    return quantity > 0 &&
        getQuantity(type) >= quantity;
}

int Inventory::getQuantity(ItemType type) const
{
    for (const auto& item : items)
    {
        if (item.type == type)
        {
            return item.quantity;
        }
    }

    return 0;
}

std::string Inventory::getItemName(ItemType type)
{
    switch (type)
    {
    case ItemType::Bandage:
        return "Bandage";

    case ItemType::Cog:
        return "Cog";

    case ItemType::Antidote:
        return "Antidote";

    default:
        return "Unknown Item";
    }
}

const std::vector<InventoryItem>& Inventory::getItems() const
{
    return items;
}

void Inventory::reset()
{
    items.clear();
}