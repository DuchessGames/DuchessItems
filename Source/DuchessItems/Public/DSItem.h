#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "Engine/CancellableAsyncAction.h"
#include "Net/Serialization/FastArraySerializer.h"
#include "DSInstancedStruct.h"
#include "DSItem.generated.h"

//======================================================================================================================
// FDSItemDataEntry
//======================================================================================================================

/**
 * @struct FDSItemDataEntry
 * @brief Represents an entry of item data in a fast array serializer.
 */
USTRUCT()
struct FDSItemDataEntry : public FFastArraySerializerItem
{
	GENERATED_BODY()
	FDSItemDataEntry()
	{
	}

	FDSItemDataEntry(const FGameplayTag& InKey, const FInstancedStruct& InItemData) : Key(InKey), Data(InItemData)
	{
	}

private:
	friend struct FDSItemDataContainer;
	friend class UDSItem;

	UPROPERTY()
	FGameplayTag Key;

	UPROPERTY()
	FInstancedStruct Data;
};

//======================================================================================================================
// FDSItemDataContainer
//======================================================================================================================

/**
 * @struct FDSItemDataContainer
 * @brief A container for item data that uses fast array serialization.
 */
USTRUCT()
struct FDSItemDataContainer : public FFastArraySerializer
{
	GENERATED_BODY()

public:
	FDSItemDataContainer()
		: Item(nullptr)
	{
	}

	FDSItemDataContainer(UDSItem* InItem)
		: Item(InItem)
	{
	}

	[[nodiscard]] bool HasItemData(const FGameplayTag& Key) const;

	[[nodiscard]] FInstancedStruct GetItemData(const FGameplayTag& Key) const;

	[[nodiscard]] TArray<FInstancedStruct> CollectItemData(const FGameplayTagContainer& KeyFilters) const;

	void SetItemData(const FGameplayTag& Key, FInstancedStruct Data);

	void ResetItemData(const FGameplayTag& Key);

	//~FFastArraySerializer contract
	void PreReplicatedRemove(const TArrayView<int32> RemovedIndices, int32 FinalSize);
	void PostReplicatedAdd(const TArrayView<int32> AddedIndices, int32 FinalSize);
	void PostReplicatedChange(const TArrayView<int32> ChangedIndices, int32 FinalSize);
	//~End of FFastArraySerializer contract

	bool NetDeltaSerialize(FNetDeltaSerializeInfo& DeltaParms)
	{
		return FFastArraySerializer::FastArrayDeltaSerialize<FDSItemDataEntry, FDSItemDataContainer>(Entries, DeltaParms, *this);
	}

private:
	friend class UDSItem;

	UPROPERTY(NotReplicated)
	TWeakObjectPtr<UDSItem> Item;

	UPROPERTY()
	TArray<FDSItemDataEntry> Entries;
};

template <>
struct TStructOpsTypeTraits<FDSItemDataContainer> : public TStructOpsTypeTraitsBase2<FDSItemDataContainer>
{
	enum { WithNetDeltaSerializer = true };
};

class UDSItemFragment;
class UDSItemDefinition;


//======================================================================================================================
// UDSItem
//======================================================================================================================

/**
 * @class UDSItem
 * @brief Represents an item in the game.
 */
UCLASS(BlueprintType, Category="DuchessItems|Item")
class DUCHESSITEMS_API UDSItem : public UObject
{
	GENERATED_BODY()

public:
	UDSItem();

	/**
	 * @brief Gets the definition of the item.
	 * @return The item definition.
	 */
	UFUNCTION(BlueprintCallable, Category="DuchessItems|Item")
	[[nodiscard]] UDSItemDefinition* GetDefinition() const;

	/**
	 * @brief Gets the type of the item.
	 * @return The item type.
	 */
	UFUNCTION(BlueprintCallable, Category="DuchessItems|Item")
	[[nodiscard]] FGameplayTag GetItemType() const;

