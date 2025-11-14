
#include "ItemFragments/DSItemFragment_ToolTip.h"

#include "DSItem.h"
#include "DSItemTags.h"

//======================================================================================================================
// UDSItemFragment_ToolTipBase
//======================================================================================================================

FText UDSItemFragment_ToolTipBase::GetToolTip(UDSItem* Item)
{
	if (!IsValid(Item))
	{
		return FText::GetEmpty();
	}

	if (ThisClass* Fragment = Item->FindFragmentByClass<ThisClass>())
	{
		return Fragment->GetToolTip_Internal(Item);
	}

	return FText::GetEmpty();
}

FDelegateHandle UDSItemFragment_ToolTipBase::BindToolTipChanged(UDSItem* Item, const ToolTipChangedDelegate& Delegate)
{
	if (!IsValid(Item))
	{
		return FDelegateHandle();
	}

	if (ThisClass* Fragment = Item->FindFragmentByClass<ThisClass>())
	{
		return Fragment->BindToolTipChanged_Internal(Item, Delegate);
	}

	return FDelegateHandle();
}

void UDSItemFragment_ToolTipBase::UnbindToolTipChanged(UDSItem* Item, FDelegateHandle Handle)
{
	if (!IsValid(Item))
	{
		return;
	}

	if (ThisClass* Fragment = Item->FindFragmentByClass<ThisClass>())
	{
		Fragment->UnbindToolTipChanged_Internal(Item, Handle);
	}
}

FText UDSItemFragment_ToolTipBase::GetToolTip_Internal(UDSItem* Item) const
{
	return FText::GetEmpty();
}

FDelegateHandle UDSItemFragment_ToolTipBase::BindToolTipChanged_Internal(UDSItem* Item, const ToolTipChangedDelegate& Delegate)
{
	if (!IsValid(Item) || !Delegate.IsBound())
	{
		return FDelegateHandle();
	}
	UDSItem::FOnItemDataChanged WrapDelegate = UDSItem::FOnItemDataChanged::CreateWeakLambda(
		this,
		[this, Item, Delegate](const FGameplayTag& Key, const FInstancedStruct& NewData)
		{
			Delegate.Execute(GetToolTip_Internal(Item));
		});

	return Item->BindItemDataChanged(DSItemTags::ItemDataType_UI_ToolTip, WrapDelegate);
}

void UDSItemFragment_ToolTipBase::UnbindToolTipChanged_Internal(UDSItem* Item, FDelegateHandle Handle)
{
	if (!IsValid(Item) || !Handle.IsValid())
	{
		return;
	}

	Item->UnbindItemDataChanged(DSItemTags::ItemDataType_UI_ToolTip, Handle);
}

//======================================================================================================================
// UDSItemFragment_ToolTip
//======================================================================================================================

void UDSItemFragment_ToolTip::SetToolTip(UDSItem* Item, const FText& NewToolTip)
{
	if (!IsValid(Item))
	{
		return;
	}

	Item->SetItemData(DSItemTags::ItemDataType_UI_ToolTip, NewToolTip);
}

FText UDSItemFragment_ToolTip::GetToolTip_Internal(UDSItem* Item) const
{
	if (Item->HasItemData(DSItemTags::ItemDataType_UI_ToolTip))
	{
		return Item->GetItemData<FText>(DSItemTags::ItemDataType_UI_ToolTip);
	}

	return ToolTip;
}

//======================================================================================================================
// UAsyncAction_DSItemFragmentToolTipChanged
//======================================================================================================================

UAsyncAction_DSItemToolTipChangedListener* UAsyncAction_DSItemToolTipChangedListener::CreateDSItemToolTipChangedListener(UDSItem* TargetItem, bool TriggeredByStart)
{
	if (!IsValid(TargetItem))
	{
		return nullptr;
	}

	ThisClass* Action = NewObject<ThisClass>();
	Action->TargetItem = TargetItem;
	Action->bTriggeredByStart = TriggeredByStart;
	return Action;
}

void UAsyncAction_DSItemToolTipChangedListener::Activate()
{
	if (TargetItem.IsValid())
	{
		UDSItemFragment_ToolTipBase::ToolTipChangedDelegate Delegate;
		Delegate.BindWeakLambda(this, [this](const FText& NewText)
		{
			OnItemToolTipChanged.Broadcast(NewText);
		});

		BindingHandle = UDSItemFragment_ToolTipBase::BindToolTipChanged(TargetItem.Get(), Delegate);

		if (bTriggeredByStart)
		{
			OnItemToolTipChanged.Broadcast(UDSItemFragment_ToolTipBase::GetToolTip(TargetItem.Get()));
		}
	}
	else
	{
		Cancel();
	}
}

void UAsyncAction_DSItemToolTipChangedListener::Cancel()
{
	if (TargetItem.IsValid() && BindingHandle.IsValid())
	{
		UDSItemFragment_ToolTipBase::UnbindToolTipChanged(TargetItem.Get(), BindingHandle);
	}
	Super::Cancel();
}
