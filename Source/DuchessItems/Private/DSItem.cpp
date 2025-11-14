#include "DSItem.h"

#include "DSItemDefinition.h"
#include "DSItemFragment.h"
#include "Iris/ReplicationSystem/ReplicationFragmentUtil.h"
#include "Net/UnrealNetwork.h"


bool FDSItemDataContainer::HasItemData(const FGameplayTag& Key) const
{
	if (!Key.IsValid())
	{
		return false;
	}

	for (const FDSItemDataEntry& Entry : Entries)
	{
		if (Entry.Key == Key)
		{
			return true;
		}
	}
	return false;
}

FInstancedStruct FDSItemDataContainer::GetItemData(const FGameplayTag& Key) const
{
	if (!Key.IsValid())
	{
		return FInstancedStruct();
	}

	for (const FDSItemDataEntry& Entry : Entries)
	{
		if (Entry.Key == Key)
		{
			return Entry.Data;
		}
	}
	return FInstancedStruct();
}

TArray<FInstancedStruct> FDSItemDataContainer::CollectItemData(const FGameplayTagContainer& KeyFilters) const
{
	TArray<FInstancedStruct> Result;
	for (const FDSItemDataEntry& Entry : Entries)
	{
		if (Entry.Key.MatchesAny(KeyFilters))
		{
			Result.Add(Entry.Data);
		}
	}
	return Result;
}

void FDSItemDataContainer::SetItemData(const FGameplayTag& Key, FInstancedStruct Data)
{
	if (!Key.IsValid())
	{
		return;
	}

	for (FDSItemDataEntry& Entry : Entries)
	{
		if (Entry.Key == Key)
		{
			Entry.Data = Data;
			Item->RouteItemDataChanged(Key, Data);
			MarkItemDirty(Entry);
			return;
		}
	}
	FDSItemDataEntry& Entry = Entries.Emplace_GetRef(Key, Data);
	Item->RouteItemDataChanged(Key, Data);
	MarkItemDirty(Entry);
}

void FDSItemDataContainer::ResetItemData(const FGameplayTag& Key)
{
	if (!Key.IsValid())
	{
		return;
	}

	for (auto It = Entries.CreateIterator(); It; ++It)
	{
		FDSItemDataEntry& Entry = *It;
		if (Entry.Key == Key)
		{
			It.RemoveCurrent();
			Item->RouteItemDataChanged(Key, FInstancedStruct());
			MarkArrayDirty();
			return;
		}
	}
}

void FDSItemDataContainer::PreReplicatedRemove(const TArrayView<int32> RemovedIndices, int32 FinalSize)
{
	check(Item.IsValid());

	for (int32 Index : RemovedIndices)
	{
		const FGameplayTag& Key = Entries[Index].Key;
		Entries[Index].Data = FInstancedStruct();
		Item->RouteItemDataChanged(Key, FInstancedStruct());
	}
}

void FDSItemDataContainer::PostReplicatedAdd(const TArrayView<int32> AddedIndices, int32 FinalSize)
{
	check(Item.IsValid());

	for (int32 Index : AddedIndices)
	{
		Item->RouteItemDataChanged(Entries[Index].Key, Entries[Index].Data);
	}
}

void FDSItemDataContainer::PostReplicatedChange(const TArrayView<int32> ChangedIndices, int32 FinalSize)
{
	PostReplicatedAdd(ChangedIndices, FinalSize);
}


UDSItem::UDSItem() : ItemData(this)
{
}

UDSItemDefinition* UDSItem::GetDefinition() const
{
	check(IsValid(Definition));
	return Definition;
}

FGameplayTag UDSItem::GetItemType() const
{
	check(IsValid(Definition));
	return Definition->GetItemType();
}

TArray<UDSItemFragment*> UDSItem::GetFragments() const
{
	check(IsValid(Definition));
	return Definition->GetFragments();
}

bool UDSItem::HasFragmentByClass(TSubclassOf<UDSItemFragment> FragmentClass) const
{
	return FindFragmentByClass(FragmentClass) != nullptr;
}

UDSItemFragment* UDSItem::FindFragmentByClass(TSubclassOf<UDSItemFragment> FragmentClass) const
{
	check(IsValid(Definition));

	return Definition->FindFragmentByClass(FragmentClass);
}

