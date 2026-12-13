// Здесь таблица с эффектами экипировки персонажа
void CT_UpdateEquipTable(ref chr)
{
	DeleteAttribute(chr, "ct."+CT_EQUIP);

	aref table = CT_GetTable(chr, CT_EQUIP);
	if ("equip" in chr) ApplyEquipModifiers(chr, &table, &chr.equip);
	if ("equip_item" in chr) ApplyEquipModifiers(chr, &table, &chr.equip_item);

	aref staticTable = CT_GetTable(chr, CT_STATIC);
	CT_MergeTables(&table, &staticTable); // подливаем статические модификаторы
	RunTableCallbacks(chr, CT_EQUIP, &table, nullptr);

	if (IsMainCharacter(chr))
	{
		float nationPowerBonus = GetTotalNationSquadronPowerBonus(chr);
		if (nationPowerBonus > 0.0) IncreaseModifierFromSourceDirect(&table, M_SQUADRON_POWER, nationPowerBonus, "NationReputation");
	}

	float loyalityBonus = GetCharacterLoyalityBonus(chr);
	if (loyalityBonus > 0.0)
	{
		SetModifierFromSourceDirect(&table, M_MTP_HP_MAX, loyalityBonus, "OfficerLoyality");
		SetModifierFromSourceDirect(&table, M_MTP_ENERGY_MAX, loyalityBonus, "OfficerLoyality");
	}

	if ("payment" !in chr) return;
	if (HasPerk(pchar, "ControlFreak"))
	{
		IncreaseModifierFromSourceDirect(&table, M_MTP_HP_MAX, PERK_VALUE_CONTROL_FREAK, "Perk_ControlFreak");
		IncreaseModifierFromSourceDirect(&table, M_MTP_ENERGY_MAX, PERK_VALUE_CONTROL_FREAK, "Perk_ControlFreak");
		IncreaseModifierFromSourceDirect(&table, M_EXP_RATE, PERK_VALUE2_CONTROL_FREAK, "Perk_ControlFreak");
	}
}

void ApplyEquipModifiers(ref chr, ref table, ref equipment)
{
	aref item;

	for (int i = 0; i < GetAttributesNum(equipment); i++)
	{
		string itemID = GetAttributeValue(GetAttributeN(equipment, i));
		if (itemID == "") continue;
		if (Items_FindItem(itemID, &item) < 0)
		{
			trace("ApplyEquipModifiers warning - can't find " + itemID + " item");
			continue;
		}
		string itemType = GetAttributeOrDefault(item, "groupId", "rest");
		ApplyItemModifiers(chr, &table, &item, itemType);
		ApplyItemDescriptors(chr, &table, &item, itemType);
	}
}

void ApplyItemDescriptors(ref chr, ref table, ref item, string itemType)
{
	if (!CheckAttribute(item, "descriptors")) return;
	aref descriptors, descriptor;
	makearef(descriptors, item.descriptors);
	for (int i = 0; i < GetAttributesNum(descriptors); i++)
	{
		descriptor = GetAttributeN(descriptors, i);
		string descriptorId = GetAttributeName(descriptor);
		table.descriptors.(descriptorId) = GetAttributeInt(table, "descriptors." + descriptorId) + 1;
		if (CheckAttribute(descriptor, "universal")) table.descriptors.(descriptorId).(itemType) = true;
	}
}

void ApplyItemModifiers(ref chr, ref table, ref item, string itemType)
{
	if (!CheckAttribute(item, "modifiers")) return;

	aref modifiers, modifier;
	makearef(modifiers, item.modifiers);
	for (int i = 0; i < GetAttributesNum(modifiers); i++)
	{
		modifier = GetAttributeN(modifiers, i);
		string modifierName = GetAttributeName(modifier);

		if (modifierName == "callbacks") MergeCallbacks(&table, &modifier);
		else if (modifierName == "has") MergeFlags(&table, &modifier);
		else if (modifierName[ .. 4] == "mul_") MergeModifierMul(&table, &modifier, modifierName, itemType);
		else MergeModifier(&table, &modifier, modifierName, itemType);
	}
}

float GetEquipModifierFloat(ref chr, string modifierName, float defaultValue = 0.0)
{
	return chr.ct.(kstring(CT_EQUIP)).(modifierName)$float(defaultValue);
}