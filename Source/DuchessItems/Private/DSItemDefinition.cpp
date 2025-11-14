#include "DSItemDefinition.h"


#include "DSItemFragment.h"
#include "DSItemTags.h"
#include "DSItem.h"
#include "DSItemSubsystem.h"
#include "AssetRegistry/AssetRegistryModule.h"
#include "ItemFragments/DSItemFragment_Rarity.h"
#include "UObject/AssetRegistryTagsContext.h"

UDSItemDefinition::UDSItemDefinition()
{
	ItemType = DSItemTags::ItemType_Entity;
}

TArray<UDSItem*> UDSItemDefinition::GetItems() const
{
	TArray<UDSItem*> ValidItems;
	ValidItems.Reserve(Items.Num());

	bool HasInvalidItems = false;

	for (TWeakObjectPtr<UDSItem> Item : Items)
	{
		if (Item.IsValid())
		{
			ValidItems.Add(Item.Get());
		}
		else
		{
			HasInvalidItems = true;
		}
	}

	if (HasInvalidItems)
	{
		Items.Reset();
		Items.Append(ValidItems);
	}

	return ValidItems;
}

TArray<UDSItemFragment*> UDSItemDefinition::GetFragments() const
{
	return Fragments;
}

bool UDSItemDefinition::HasFragmentByClass(TSubclassOf<UDSItemFragment> FragmentClass) const
{
	return FindFragmentByClass(FragmentClass) != nullptr;
}


UDSItemFragment* UDSItemDefinition::FindFragmentByClass(TSubclassOf<UDSItemFragment> FragmentClass) const
{
	if (!IsValid(FragmentClass))
	{
		return nullptr;
	}

	for (UDSItemFragment* Fragment : Fragments)
	{
		if (IsValid(Fragment) && Fragment->IsA(FragmentClass))
		{
			return Fragment;
		}
	}
	return nullptr;
}

UDSItem* UDSItemDefinition::CreateItem()
{
	UDSItem* NewItem = NewObject<UDSItem>(this);

	check(IsValid(NewItem));

	NewItem->Definition = this;

	Items.Add(NewItem);

	for (UDSItemFragment* Fragment : Fragments)
	{
		if (ensureMsgf(IsValid(Fragment), TEXT("Invalid Fragment")))
		{
			Fragment->InitNewItem(NewItem);
		}
	}

	return NewItem;
}

TArray<FPrimaryAssetType> UDSItemDefinition::GetPrimaryAssetTypesForTag(FGameplayTag Tag)
{
	TArray<FPrimaryAssetType> OutTypes;
	OutTypes.Emplace(FPrimaryAssetType(Tag.GetTagName()));

	// get children tags
	const UGameplayTagsManager& TagManager = UGameplayTagsManager::Get();
	FGameplayTagContainer MatchingTags = TagManager.RequestGameplayTagChildren(Tag);

	for (const FGameplayTag& ChildTag : MatchingTags)
	{
		OutTypes.Append(GetPrimaryAssetTypesForTag(ChildTag));
	}

	return OutTypes;
}

FPrimaryAssetId UDSItemDefinition::GetPrimaryAssetId() const
{
	return FPrimaryAssetId(ItemType.GetTagName(), GetFName());
}

void UDSItemDefinition::GetAssetRegistryTags(FAssetRegistryTagsContext Context) const
{
	Super::GetAssetRegistryTags(Context);
	FAssetRegistryTagsContext C = Context;

	for (const UDSItemFragment* Fragment : Fragments)
	{
		if (IsValid(Fragment))
		{
			Fragment->AddItemDefinitionAssetData(Context);
		}
	}
}

void UDSItemDefinition::PostLoadSubobjects(FObjectInstancingGraph* OuterInstanceGraph)
{
	Super::PostLoadSubobjects(OuterInstanceGraph);
	InitFragments();
}

#if WITH_EDITOR
void UDSItemDefinition::PostEditChangeChainProperty(FPropertyChangedChainEvent& PropertyChangedEvent)
{
	Super::PostEditChangeChainProperty(PropertyChangedEvent);
	static const FName FragmentsPropertyName = GET_MEMBER_NAME_CHECKED(UDSItemDefinition, Fragments);
	if (PropertyChangedEvent.Property && PropertyChangedEvent.Property->GetFName() == FragmentsPropertyName)
	{
		InitFragments();
	}
}
#endif

void UDSItemDefinition::InitFragments()
{
	for (UDSItemFragment* Fragment : Fragments)
	{
		if (IsValid(Fragment))
		{
			Fragment->Definition = this;
			Fragment->InitFragment();
		}
	}
}



// bool UDSItemDefinition::HasItemData(const UScriptStruct* DataType) const
// {
// 	for (TInstancedStruct<FDSItemData> ItemData : ItemDataContainer)
// 	{
// 		if (ItemData.IsValid() && ItemData.GetScriptStruct() == DataType)
// 		{
// 			return true;
// 		}
// 	}
//
// 	return false;
// }
//
// TInstancedStruct<FDSItemData> UDSItemDefinition::GetItemData(const UScriptStruct* DataType) const
// {
// 	for (TInstancedStruct<FDSItemData> ItemData : ItemDataContainer)
// 	{
// 		if (ItemData.IsValid() && ItemData.GetScriptStruct() == DataType)
// 		{
// 			return ItemData;
// 		}
// 	}
//
// 	return {};
// }
