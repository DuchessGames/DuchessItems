//
// #pragma once
//
// #include "GameplayTagContainer.h"
// #include "CoreMinimal.h"
// #include "DSItemFragment.h"
// #include "DSGameplayTagStack.h"
// #include "DSItemFragment_TagStacks.generated.h"
//
// struct FDSGameplayTagStackContainer;
// struct FNetDeltaSerializeInfo;
//
// UCLASS()
// class DUCHESSITEMS_API UDSItemFragment_TagStacks : public UDSItemFragment
// {
// 	GENERATED_BODY()
//
// public:
// 	UDSItemFragment_TagStacks();
//
// 	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Common")
// 	TMap<FGameplayTag, int32> InitialStack;
//
// 	UFUNCTION(BlueprintCallable, BlueprintAuthorityOnly, Category="Common")
// 	void AddStack(FGameplayTag Tag, int32 Delta);
//
// 	UFUNCTION(BlueprintCallable, BlueprintAuthorityOnly, Category="Common")
// 	void RemoveStack(FGameplayTag Tag, int32 Delta);
//
// 	UFUNCTION(BlueprintCallable, Category="Common")
// 	int32 GetStackCount(FGameplayTag Tag) const;
//
// 	UFUNCTION(BlueprintCallable, Category="Common")
// 	bool ContainsTag(FGameplayTag Tag) const;
//
// private:
// 	UPROPERTY()
// 	FDSGameplayTagStackContainer StackContainer;
// 	
// };