	/**
	 * @brief Gets all fragments of the item.
	 * @return An array of item fragments.
	 */
	UFUNCTION(BlueprintCallable, Category="DuchessItems|Item")
	[[nodiscard]] TArray<UDSItemFragment*> GetFragments() const;

	/**
	 * @brief Checks if the item has a specific fragment.
	 * @param FragmentClass The class of the fragment to check for.
	 * @return True if the item has the fragment, false otherwise.
	 */
	UFUNCTION(BlueprintCallable, Category="DuchessItems|Item")
	[[nodiscard]] bool HasFragmentByClass(TSubclassOf<UDSItemFragment> FragmentClass) const;

	template <typename T>
	[[nodiscard]] bool HasFragmentByClass() const;

	/**
	 * @brief Finds a specific fragment of the item.
	 * @param FragmentClass The class of the fragment to find.
	 * @return The found fragment, or nullptr if not found.
	 */
	UFUNCTION(BlueprintCallable,  meta = (DeterminesOutputType = "FragmentClass"), Category="DuchessItems|Item")
	[[nodiscard]] UDSItemFragment* FindFragmentByClass(TSubclassOf<UDSItemFragment> FragmentClass) const;

	template <typename T>
	[[nodiscard]] T* FindFragmentByClass() const;

	/**
	 * @brief Checks if the item has specific data.
	 * @param Key The key of the data to check for.
	 * @return True if the item has the data, false otherwise.
	 */
	UFUNCTION(BlueprintCallable, Category="DuchessItems|Item")
	[[nodiscard]] bool HasItemData(const FGameplayTag& Key) const;

	/**
	 * @brief Gets specific data from the item.
	 * @param Key The key of the data to get.
	 * @return The item data.
	 */
	UFUNCTION(BlueprintCallable, Category="DuchessItems|Item")
	[[nodiscard]] FInstancedStruct GetItemData(const FGameplayTag& Key) const;

	template <typename T>
	T GetItemData(const FGameplayTag& Key, const T& DefaultValue = {}) const;

	/**
	 * @brief Collects item data based on key filters.
	 * @param KeyFilters The key filters to use.
	 * @return An array of item data.
	 */
	UFUNCTION(BlueprintCallable, Category="DuchessItems|Item")
	[[nodiscard]] TArray<FInstancedStruct> CollectItemData(const FGameplayTagContainer& KeyFilters) const;

	/**
	 * @brief Sets specific data on the item.
	 * @param Key The key of the data to set.
	 * @param Data The data to set.
	 */
	UFUNCTION(BlueprintCallable, Category="DuchessItems|Item")
	void SetItemData(const FGameplayTag& Key, const FInstancedStruct& Data);

	template <typename T>
	void SetItemData(const FGameplayTag& Key, const T& Data);

	/**
	 * @brief Resets specific data on the item.
	 * @param Key The key of the data to reset.
	 */
	UFUNCTION(BlueprintCallable, Category="DuchessItems|Item")
	void ResetItemData(const FGameplayTag& Key);

	/**
	 * @brief Gets the delegate that is called when item data changes.
	 * @param Key The key of the data to get the delegate for.
	 * @return The delegate.
	 */

	// FItemDataChangedDelegate& GetItemDataChangedDelegate(const FGameplayTag& Key);
	//
	DECLARE_MULTICAST_DELEGATE_TwoParams(FItemDataChangedDelegate, const FGameplayTag& Key, const FInstancedStruct& NewData);

	typedef  FItemDataChangedDelegate::FDelegate FOnItemDataChanged;
	FDelegateHandle BindItemDataChanged(const FGameplayTag& Key, FItemDataChangedDelegate::FDelegate Delegate);
	void UnbindItemDataChanged(const FGameplayTag& Key, FDelegateHandle Handle);

