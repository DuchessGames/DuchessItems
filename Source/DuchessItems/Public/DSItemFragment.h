#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "DSItemFragment.generated.h"

class UDSItemDefinition;
class UDSItem;

UCLASS(Abstract, DefaultToInstanced, EditInlineNew, CollapseCategories, Within=DSItemDefinition, NotBlueprintable)
class DUCHESSITEMS_API UDSItemFragment : public UObject
{
	GENERATED_BODY()

public:
	UDSItemFragment();

	UFUNCTION(BlueprintCallable, Category="DuchessItems|Fragment")
	[[nodiscard]] UDSItemDefinition* GetDefinition() const { return Definition.Get(); }

protected:
	friend class UDSItemDefinition;

	UFUNCTION(BlueprintNativeEvent, Category="DuchessItems|Fragment")
	void InitFragment();

	UFUNCTION(BlueprintNativeEvent, Category="DuchessItems|Fragment")
	void InitNewItem(UDSItem* Item);

	virtual void AddItemDefinitionAssetData(FAssetRegistryTagsContext Context) const;

#if WITH_EDITORONLY_DATA
	UPROPERTY(VisibleDefaultsOnly, Transient, Category=AlwaysHidden, Meta=(EditCondition=False, EditConditionHides))
	FString EditorFriendlyName;
#endif

private:
	TWeakObjectPtr<UDSItemDefinition> Definition;
};
