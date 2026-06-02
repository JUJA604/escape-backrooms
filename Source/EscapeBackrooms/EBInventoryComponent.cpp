#include "EBInventoryComponent.h"

void UEBInventoryComponent::AddItem(FName ItemId)
{
    if (!ItemId.IsNone())
    {
        Items.Add(ItemId);
    }
}

bool UEBInventoryComponent::HasItem(FName ItemId) const
{
    return Items.Contains(ItemId);
}
