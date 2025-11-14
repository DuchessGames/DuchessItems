#pragma once

#include "CoreMinimal.h"
#include "DSItemFragment.h"
#include "Engine/CancellableAsyncAction.h"
#include "DSItemFragment_ToolTip.generated.h"

//======================================================================================================================
// UDSItemFragment_ToolTip
//======================================================================================================================

UCLASS(Abstract, DisplayName = "ToolTipBase")
class DUCHESSITEMS_API UDSItemFragment_ToolTipBase : public UDSItemFragment
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, BlueprintPure, Category="DuchessItems|Fragment|ToolTip")
	[[nodiscard]] static FText GetToolTip(UDSItem* Item);

	DECLARE_DELEGATE_OneParam(ToolTipChangedDelegate, const FText& NewText);
	
	static FDelegateHandle BindToolTipChanged(UDSItem* Item, const ToolTipChangedDelegate& Delegate);
	static void UnbindToolTipChanged(UDSItem* Item, FDelegateHandle Handle);

protected:
	[[nodiscard]] virtual FText GetToolTip_Internal(UDSItem* Item) const;
	virtual FDelegateHandle BindToolTipChanged_Internal(UDSItem* Item, const ToolTipChangedDelegate& Delegate);
	virtual void UnbindToolTipChanged_Internal(UDSItem* Item, FDelegateHandle Handle);
};

//======================================================================================================================
// UDSItemFragment_ToolTip
//======================================================================================================================

UCLASS(DisplayName = "ToolTip")
class DUCHESSITEMS_API UDSItemFragment_ToolTip : public UDSItemFragment_ToolTipBase
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category="DuchessItems|Fragment|ToolTip")
	void SetToolTip(UDSItem* Item, const FText& NewToolTip);

protected:
	UPROPERTY(EditAnywhere, Category="ToolTip")
	FText ToolTip;

	[[nodiscard]] virtual FText GetToolTip_Internal(UDSItem* Item) const override;
};

//======================================================================================================================
// UAsyncAction_DSItemFragmentToolTipChanged
//======================================================================================================================

UCLASS(meta = (ExposedAsyncProxy = AsyncAction), Category="DuchessItems|Fragment|ToolTip")
class DUCHESSITEMS_API UAsyncAction_DSItemToolTipChangedListener : public UCancellableAsyncAction
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, meta = (BlueprintInternalUseOnly = "true", DisplayName = "Item ToolTip changed listener"), Category="DuchessItems|Fragment|ToolTip")
	static UAsyncAction_DSItemToolTipChangedListener* CreateDSItemToolTipChangedListener(UDSItem* TargetItem,  bool TriggeredByStart = true);

	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnItemToolTipChanged, const FText&, NewToolTip);

	UPROPERTY(BlueprintAssignable)
	FOnItemToolTipChanged OnItemToolTipChanged;

	virtual void Activate() override;
	virtual void Cancel() override;

protected:
	TWeakObjectPtr<UDSItem> TargetItem;
	bool bTriggeredByStart;
	FDelegateHandle BindingHandle;
};
