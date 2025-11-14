//
// #pragma once
//
// #include "CoreMinimal.h"
// #include "DSItemFragment.h"
// #include "DSItemFragment_Rarity.generated.h"
//
// UENUM(BlueprintType)
// enum class EDSItemRarity : uint8
// {
// 	Poor		UMETA(DisplayName = "Poor"),		// Grey 
// 	Common		UMETA(DisplayName = "Common"),		// White
// 	Uncommon	UMETA(DisplayName = "Uncommon"),	// Green
// 	Rare		UMETA(DisplayName = "Rare"),		// Blue
// 	Epic		UMETA(DisplayName = "Epic"),		// Purple
// 	Legendary   UMETA(DisplayName = "Legendary"),   // Orange
// 	Heirloom	UMETA(DisplayName = "Heirloom"),	// Shiny
// 	MAX
// };
//
// DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnDSItemFragment_RarityChanged, EDSItemRarity, OldRarity, EDSItemRarity, NewRarity);
//
// UCLASS()
// class DUCHESSITEMS_API UDSItemFragment_Rarity : public UDSItemFragment
// {
// 	GENERATED_BODY()
//
// public:
// 	UFUNCTION(BlueprintCallable, Category="DuchessItems|Fragment|Rarity")
// 	[[nodiscard]] EDSItemRarity GetRarity() const { return Rarity; }
//
// 	UFUNCTION(BlueprintCallable, Category="DuchessItems|Fragment|Rarity")
// 	void SetRarity(EDSItemRarity NewRarity);
//
// 	UPROPERTY(BlueprintAssignable, Category="DuchessItems|Fragment|Rarity")
// 	FOnDSItemFragment_RarityChanged OnRarityChanged;
//
// protected:
// 	UPROPERTY(EditAnywhere, ReplicatedUsing="OnRep_Rarity", Category="Rarity")
// 	EDSItemRarity Rarity;
//
// 	UFUNCTION()
// 	void OnRep_Rarity(EDSItemRarity OldRarity);
//
// protected:
// 	virtual void AddItemDefinitionAssetData(FAssetRegistryTagsContext Context) const override;
// };
