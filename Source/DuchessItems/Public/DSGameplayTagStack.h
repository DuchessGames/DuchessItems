
#pragma once

#include "GameplayTagContainer.h"
#include "Net/Serialization/FastArraySerializer.h"

#include "DSGameplayTagStack.generated.h"

struct FDSGameplayTagStackContainer;
struct FNetDeltaSerializeInfo;


USTRUCT(BlueprintType)
struct FDSGameplayTagStack : public FFastArraySerializerItem
{
	GENERATED_BODY()

	FDSGameplayTagStack()
	{}

	FDSGameplayTagStack(FGameplayTag InTag, int32 InStackCount)
		: Tag(InTag)
		, StackCount(InStackCount)
	{
	}

private:
	friend FDSGameplayTagStackContainer;

	UPROPERTY()
	FGameplayTag Tag;

	UPROPERTY()
	int32 StackCount = 0;
};


USTRUCT(BlueprintType)
struct FDSGameplayTagStackContainer : public FFastArraySerializer
{
	GENERATED_BODY()

	FDSGameplayTagStackContainer()
	{}

public:
	void SetTagContainer(TMap<FGameplayTag, int32> TagContainer);
	
	void AddStack(FGameplayTag Tag, int32 StackCount);

	void RemoveStack(FGameplayTag Tag, int32 StackCount);

	int32 GetStackCount(FGameplayTag Tag) const
	{
		return TagToCountMap.FindRef(Tag);
	}

	bool ContainsTag(FGameplayTag Tag) const
	{
		return TagToCountMap.Contains(Tag);
	}

	//~FFastArraySerializer contract
	void PreReplicatedRemove(const TArrayView<int32> RemovedIndices, int32 FinalSize);
	void PostReplicatedAdd(const TArrayView<int32> AddedIndices, int32 FinalSize);
	void PostReplicatedChange(const TArrayView<int32> ChangedIndices, int32 FinalSize);
	//~End of FFastArraySerializer contract

	bool NetDeltaSerialize(FNetDeltaSerializeInfo& DeltaParms)
	{
		return FFastArraySerializer::FastArrayDeltaSerialize<FDSGameplayTagStack, FDSGameplayTagStackContainer>(Stacks, DeltaParms, *this);
	}

private:
	UPROPERTY()
	TArray<FDSGameplayTagStack> Stacks;
	
	TMap<FGameplayTag, int32> TagToCountMap;
};

template<>
struct TStructOpsTypeTraits<FDSGameplayTagStackContainer> : public TStructOpsTypeTraitsBase2<FDSGameplayTagStackContainer>
{
	enum
	{
		WithNetDeltaSerializer = true,
	};
};