bool UDSItem::HasItemData(const FGameplayTag& Key) const
{
	return ItemData.HasItemData(Key);
}

FInstancedStruct UDSItem::GetItemData(const FGameplayTag& Key) const
{
	return ItemData.GetItemData(Key);
}

TArray<FInstancedStruct> UDSItem::CollectItemData(const FGameplayTagContainer& KeyFilters) const
{
	return ItemData.CollectItemData(KeyFilters);
}

void UDSItem::SetItemData(const FGameplayTag& Key, const FInstancedStruct& Data)
{
	ItemData.SetItemData(Key, Data);
}

void UDSItem::ResetItemData(const FGameplayTag& Key)
{
	ItemData.ResetItemData(Key);
}

// UDSItem::FItemDataChangedDelegate& UDSItem::GetItemDataChangedDelegate(const FGameplayTag& Key)
// {
// 	return DataChangedDelegates.FindOrAdd(Key);
// }

FDelegateHandle UDSItem::BindItemDataChanged(const FGameplayTag& Key, FItemDataChangedDelegate::FDelegate Delegate)
{
	return DataChangedDelegates.FindOrAdd(Key).Add(Delegate);
}

void UDSItem::UnbindItemDataChanged(const FGameplayTag& Key, FDelegateHandle Handle)
{
	DataChangedDelegates.FindOrAdd(Key).Remove(Handle);
}

UDSItem* UDSItem::CreateCloneItem() const
{
	check(IsValid(Definition));
	UDSItem* CloneItem = Definition->CreateItem();

	if (!IsValid(CloneItem))
	{
		return nullptr;
	}

	for (const FDSItemDataEntry& Entry : ItemData.Entries)
	{
		CloneItem->SetItemData(Entry.Key, Entry.Data);
	}

	return CloneItem;
}

void UDSItem::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	UObject::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME_CONDITION(ThisClass, Definition, COND_InitialOnly)
	DOREPLIFETIME(ThisClass, ItemData);
}

#if UE_WITH_IRIS
void UDSItem::RegisterReplicationFragments(UE::Net::FFragmentRegistrationContext& Context, UE::Net::EFragmentRegistrationFlags RegistrationFlags)
{
	using namespace UE::Net;
	FReplicationFragmentUtil::CreateAndRegisterFragmentsForObject(this, Context, RegistrationFlags);
}

#endif // UE_WITH_IRIS

void UDSItem::RouteItemDataChanged(const FGameplayTag& Key, const FInstancedStruct& NewData)
{
	if (!Key.IsValid())
	{
		return;
	}

	for (auto Pair : DataChangedDelegates)
	{
		const FGameplayTag& DelegateKey = Pair.Key;
		if (DelegateKey.MatchesTag(Key))
		{
			Pair.Value.Broadcast(Key, NewData);
		}
	}
}

UAsyncAction_DSItemDataChangedListener* UAsyncAction_DSItemDataChangedListener::CreateDSItemDataChangedListener(UDSItem* TargetItem, const FGameplayTag& Key, bool TriggeredByStart)
{
	if (!IsValid(TargetItem) || !Key.IsValid())
	{
		return nullptr;
	}

	UAsyncAction_DSItemDataChangedListener* Action = NewObject<UAsyncAction_DSItemDataChangedListener>();
	Action->TargetItem = TargetItem;
	Action->Key = Key;
	Action->bTriggeredByStart = TriggeredByStart;
	return Action;
}

void UAsyncAction_DSItemDataChangedListener::Activate()
{
	if (TargetItem.IsValid())
	{
		UDSItem::FOnItemDataChanged Delegate = UDSItem::FOnItemDataChanged::CreateWeakLambda(this, [this](const FGameplayTag& Key, const FInstancedStruct& NewData)
		{
			OnItemDataChanged.Broadcast(Key, NewData);
		});
		
		DelegateHandle = TargetItem->BindItemDataChanged(Key, Delegate);
		
		if (bTriggeredByStart)
		{
			Delegate.Execute(Key, TargetItem->GetItemData(Key));
		}
	}
	else
	{
		Cancel();
	}
}

void UAsyncAction_DSItemDataChangedListener::Cancel()
{
	if (TargetItem.IsValid())
	{
		TargetItem->UnbindItemDataChanged(Key, DelegateHandle);
	}
	Super::Cancel();
}
