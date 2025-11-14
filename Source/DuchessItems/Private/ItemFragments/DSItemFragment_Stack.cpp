//
// #include "ItemFragments/DSItemFragment_Stack.h"
//
// #include "Net/UnrealNetwork.h"
// #include "Net/Core/PushModel/PushModel.h"
//
// UDSItemFragment_Stack::UDSItemFragment_Stack()
// {
// 	bIsDynamicFragment = true;
// }
//
// void UDSItemFragment_Stack::SetStackCount(int32 NewStackCount)
// {
// 	NewStackCount = FMath::Clamp(NewStackCount, 0, MaxStackCount);
// 	if (NewStackCount == StackCount)
// 	{
// 		return;
// 	}
// 	
// 	const int32 OldStackCount = StackCount;
// 	StackCount = NewStackCount;
// 	OnRep_StackCount(OldStackCount);
// 	MARK_PROPERTY_DIRTY_FROM_NAME(ThisClass, StackCount, this);
// }
//
// void UDSItemFragment_Stack::SetMaxStackCount(int32 NewMaxStackCount)
// {
// 	NewMaxStackCount = FMath::Max(NewMaxStackCount, 1);
// 	if (NewMaxStackCount == MaxStackCount)
// 	{
// 		return;
// 	}
// 	const int32 OldMaxStackCount = MaxStackCount;
// 	MaxStackCount = NewMaxStackCount;
// 	
// 	if (StackCount > MaxStackCount)
// 	{
// 		SetStackCount(MaxStackCount);
// 	}
// 	
// 	OnRep_MaxStackCount(OldMaxStackCount);
// 	MARK_PROPERTY_DIRTY_FROM_NAME(ThisClass, MaxStackCount, this);
// }
//
// void UDSItemFragment_Stack::OnRep_StackCount(int32 OldStackCount)
// {
// 	OnStackCountChanged.Broadcast(OldStackCount,StackCount);
// }
//
// void UDSItemFragment_Stack::OnRep_MaxStackCount(int32 OldMaxStackCount)
// {
// 	OnMaxStackCountChanged.Broadcast(OldMaxStackCount,MaxStackCount);
// }
//
// void UDSItemFragment_Stack::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
// {
// 	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
// 	FDoRepLifetimeParams Params;
// 	Params.bIsPushBased = true;
// 	DOREPLIFETIME_WITH_PARAMS_FAST(ThisClass, StackCount, Params);
// 	DOREPLIFETIME_WITH_PARAMS_FAST(ThisClass, MaxStackCount, Params);
// }
