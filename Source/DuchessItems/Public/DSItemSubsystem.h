#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "DSItemSubsystem.generated.h"

class UDSItemDefinition;
class UDSItem;

UCLASS()
class DUCHESSITEMS_API UDSItemSubsystem : public UWorldSubsystem
{
	GENERATED_BODY()

public:
	// UFUNCTION(BlueprintCallable, Category="DuchessItems")
	// UDSItem* CreateItem(UDSItemDefinition* Definition);
	//
	// UFUNCTION(BlueprintCallable, Category="DuchessItems")
	// bool DestroyInstance(UDSItem* Instance);

private:
	UPROPERTY()
	TArray<TObjectPtr<UDSItem>> Instances;
};
