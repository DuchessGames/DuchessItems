//
// #pragma once
//
// #include "CoreMinimal.h"
// #include "DSItemFragment.h"
// #include "DSItemFragment_Stack.generated.h"
//
// DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnDSItemFragment_StackCountChanged, int32, OldStackCount, int32, NewStackCount);
//
// UCLASS()
// class DUCHESSITEMS_API UDSItemFragment_Stack : public UDSItemFragment
// {
// 	GENERATED_BODY()
//
// public:
// 	UDSItemFragment_Stack();
// 	UFUNCTION(BlueprintCallable, Category="DuchessItems|Fragment|Stack")
// 	[[nodiscard]] int32 GetStackCount() const { return StackCount; }
//
// 	UFUNCTION(BlueprintCallable, Category="DuchessItems|Fragment|Stack")
// 	void SetStackCount(int32 NewStackCount);
// 	
// 	UFUNCTION(BlueprintCallable, Category="DuchessItems|Fragment|Stack")
// 	void AddStackCount(int32 Delta) { SetStackCount(StackCount + Delta); };
//
// 	UFUNCTION(BlueprintCallable, Category="DuchessItems|Fragment|Stack")
// 	void RemoveStackCount(int32 Delta) { SetStackCount(StackCount - Delta); };
//
// 	UPROPERTY(BlueprintAssignable, Category="DuchessItems|Fragment|Stack")
// 	FOnDSItemFragment_StackCountChanged OnStackCountChanged;
//
// 	
// 	UFUNCTION(BlueprintCallable, Category="DuchessItems|Fragment|Stack")
// 	[[nodiscard]] int32 GetMaxStackCount() const { return MaxStackCount; }
//
// 	UFUNCTION(BlueprintCallable, Category="DuchessItems|Fragment|Stack")
// 	void SetMaxStackCount(int32 NewMaxStackCount);
// 	
// 	UPROPERTY(BlueprintAssignable, Category="DuchessItems|Fragment|Stack")
// 	FOnDSItemFragment_StackCountChanged OnMaxStackCountChanged;
//
// protected:
//
// 	UPROPERTY(EditAnywhere, ReplicatedUsing="OnRep_StackCount", Category="Stack")
// 	int32 StackCount = 1;
//
// 	UFUNCTION()
// 	void OnRep_StackCount(int32 OldStackCount);
//
// 	UPROPERTY(EditAnywhere, ReplicatedUsing="OnRep_MaxStackCount", Category="Stack")
// 	int32 MaxStackCount = 1;
// 	
// 	UFUNCTION()
// 	void OnRep_MaxStackCount(int32 OldMaxStackCount);
//
// };
