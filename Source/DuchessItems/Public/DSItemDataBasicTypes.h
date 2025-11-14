// #pragma once
//
// #include "CoreMinimal.h"
// #include "DSItem.h"
// #include "Kismet/BlueprintFunctionLibrary.h"
// #include "DSItemDataBasicTypes.generated.h"
//
// class UDSItem;
//
//
// USTRUCT(BlueprintType)
// struct FDSItemData_Label : public FDSItemData
// {
// 	GENERATED_BODY()
// 	UPROPERTY(EditDefaultsOnly)
// 	FText Label;
// };
//
// USTRUCT(BlueprintType)
// struct FDSItemData_Icon : public FDSItemData
// {
// 	GENERATED_BODY()
// 	UPROPERTY(EditDefaultsOnly)
// 	FSlateBrush Icon;
// };
//
// USTRUCT(BlueprintType)
// struct FDSItemData_StackCount : public FDSItemData
// {
// 	GENERATED_BODY()
// 	UPROPERTY(EditDefaultsOnly)
// 	int32 StackCount;
// };
//
// USTRUCT(BlueprintType)
// struct FDSItemData_MaxStackCount : public FDSItemData
// {
// 	GENERATED_BODY()
// 	UPROPERTY(EditDefaultsOnly)
// 	int32 MaxStackCount;
// };
//
// #define DEFINE_ITEM_FIELD_GETTER(StructType, FieldType, FieldName, DefaultValue) \
// UFUNCTION(BlueprintCallable, Category="DuchessItems|Item") \
// [[nodiscard]] static bool HasItem##FieldName(UDSItem* Item) \
// { \
// return UDSItemDataFunctionLibrary::HasItemDataValue<StructType>(Item, &StructType::FieldName); \
// } \
// \
// UFUNCTION(BlueprintCallable, Category="DuchessItems|Item") \
// [[nodiscard]] static FieldType GetItem##FieldName(UDSItem* Item) \
// { \
// return UDSItemDataFunctionLibrary::GetItemDataValue<StructType>(Item, &StructType::FieldName, DefaultValue); \
// } 
//
//
// #define DEFINE_ITEM_FIELD_SETTER(StructType, FieldType, FieldName) \
// UFUNCTION(BlueprintCallable, Category="DuchessItems|Item") \
// static void SetItem##FieldName(UDSItem* Item, const FieldType& Value) \
// { \
// UDSItemDataFunctionLibrary::SetItemDataValue<StructType>(Item, &StructType::FieldName, Value); \
// }
//
//
// UCLASS()
// class DUCHESSITEMS_API UDSItemDataFunctionLibrary : public UBlueprintFunctionLibrary
// {
// 	GENERATED_BODY()
// public:
// 	DEFINE_ITEM_FIELD_GETTER(FDSItemData_Label, FText, Label, FText())
// 	DEFINE_ITEM_FIELD_SETTER(FDSItemData_Label, FText, Label)
//
// 	DEFINE_ITEM_FIELD_GETTER(FDSItemData_Icon, FSlateBrush, Icon, FSlateBrush())
// 	DEFINE_ITEM_FIELD_SETTER(FDSItemData_Icon, FSlateBrush, Icon)
//
// 	DEFINE_ITEM_FIELD_GETTER(FDSItemData_StackCount, int32, StackCount, 1)
// 	DEFINE_ITEM_FIELD_SETTER(FDSItemData_StackCount, int32, StackCount)
//
// 	DEFINE_ITEM_FIELD_GETTER(FDSItemData_MaxStackCount, int32, MaxStackCount, 0)
// 	
// 	UFUNCTION(BlueprintCallable, Category="DuchessItems|Item|Stack")
// 	static bool CanAddToStack(UDSItem* Item, int32 Amount)
// 	{
// 		if (!IsValid(Item)) return false;
//
// 		int32 Current = GetItemStackCount(Item);
// 		int32 Max = GetItemMaxStackCount(Item);
// 		return Current + Amount <= Max;
// 	}
//
// 	UFUNCTION(BlueprintCallable, Category="DuchessItems|Item|Stack")
// 	static int32 AddToStack(UDSItem* Item, int32 Amount)
// 	{
// 		if (!IsValid(Item))
// 		{
// 			return 0;
// 		}
//
// 		int32 Current = GetItemStackCount(Item);
// 		int32 Added = Amount;
//
// 		int32 Max = GetItemMaxStackCount(Item);
// 		if (Max > 0)
// 		{
// 			Added = FMath::Min(Amount, Max - Current);
// 		}
//
// 		SetItemStackCount(Item, Current + Added);
// 		return Added; // сколько реально добавилось
// 	}
//
// 	UFUNCTION(BlueprintCallable, Category="DuchessItems|Item|Stack")
// 	static int32 RemoveFromStack(UDSItem* Item, int32 Amount)
// 	{
// 		if (!IsValid(Item))
// 		{
// 			return 0;
// 		}
//
// 		int32 Current = GetItemStackCount(Item);
// 		int32 Removed = FMath::Min(Amount, Current);
//
// 		SetItemStackCount(Item, Current - Removed);
// 		return Removed; // сколько реально убавилось
// 	}
//
// 	UFUNCTION(BlueprintCallable, Category="DuchessItems|Item|Stack")
// 	static bool IsStackFull(UDSItem* Item)
// 	{
// 		if (!IsValid(Item))
// 		{
// 			return false;
// 		}
// 		return GetItemStackCount(Item) >= GetItemMaxStackCount(Item);
// 	}
//
// 	UFUNCTION(BlueprintCallable, Category="DuchessItems|Item|Stack")
// 	static bool IsStackEmpty(UDSItem* Item)
// 	{
// 		if (!IsValid(Item))
// 		{
// 			return true;
// 		}
// 		return GetItemStackCount(Item) <= 0;
// 	}
//
// 	UFUNCTION(BlueprintCallable, Category="DuchessItems|Item|Stack")
// 	static int32 MergeStacks(UDSItem* Source, UDSItem* Target)
// 	{
// 		if (!IsValid(Source) || !IsValid(Target)) return 0;
//
// 		int32 SourceCount = GetItemStackCount(Source);
// 		int32 Added = AddToStack(Target, SourceCount);
// 		RemoveFromStack(Source, Added);
//
// 		return Added; // сколько реально перенеслось
// 	}
//
// 	UFUNCTION(BlueprintCallable, Category="DuchessItems|Item|Stack")
// 	static int32 SplitStack(UDSItem* Source, UDSItem* Target, int32 Amount)
// 	{
// 		if (!IsValid(Source) || !IsValid(Target)) return 0;
//
// 		int32 Removed = RemoveFromStack(Source, Amount);
// 		int32 Added = AddToStack(Target, Removed);
//
// 		// если в Target не всё влезло — вернуть остаток обратно в Source
// 		if (Added < Removed)
// 		{
// 			AddToStack(Source, Removed - Added);
// 		}
//
// 		return Added;
// 	}
//
// 	UFUNCTION(BlueprintCallable, Category="DuchessItems|Item|Stack", meta=(WorldContext="WorldContextObject"))
// 	static UDSItem* TakeOneFromStack(UDSItem* Source)
// 	{
// 		if (!IsValid(Source) || GetItemStackCount(Source) <= 1)
// 		{
// 			return nullptr;
// 		}
//
// 		if (UDSItem* NewItem = Source->CreateCloneItem())
// 		{
// 			SetItemStackCount(NewItem, 1);
// 			RemoveFromStack(Source, 1);
// 			return NewItem;
// 		}
//
// 		return nullptr;
// 	}
//
// 	template <typename TStruct, typename TValue>
// 	static bool HasItemDataValue(UDSItem* Item, TValue TStruct::* Member);
//
// 	template <typename TStruct, typename TValue>
// 	static TValue GetItemDataValue(UDSItem* Item, TValue TStruct::* Member, const TValue& DefaultValue = TValue());
//
// 	template <typename TStruct, typename TValue>
// 	static void SetItemDataValue(UDSItem* Item, TValue TStruct::* Member, const TValue& NewValue);
//
//
// 	// UFUNCTION(BlueprintCallable, Category="DuchessItems|Item")
// 	// [[nodiscard]] static FSlateBrush GetItemIcon(UDSItem* Item);
// 	//
// 	// UFUNCTION(BlueprintCallable, Category="DuchessItems|Item")
// 	// static void SetItemIcon(UDSItem* Item, const FSlateBrush& Icon);
// 	//
// 	//
// 	// UFUNCTION(BlueprintCallable, Category="DuchessItems|Item")
// 	// [[nodiscard]] static int32 GetStackCount(UDSItem* Item);
// 	//
// 	// UFUNCTION(BlueprintCallable, Category="DuchessItems|Item")
// 	// static void SetStackCount(UDSItem* Item, int32 Icon);
// 	//
// 	// UFUNCTION(BlueprintCallable, Category="DuchessItems|Item")
// 	// [[nodiscard]] static int32 GetMaxStackCount(UDSItem* Item);
// };
//
// template <typename TStruct, typename TValue>
// bool UDSItemDataFunctionLibrary::HasItemDataValue(UDSItem* Item, TValue TStruct::* Member)
// {
// 	if (!IsValid(Item))
// 	{
// 		return false;
// 	}
//
// 	return Item->HasItemData<TStruct>();
// }
//
// template <typename TStruct, typename TValue>
// TValue UDSItemDataFunctionLibrary::GetItemDataValue(UDSItem* Item, TValue TStruct::* Member, const TValue& DefaultValue)
// {
// 	if (!IsValid(Item))
// 	{
// 		return DefaultValue;
// 	}
//
// 	return Item->GetItemDataValue(Member, DefaultValue);
// }
//
// template <typename TStruct, typename TValue>
// void UDSItemDataFunctionLibrary::SetItemDataValue(UDSItem* Item, TValue TStruct::* Member, const TValue& NewValue)
// {
// 	if (!IsValid(Item))
// 	{
// 		return;
// 	}
//
// 	return Item->SetItemDataValue(Member, NewValue);
// }
