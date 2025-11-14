
#include "DSItemTags.h"

namespace DSItemTags
{
	// @formatter:off
	/** Item types **/
	/* Entities */
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(ItemType_Entity,					"ItemType.Entity",			"Root tag for item entities");
	/*	*/UE_DEFINE_GAMEPLAY_TAG_COMMENT(ItemType_Entity_Enemy,		"ItemType.Entity.Enemy",	"Entity that represents an enemy");
	/*	*/UE_DEFINE_GAMEPLAY_TAG_COMMENT(ItemType_Entity_Pickup,	"ItemType.Entity.Pickup",	"Entity that represents a pickup");

	/** Item data types **/
	/* UI */
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(ItemDataType_UI,								"ItemDataType.UI",					"Root tag for UI-related item data");
	/*	*/UE_DEFINE_GAMEPLAY_TAG_COMMENT(ItemDataType_UI_Label,					"ItemDataType.UI.Label",			"Text label representation of item data");
	/*	*/UE_DEFINE_GAMEPLAY_TAG_COMMENT(ItemDataType_UI_ToolTip,				"ItemDataType.UI.ToolTip",			"Text toolTip representation of item data");
	/*	*/UE_DEFINE_GAMEPLAY_TAG_COMMENT(ItemDataType_UI_Icon,					"ItemDataType.UI.Icon",				"Icon representation of item data");
	/*		*/UE_DEFINE_GAMEPLAY_TAG_COMMENT(ItemDataType_UI_Icon_Brush,		"ItemDataType.UI.Icon.Brush",		"Icon represented as Slate brush");
	/*		*/UE_DEFINE_GAMEPLAY_TAG_COMMENT(ItemDataType_UI_Icon_SoftObject,	"ItemDataType.UI.Icon.SoftObject",	"Icon represented as soft object reference");
	/*	*/UE_DEFINE_GAMEPLAY_TAG_COMMENT(ItemDataType_UI_Rarity,				"ItemDataType.UI.Rarity",			"Rarity information for UI");
	// @formatter:on
}
