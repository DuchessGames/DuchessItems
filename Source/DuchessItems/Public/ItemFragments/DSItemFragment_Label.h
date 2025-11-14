#pragma once

#include "CoreMinimal.h"
#include "DSItemFragment.h"
#include "Engine/CancellableAsyncAction.h"
#include "DSItemFragment_Label.generated.h"

//======================================================================================================================
// UDSItemFragment_Label
//======================================================================================================================

UCLASS(Abstract, DisplayName = "LabelBase")
class DUCHESSITEMS_API UDSItemFragment_LabelBase : public UDSItemFragment
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, BlueprintPure, Category="DuchessItems|Fragment|Label")
	[[nodiscard]] static FText GetLabel(UDSItem* Item);

	DECLARE_DELEGATE_OneParam(LabelChangedDelegate, const FText& NewText);
	
	static FDelegateHandle BindLabelChanged(UDSItem* Item, const LabelChangedDelegate& Delegate);
	static void UnbindLabelChanged(UDSItem* Item, FDelegateHandle Handle);

protected:
	[[nodiscard]] virtual FText GetLabel_Internal(UDSItem* Item) const;
	virtual FDelegateHandle BindLabelChanged_Internal(UDSItem* Item, const LabelChangedDelegate& Delegate);
	virtual void UnbindLabelChanged_Internal(UDSItem* Item, FDelegateHandle Handle);
};

//======================================================================================================================
// UDSItemFragment_Label
//======================================================================================================================

UCLASS(DisplayName = "Label")
class DUCHESSITEMS_API UDSItemFragment_Label : public UDSItemFragment_LabelBase
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category="DuchessItems|Fragment|Label")
	void SetLabel(UDSItem* Item, const FText& NewLabel);

protected:
	UPROPERTY(EditAnywhere, Category="Label")
	FText Label;

	[[nodiscard]] virtual FText GetLabel_Internal(UDSItem* Item) const override;
};

//======================================================================================================================
// UAsyncAction_DSItemFragmentLabelChanged
//======================================================================================================================

UCLASS(meta = (ExposedAsyncProxy = AsyncAction), Category="DuchessItems|Fragment|Label")
class DUCHESSITEMS_API UAsyncAction_DSItemLabelChangedListener : public UCancellableAsyncAction
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, meta = (BlueprintInternalUseOnly = "true", DisplayName = "Item label changed listener"), Category="DuchessItems|Fragment|Label")
	static UAsyncAction_DSItemLabelChangedListener* CreateDSItemLabelChangedListener(UDSItem* TargetItem,  bool TriggeredByStart = true);

	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnItemLabelChanged, const FText&, NewLabel);

	UPROPERTY(BlueprintAssignable)
	FOnItemLabelChanged OnItemLabelChanged;

	virtual void Activate() override;
	virtual void Cancel() override;

protected:
	TWeakObjectPtr<UDSItem> TargetItem;
	bool bTriggeredByStart;
	FDelegateHandle BindingHandle;
};
