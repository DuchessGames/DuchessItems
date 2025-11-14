#include "ItemFragments/DSItemFragment_Label.h"
#include "DSItem.h"
#include "DSItemTags.h"

//======================================================================================================================
// UDSItemFragment_LabelBase
//======================================================================================================================

FText UDSItemFragment_LabelBase::GetLabel(UDSItem* Item)
{
	if (!IsValid(Item))
	{
		return FText::GetEmpty();
	}

	if (ThisClass* Fragment = Item->FindFragmentByClass<ThisClass>())
	{
		return Fragment->GetLabel_Internal(Item);
	}

	return FText::GetEmpty();
}

FDelegateHandle UDSItemFragment_LabelBase::BindLabelChanged(UDSItem* Item, const LabelChangedDelegate& Delegate)
{
	if (!IsValid(Item))
	{
		return FDelegateHandle();
	}

	if (ThisClass* Fragment = Item->FindFragmentByClass<ThisClass>())
	{
		return Fragment->BindLabelChanged_Internal(Item, Delegate);
	}

	return FDelegateHandle();
}

void UDSItemFragment_LabelBase::UnbindLabelChanged(UDSItem* Item, FDelegateHandle Handle)
{
	if (!IsValid(Item))
	{
		return;
	}

	if (ThisClass* Fragment = Item->FindFragmentByClass<ThisClass>())
	{
		Fragment->UnbindLabelChanged_Internal(Item, Handle);
	}
}

FText UDSItemFragment_LabelBase::GetLabel_Internal(UDSItem* Item) const
{
	return FText::GetEmpty();
}

FDelegateHandle UDSItemFragment_LabelBase::BindLabelChanged_Internal(UDSItem* Item, const LabelChangedDelegate& Delegate)
{
	if (!IsValid(Item) || !Delegate.IsBound())
	{
		return FDelegateHandle();
	}
	UDSItem::FOnItemDataChanged WrapDelegate = UDSItem::FOnItemDataChanged::CreateWeakLambda(
		this,
		[this, Item, Delegate](const FGameplayTag& Key, const FInstancedStruct& NewData)
		{
			Delegate.Execute(GetLabel_Internal(Item));
		});

	return Item->BindItemDataChanged(DSItemTags::ItemDataType_UI_Label, WrapDelegate);
}

void UDSItemFragment_LabelBase::UnbindLabelChanged_Internal(UDSItem* Item, FDelegateHandle Handle)
{
	if (!IsValid(Item) || !Handle.IsValid())
	{
		return;
	}

	Item->UnbindItemDataChanged(DSItemTags::ItemDataType_UI_Label, Handle);
}

//======================================================================================================================
// UDSItemFragment_Label
//======================================================================================================================

void UDSItemFragment_Label::SetLabel(UDSItem* Item, const FText& NewLabel)
{
	if (!IsValid(Item))
	{
		return;
	}

	Item->SetItemData(DSItemTags::ItemDataType_UI_Label, NewLabel);
}

FText UDSItemFragment_Label::GetLabel_Internal(UDSItem* Item) const
{
	if (Item->HasItemData(DSItemTags::ItemDataType_UI_Label))
	{
		return Item->GetItemData<FText>(DSItemTags::ItemDataType_UI_Label);
	}

	return Label;
}

//======================================================================================================================
// UAsyncAction_DSItemFragmentLabelChanged
//======================================================================================================================

UAsyncAction_DSItemLabelChangedListener* UAsyncAction_DSItemLabelChangedListener::CreateDSItemLabelChangedListener(UDSItem* TargetItem, bool TriggeredByStart)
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

void UAsyncAction_DSItemLabelChangedListener::Activate()
{
	if (TargetItem.IsValid())
	{
		UDSItemFragment_LabelBase::LabelChangedDelegate Delegate;
		Delegate.BindWeakLambda(this, [this](const FText& NewText)
		{
			OnItemLabelChanged.Broadcast(NewText);
		});

		BindingHandle = UDSItemFragment_LabelBase::BindLabelChanged(TargetItem.Get(), Delegate);

		if (bTriggeredByStart)
		{
			OnItemLabelChanged.Broadcast(UDSItemFragment_LabelBase::GetLabel(TargetItem.Get()));
		}
	}
	else
	{
		Cancel();
	}
}

void UAsyncAction_DSItemLabelChangedListener::Cancel()
{
	if (TargetItem.IsValid() && BindingHandle.IsValid())
	{
		UDSItemFragment_LabelBase::UnbindLabelChanged(TargetItem.Get(), BindingHandle);
	}
	Super::Cancel();
}
