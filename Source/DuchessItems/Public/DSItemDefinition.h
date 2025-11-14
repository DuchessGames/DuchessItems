#pragma once

#include "CoreMinimal.h"
#include "DSItem.h"
#include "GameplayTagContainer.h"
#include "Engine/DataAsset.h"
#include "StructUtils/InstancedStruct.h"
#include "DSItemDefinition.generated.h"

class UDSItem;
class UDSItemFragment;

UCLASS()
class DUCHESSITEMS_API UDSItemDefinition : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	UDSItemDefinition();
	
	UFUNCTION(BlueprintCallable, Category="DuchessItems|Definition")
	[[nodiscard]] FGameplayTag GetItemType() const { return ItemType; }


	UFUNCTION(BlueprintCallable, Category="DuchessItems|Definition")
	[[nodiscard]] TArray<UDSItem*> GetItems() const;


	UFUNCTION(BlueprintCallable, Category="DuchessItems|Item")
	[[nodiscard]] TArray<UDSItemFragment*> GetFragments() const;

	UFUNCTION(BlueprintCallable, Category="DuchessItems|Item")
	[[nodiscard]] bool HasFragmentByClass(TSubclassOf<UDSItemFragment> FragmentClass) const;

	template <typename T>
	[[nodiscard]] bool HasFragmentByClass() const;

	UFUNCTION(BlueprintCallable, meta = (DeterminesOutputType = "FragmentClass"), Category="DuchessItems|Item")
	[[nodiscard]] UDSItemFragment* FindFragmentByClass(TSubclassOf<UDSItemFragment> FragmentClass) const;

	template <typename T>
	[[nodiscard]] T* FindFragmentByClass() const;

	UFUNCTION(BlueprintCallable, Category="DuchessItems|Definition")
	[[nodiscard]] UDSItem* CreateItem();

	UFUNCTION(BlueprintCallable, Category="DuchessItems|Definition")
	static TArray<FPrimaryAssetType> GetPrimaryAssetTypesForTag(UPARAM(meta=(Categories="ItemType"))
		FGameplayTag ParentTag);

	//~ UObject interface
	virtual FPrimaryAssetId GetPrimaryAssetId() const override;
	virtual void GetAssetRegistryTags(FAssetRegistryTagsContext Context) const override;
	virtual void PostLoadSubobjects(FObjectInstancingGraph* OuterInstanceGraph) override;
#if WITH_EDITOR
	virtual void PostEditChangeChainProperty(FPropertyChangedChainEvent& PropertyChangedEvent) override;
#endif
	//~ End of UObject interface

protected:
	friend class UDSItem;

	UPROPERTY(EditDefaultsOnly, meta=(Categories="ItemType", DisplayPriority = 0), Category="Definition")
	FGameplayTag ItemType;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Instanced, Category="Definition", meta = (DisplayName = "Fragments", TitleProperty = EditorFriendlyName, ShowOnlyInnerProperties))
	TArray<TObjectPtr<UDSItemFragment>> Fragments;

private:
	UPROPERTY(Transient)
	mutable TArray<TWeakObjectPtr<UDSItem>> Items;

	void InitFragments();
};

template <typename T>
bool UDSItemDefinition::HasFragmentByClass() const
{
	static_assert(TIsDerivedFrom<T, UDSItemFragment>::IsDerived, "T must be derived from UDSItemFragment");
	return HasFragmentByClass(T::StaticClass());
}


template <typename T>
T* UDSItemDefinition::FindFragmentByClass() const
{
	static_assert(TIsDerivedFrom<T, UDSItemFragment>::IsDerived, "T must be derived from UDSItemFragment");
	return static_cast<T*>(FindFragmentByClass(T::StaticClass()));
}

// UPROPERTY(EditDefaultsOnly, Category="Definition", Meta = (TitleProperty = "DataName"))
// TArray<TInstancedStruct<FDSItemData>> ItemDataContainer;

// UFUNCTION(BlueprintCallable, Category="DuchessItems|Item")
// [[nodiscard]] bool HasItemData(const UScriptStruct* DataType) const;
//
// UFUNCTION(BlueprintCallable, Category="DuchessItems|Item")
// [[nodiscard]] TInstancedStruct<FDSItemData> GetItemData(const UScriptStruct* DataType) const;
