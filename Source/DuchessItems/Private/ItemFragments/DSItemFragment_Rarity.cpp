//
// #include "ItemFragments/DSItemFragment_Rarity.h"
//
// #include "Net/UnrealNetwork.h"
// #include "Net/Core/PushModel/PushModel.h"
// #include "UObject/AssetRegistryTagsContext.h"
//
// void UDSItemFragment_Rarity::GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const
// {
// 	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
// 	FDoRepLifetimeParams Params;
// 	Params.bIsPushBased = true;
// 	DOREPLIFETIME_WITH_PARAMS_FAST(ThisClass, Rarity, Params);
// }
//
// void UDSItemFragment_Rarity::SetRarity(EDSItemRarity NewRarity)
// {
// 	if (NewRarity == Rarity)
// 	{
// 		return;
// 	}
// 	const EDSItemRarity OldRarity = Rarity;
// 	Rarity = NewRarity;
// 	OnRep_Rarity(OldRarity);
// 	MARK_PROPERTY_DIRTY_FROM_NAME(ThisClass, Rarity, this);
// }
//
// void UDSItemFragment_Rarity::OnRep_Rarity(EDSItemRarity OldRarity)
// {
// 	OnRarityChanged.Broadcast(OldRarity, Rarity);
// }
//
// void UDSItemFragment_Rarity::AddItemDefinitionAssetData(FAssetRegistryTagsContext Context) const
// {
// 	FString EnumString = StaticEnum<EDSItemRarity>()->GetDisplayNameTextByValue((int64)Rarity).ToString();
// 	Context.AddTag(FAssetRegistryTag(FName("ItemRarity"), EnumString, UObject::FAssetRegistryTag::TT_Alphabetical));
// }
