// Copyright (C) 2024, UnderLib

#include "ItemFragments/DSItemFragment_Icon.h"

#include "DSItem.h"
#include "DSItemTags.h"
#include "Net/UnrealNetwork.h"
#include "Net/Core/PushModel/PushModel.h"

// -----------------------------------------------------------------------------
//	UDSItemFragment_Icon
// -----------------------------------------------------------------------------

UObject* UDSItemFragment_IconBase::GetIcon(UDSItem* Item)
{
	if (!IsValid(Item))
	{
		return nullptr;
	}

	if (ThisClass* Fragment = Item->FindFragmentByClass<ThisClass>())
	{
		return Fragment->GetIcon_Internal(Item);
	}

	return nullptr;
}

void UDSItemFragment_IconBase::GetIconAsync(UDSItem* Item, const IconChangedDelegate& Delegate)
{
	if (!IsValid(Item))
	{
		return;
	}

	if (ThisClass* Fragment = Item->FindFragmentByClass<ThisClass>())
	{
		Fragment->GetIconAsync_Internal(Item, Delegate);
	}
}

FDelegateHandle UDSItemFragment_IconBase::BindIconChanged(UDSItem* Item, const IconChangedDelegate& Delegate, bool AsyncLoad)
{
	if (!IsValid(Item))
	{
		return FDelegateHandle();
	}

	if (ThisClass* Fragment = Item->FindFragmentByClass<ThisClass>())
	{
		return Fragment->BindIconChanged_Internal(Item, Delegate, AsyncLoad);
	}

	return FDelegateHandle();
}

void UDSItemFragment_IconBase::UnbindIconChanged(UDSItem* Item, FDelegateHandle Handle)
{
	if (!IsValid(Item))
	{
		return;
	}

	if (ThisClass* Fragment = Item->FindFragmentByClass<ThisClass>())
	{
		Fragment->UnbindIconChanged_Internal(Item, Handle);
	}
}

UObject* UDSItemFragment_IconBase::GetIcon_Internal(UDSItem* Item) const
{
	return nullptr;
}

void UDSItemFragment_IconBase::GetIconAsync_Internal(UDSItem* Item, const IconChangedDelegate& Delegate)
{
	Delegate.ExecuteIfBound(GetIcon_Internal(Item));
}

FDelegateHandle UDSItemFragment_IconBase::BindIconChanged_Internal(UDSItem* Item, const IconChangedDelegate& Delegate, bool AsyncLoad)
{
	if (!IsValid(Item) || !Delegate.IsBound())
	{
		return FDelegateHandle();
	}

	UDSItem::FOnItemDataChanged WrapDelegate = UDSItem::FOnItemDataChanged::CreateWeakLambda(
		this,
		[this, Item, AsyncLoad, Delegate](const FGameplayTag& Key, const FInstancedStruct& NewData)
		{
			if (AsyncLoad)
			{
				GetIconAsync_Internal(Item, Delegate);
			}
			else
			{
				Delegate.Execute(GetIcon_Internal(Item));
			}
		});

	return Item->BindItemDataChanged(DSItemTags::ItemDataType_UI_Icon, WrapDelegate);
}

void UDSItemFragment_IconBase::UnbindIconChanged_Internal(UDSItem* Item, FDelegateHandle Handle)
{
	if (!IsValid(Item) || !Handle.IsValid())
	{
		return;
	}
	Item->UnbindItemDataChanged(DSItemTags::ItemDataType_UI_Icon, Handle);
}

// -----------------------------------------------------------------------------
//	UDSItemFragment_Icon_Brush
// -----------------------------------------------------------------------------

// void UDSItemFragment_Icon_Brush::SetIconBrush(UDSItem* Item, const FSlateBrush& NewIcon)
// {
// 	if (!IsValid(Item))
// 	{
// 		return;
// 	}
//
// 	Item->SetItemData(DSItemTags::ItemDataType_UI_Icon_Brush, NewIcon);
// }
//
//
// FSlateBrush UDSItemFragment_Icon_Brush::GetIcon_Internal(UDSItem* Item) const
// {
// 	if (Item->HasItemData(DSItemTags::ItemDataType_UI_Icon_Brush))
// 	{
// 		return Item->GetItemData<FSlateBrush>(DSItemTags::ItemDataType_UI_Icon_Brush);
// 	}
// 	return IconBrush;
// }

// -----------------------------------------------------------------------------
//	UDSItemFragment_Icon
// -----------------------------------------------------------------------------

void UDSItemFragment_Icon::SetIcon(UDSItem* Item, TSoftObjectPtr<UObject> NewIcon)
{
	if (!IsValid(Item))
	{
		return;
	}

	Item->SetItemData(DSItemTags::ItemDataType_UI_Icon_Brush, FDSItemFragment_IconData(NewIcon));
}

