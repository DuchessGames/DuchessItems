#include "DSItemFragment.h"
#include "DSItemDefinition.h"
#include "Iris/ReplicationSystem/ReplicationFragmentUtil.h"
#include "UObject/AssetRegistryTagsContext.h"

UDSItemFragment::UDSItemFragment()
{
#if WITH_EDITORONLY_DATA
	EditorFriendlyName = FName::NameToDisplayString(GetNameSafe(GetClass()), false);
	EditorFriendlyName.ReplaceInline(TEXT("DSItem Fragment"), TEXT(""));
#endif	
}

void UDSItemFragment::InitNewItem_Implementation(UDSItem* Item)
{
	
}

void UDSItemFragment::AddItemDefinitionAssetData(FAssetRegistryTagsContext Context) const
{
	// Context.AddTag(FAssetRegistryTag(FName("Name"), FString("String"),
	//                                  UObject::FAssetRegistryTag::TT_Alphabetical));
}

void UDSItemFragment::InitFragment_Implementation()
{
}