	/**
	 * @brief Creates a clone of the item.
	 * @return The cloned item.
	 */
	UFUNCTION(BlueprintCallable, Category="DuchessItems|Item")
	UDSItem* CreateCloneItem() const;

	//~UObject interface
	virtual bool IsSupportedForNetworking() const override { return true; }
#if UE_WITH_IRIS
	/** Register all replication fragments */
	virtual void RegisterReplicationFragments(UE::Net::FFragmentRegistrationContext& Context, UE::Net::EFragmentRegistrationFlags RegistrationFlags) override;
#endif // UE_WITH_IRIS
	//~End of UObject interface

private:
	friend class UDSItemDefinition;

	UPROPERTY(Replicated)
	TObjectPtr<UDSItemDefinition> Definition;

	UPROPERTY(Replicated)
	FDSItemDataContainer ItemData;

	friend struct FDSItemDataContainer;
	void RouteItemDataChanged(const FGameplayTag& Key, const FInstancedStruct& NewData);

	TMap<FGameplayTag, FItemDataChangedDelegate> DataChangedDelegates;
};


//======================================================================================================================
// UAsyncAction_DSItemDataChanged
//======================================================================================================================

/**
 * @class UAsyncAction_DSItemDataChangedListener
 * @brief An async action that triggers when item data changes.
 */
UCLASS(meta = (ExposedAsyncProxy = AsyncAction), Category="DuchessItems|Item")
class DUCHESSITEMS_API UAsyncAction_DSItemDataChangedListener : public UCancellableAsyncAction
{
	GENERATED_BODY()

public:
	/**
	 * @brief Creates an async action that triggers when item data changes.
	 * @param TargetItem The item to watch for data changes.
	 * @param Key The key of the data to watch for changes.
	 * @param TriggeredByStart If true, the action will trigger immediately if the data already exists.
	 * @return The created async action.
	 */
	UFUNCTION(BlueprintCallable, meta = (BlueprintInternalUseOnly = "true", DisplayName = "Item data changed listener"), Category="DuchessItems|Item")
	static UAsyncAction_DSItemDataChangedListener* CreateDSItemDataChangedListener(UDSItem* TargetItem, const FGameplayTag& Key, bool TriggeredByStart = true);

	DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnItemDataChanged, const FGameplayTag&, Key, const FInstancedStruct&, NewData);

	UPROPERTY(BlueprintAssignable)
	FOnItemDataChanged OnItemDataChanged;

	virtual void Activate() override;
	virtual void Cancel() override;

protected:
	TWeakObjectPtr<UDSItem> TargetItem;
	FGameplayTag Key;
	bool bTriggeredByStart;
	FDelegateHandle DelegateHandle;
};


template <typename T>
bool UDSItem::HasFragmentByClass() const
{
	static_assert(TIsDerivedFrom<T, UDSItemFragment>::IsDerived, "T must be derived from UDSItemFragment");
	return HasFragmentByClass(T::StaticClass());
}

template <typename T>
T* UDSItem::FindFragmentByClass() const
{
	static_assert(TIsDerivedFrom<T, UDSItemFragment>::IsDerived, "T must be derived from UDSItemFragment");
	return static_cast<T*>(FindFragmentByClass(T::StaticClass()));
}

template <typename T>
T UDSItem::GetItemData(const FGameplayTag& Key, const T& DefaultValue) const
{
	FInstancedStruct Data = GetItemData(static_cast<const FGameplayTag&>(Key));

	if (Data.IsValid())
	{
		T Result;
		if (DSGetValueFromInstancedStruct(Data, Result))
		{
			return Result;
		}
	}

	return DefaultValue;
}

template <typename T>
void UDSItem::SetItemData(const FGameplayTag& Key, const T& Data)
{
	//FInstancedStruct BaseData = FInstancedStruct::Make(Data);
	FInstancedStruct BaseData = DSMakeInstancedStruct(Data);
	SetItemData(Key, BaseData);
}
