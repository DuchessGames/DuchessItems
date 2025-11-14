#pragma once

#include "CoreMinimal.h"
#include "DSItemFragment.h"
#include "Engine/CancellableAsyncAction.h"
#include "DSItemFragment_Icon.generated.h"

//======================================================================================================================
// UDSItemFragment_Icon
//======================================================================================================================

UCLASS(Abstract, DisplayName = "IconBase")
class DUCHESSITEMS_API UDSItemFragment_IconBase : public UDSItemFragment
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, BlueprintPure, Category="DuchessItems|Fragment|Icon")
	[[nodiscard]] static UObject* GetIcon(UDSItem* Item);

	DECLARE_DELEGATE_OneParam(IconChangedDelegate, UObject* NewIcon);

	static void GetIconAsync(UDSItem* Item, const IconChangedDelegate& Delegate);

	static FDelegateHandle BindIconChanged(UDSItem* Item, const IconChangedDelegate& Delegate, bool AsyncLoad = true);
	static void UnbindIconChanged(UDSItem* Item, FDelegateHandle Handle);

protected:
	[[nodiscard]] virtual UObject* GetIcon_Internal(UDSItem* Item) const;
	virtual void GetIconAsync_Internal(UDSItem* Item, const IconChangedDelegate& Delegate);

	virtual FDelegateHandle BindIconChanged_Internal(UDSItem* Item, const IconChangedDelegate& Delegate, bool AsyncLoad = true);
	virtual void UnbindIconChanged_Internal(UDSItem* Item, FDelegateHandle Handle);
};

//======================================================================================================================
// UDSItemFragment_Icon_SoftObject
//======================================================================================================================

USTRUCT(BlueprintType)
struct FDSItemFragment_IconData
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category=Brush,
		meta=( AllowPrivateAccess="true", DisplayThumbnail="true", DisplayName="Image",
			AllowedClasses="/Script/Engine.Texture,/Script/Engine.MaterialInterface,/Script/Engine.SlateTextureAtlasInterface",
			DisallowedClasses = "/Script/MediaAssets.MediaTexture"))
	TSoftObjectPtr<UObject> Icon;
};

UCLASS(DisplayName = "Icon")
class DUCHESSITEMS_API UDSItemFragment_Icon : public UDSItemFragment_IconBase
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category="DuchessItems|Fragment|Icon")
	void SetIcon(UDSItem* Item,
	             UPARAM(meta=( AllowedClasses="/Script/Engine.Texture,/Script/Engine.MaterialInterface,/Script/Engine.SlateTextureAtlasInterface", DisallowedClasses = "/Script/MediaAssets.MediaTexture"))
	             TSoftObjectPtr<UObject> NewIcon);

protected:
	UPROPERTY(EditAnywhere, Category=Brush,
		meta=(DisplayThumbnail="true", DisplayName="Icon",
			AllowedClasses="/Script/Engine.Texture,/Script/Engine.MaterialInterface,/Script/Engine.SlateTextureAtlasInterface",
			DisallowedClasses = "/Script/MediaAssets.MediaTexture"))
	TSoftObjectPtr<UObject> Icon;

	[[nodiscard]] virtual UObject* GetIcon_Internal(UDSItem* Item) const override;
	virtual void GetIconAsync_Internal(UDSItem* Item, const IconChangedDelegate& Delegate) override;
};

//======================================================================================================================
// UAsyncAction_DSItemFragmentIconGet
//======================================================================================================================

UCLASS(meta = (ExposedAsyncProxy = AsyncAction), Category="DuchessItems|Fragment|Icon")
class DUCHESSITEMS_API UAsyncAction_DSItemIconGet : public UBlueprintAsyncActionBase
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, meta = (BlueprintInternalUseOnly = "true", DisplayName = "Get Async item icon"), Category="DuchessItems|Fragment|Icon")
	static UAsyncAction_DSItemIconGet* OnDSItemFragmentIconGet(UDSItem* TargetItem);

	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FItemIconGetDelegate, UObject*, NewBrush);

	UPROPERTY(BlueprintAssignable)
	FItemIconGetDelegate GetIcon;

	virtual void Activate() override;

protected:
	TWeakObjectPtr<UDSItem> TargetItem;
};

//======================================================================================================================
// UAsyncAction_DSItemFragmentIconChanged
//======================================================================================================================

UCLASS(meta = (ExposedAsyncProxy = AsyncAction), Category="DuchessItems|Fragment|Icon")
class DUCHESSITEMS_API UAsyncAction_DSItemIconChangedListener : public UCancellableAsyncAction
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, meta = (BlueprintInternalUseOnly = "true", DisplayName = "Item icon changed listener"), Category="DuchessItems|Fragment|Icon")
	static UAsyncAction_DSItemIconChangedListener* CreateDSItemIconChangedListener(UDSItem* TargetItem, bool AsyncLoadIcon = true, bool TriggeredByStart = true);

	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnItemIconChanged, UObject*, NewIcon);

	UPROPERTY(BlueprintAssignable)
	FOnItemIconChanged OnItemIconChanged;

	virtual void Activate() override;
	virtual void Cancel() override;

protected:
	TWeakObjectPtr<UDSItem> TargetItem;
	bool bAsyncLoadIcon;
	bool bTriggeredByStart;
	FDelegateHandle BindingHandle;
};