UObject* UDSItemFragment_Icon::GetIcon_Internal(UDSItem* Item) const
{
	if (Item->HasItemData(DSItemTags::ItemDataType_UI_Icon_SoftObject))
	{
		FDSItemFragment_IconData Data = Item->GetItemData<FDSItemFragment_IconData>(DSItemTags::ItemDataType_UI_Icon_SoftObject);
		if (Data.Icon.IsValid() && !Data.Icon.IsNull())
		{
			return Data.Icon.LoadSynchronous();
		}
	}

	return Icon.LoadSynchronous();
}

void UDSItemFragment_Icon::GetIconAsync_Internal(UDSItem* Item, const IconChangedDelegate& Delegate)
{
	TSoftObjectPtr<UObject> FindIcon = Icon;

	if (Item->HasItemData(DSItemTags::ItemDataType_UI_Icon_SoftObject))
	{
		FDSItemFragment_IconData Data = Item->GetItemData<FDSItemFragment_IconData>(DSItemTags::ItemDataType_UI_Icon_SoftObject);
		if (Data.Icon.IsValid() && !Data.Icon.IsNull())
		{
			FindIcon = Data.Icon;
		}
	}

	if (FindIcon.IsNull())
	{
		Delegate.ExecuteIfBound(nullptr);
		return;
	}

	if (FindIcon.IsValid())
	{
		Delegate.ExecuteIfBound(FindIcon.Get());
	}
	else
	{
		FindIcon.LoadAsync(
			FLoadSoftObjectPathAsyncDelegate::CreateWeakLambda(
				this,
				[this, Item, Delegate](const FSoftObjectPath& Path, UObject* LoadedObj)
				{
					Delegate.ExecuteIfBound(LoadedObj);
				}
			)
		);
	}
}

// -----------------------------------------------------------------------------
//	UAsyncAction_DSItemFragmentIconGet
// -----------------------------------------------------------------------------

UAsyncAction_DSItemIconGet* UAsyncAction_DSItemIconGet::OnDSItemFragmentIconGet(UDSItem* TargetItem)
{
	if (!IsValid(TargetItem))
	{
		return nullptr;
	}

	ThisClass* Action = NewObject<ThisClass>();
	Action->TargetItem = TargetItem;
	return Action;
}

void UAsyncAction_DSItemIconGet::Activate()
{
	if (TargetItem.IsValid())
	{
		UDSItemFragment_IconBase::IconChangedDelegate Delegate;
		Delegate.BindWeakLambda(this, [this](UObject* NewIcon)
		{
			GetIcon.Broadcast(NewIcon);
			SetReadyToDestroy();
		});
		UDSItemFragment_IconBase::GetIconAsync(TargetItem.Get(), Delegate);
	}
	else
	{
		SetReadyToDestroy();
	}
}

// -----------------------------------------------------------------------------
//	UAsyncAction_DSItemFragmentIconChanged
// -----------------------------------------------------------------------------

UAsyncAction_DSItemIconChangedListener* UAsyncAction_DSItemIconChangedListener::CreateDSItemIconChangedListener(UDSItem* TargetItem, bool AsyncLoadIcon, bool TriggeredByStart)
{
	if (!IsValid(TargetItem))
	{
		return nullptr;
	}

	ThisClass* Action = NewObject<ThisClass>();
	Action->TargetItem = TargetItem;
	Action->bAsyncLoadIcon = AsyncLoadIcon;
	Action->bTriggeredByStart = TriggeredByStart;
	return Action;
}

void UAsyncAction_DSItemIconChangedListener::Activate()
{
	if (TargetItem.IsValid())
	{
		UDSItemFragment_IconBase::IconChangedDelegate Delegate;
		Delegate.BindWeakLambda(this, [this](UObject* NewIcon)
		{
			OnItemIconChanged.Broadcast(NewIcon);
		});

		BindingHandle = UDSItemFragment_IconBase::BindIconChanged(TargetItem.Get(), Delegate, bAsyncLoadIcon);

		if (bTriggeredByStart)
		{
			if (bAsyncLoadIcon)
			{
				UDSItemFragment_IconBase::GetIconAsync(TargetItem.Get(), Delegate);
			}
			else
			{
				OnItemIconChanged.Broadcast(UDSItemFragment_IconBase::GetIcon(TargetItem.Get()));
			}
		}
	}
	else
	{
		Cancel();
	}
}

void UAsyncAction_DSItemIconChangedListener::Cancel()
{
	if (TargetItem.IsValid() && BindingHandle.IsValid())
	{
		UDSItemFragment_IconBase::UnbindIconChanged(TargetItem.Get(), BindingHandle);
	}
	Super::Cancel();
}
