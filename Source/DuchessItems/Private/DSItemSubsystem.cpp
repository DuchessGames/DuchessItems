
#include "DSItemSubsystem.h"

#include "DSItemDefinition.h"
#include "DSItemFragment.h"
#include "DSItem.h"

// UDSItem* UDSItemSubsystem::CreateItem(UDSItemDefinition* Definition)
// {
// 	UDSItem* NewInstance = NewObject<UDSItem>(this);
//
// 	if (!IsValid(NewInstance))
// 	{
// 		return nullptr;
// 	}
// 	
// 	NewInstance->Definition = Definition;
//
// 	for (UDSItemFragment* Fragment : Definition->Fragments)
// 	{
// 		if (!IsValid(Fragment))
// 		{
// 			continue;
// 		}
//
// 		if (!Fragment->InStaticFragment())
// 		{
// 			UDSItemFragment* NewFragment = DuplicateObject<UDSItemFragment>(Fragment, NewInstance);
// 			check(IsValid(NewFragment));
// 			NewFragment->Instance = NewInstance;
// 			NewInstance->InstancedFragments.Add(NewFragment);
// 		//	NewFragment->OnCreateInstance(NewInstance);
// 		}
// 		else
// 		{
// 		//	Fragment->OnCreateInstance(NewInstance);
// 		}
// 	}
//
// 	Items.Add(NewInstance);
//
// 	return NewInstance;
// }
//
// bool UDSItemSubsystem::DestroyInstance(UDSItem* Instance)
// {
// 	Items.Remove(Instance);
// 	return false;
// }
