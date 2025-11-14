
#include "DSItemDataBasicTypes.h"

#include "DSItem.h"

// FText UDSItemDataFunctionLibrary::GetItemLabel(UDSItem* Item)
// {
// 	if (!IsValid(Item))
// 	{
// 		return FText::FromString("None");
// 	}
//
// 	TInstancedStruct<FDSItemData_Label> PositionData = Item->GetItemData<FDSItemData_Label>();
// 	
// 	if (PositionData.IsValid())
// 	{
// 		return PositionData.Get<FDSItemData_Label>().Label;
// 	}
// 	
// 	return FText::FromString("None");
// }
//
// void UDSItemDataFunctionLibrary::SetItemLabel(UDSItem* Item, const FText& Label)
// {
// 	if (!IsValid(Item))
// 	{
// 		return;
// 	}
// 	
// 	TInstancedStruct<FDSItemData_Label> PositionData = TInstancedStruct<FDSItemData_Label>::Make(Label);
// 	
// 	Item->SetItemData(PositionData);
// }
//
// FSlateBrush UDSItemDataFunctionLibrary::GetItemIcon(UDSItem* Item)
// {
// 	if (!IsValid(Item))
// 	{
// 		return FSlateBrush();
// 	}
//
// 	TInstancedStruct<FDSItemData_Icon> PositionData = Item->GetItemData<FDSItemData_Icon>();
// 	
// 	if (PositionData.IsValid())
// 	{
// 		return PositionData.Get<FDSItemData_Icon>().Icon;
// 	}
// 	
// 	return FSlateBrush();
// }
//
// void UDSItemDataFunctionLibrary::SetItemIcon(UDSItem* Item, const FSlateBrush& Icon)
// {
// 	if (!IsValid(Item))
// 	{
// 		return;
// 	}
// 	
// 	TInstancedStruct<FDSItemData_Icon> PositionData = TInstancedStruct<FDSItemData_Icon>::Make(Icon);
// 	
// 	Item->SetItemData(PositionData);
// }
//
// int32 UDSItemDataFunctionLibrary::GetStackCount(UDSItem* Item)
// {
// 	if (!IsValid(Item))
// 	{
// 		return FSlateBrush();
// 	}
//
// 	TInstancedStruct<FDSItemData_Icon> PositionData = Item->GetItemData<FDSItemData_Icon>();
// 	
// 	if (PositionData.IsValid())
// 	{
// 		return PositionData.Get<FDSItemData_Icon>().Icon;
// 	}
// 	
// 	return FSlateBrush();
// }
//
// void UDSItemDataFunctionLibrary::SetStackCount(UDSItem* Item, int32 Icon)
// {
// 	
// }
//
// int32 UDSItemDataFunctionLibrary::GetMaxStackCount(UDSItem* Item)
// {
// 	
// }
//

