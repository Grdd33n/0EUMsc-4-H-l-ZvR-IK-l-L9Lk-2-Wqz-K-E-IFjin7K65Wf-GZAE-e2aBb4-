// Здесь коллбэки предметов, вызываемые через RunTableCallbacks
// Все они имеют единую сигнатуру и работают с модификаторами

void Perk_Muscles(ref chr, ref table, ref function, ref context, string funcName)
{
	if (!HasHeavyWeapon(chr)) return;

	SetModifierFromSourceDirect(table, BLADE_ITEM_TYPE + "_" + M_ACTION_SPEED, PERK_VALUE2_MUSCLES, funcName);
	SetModifierFromSourceDirect(table, M_LOWER_ENERGY_COST, PERK_VALUE_MUSCLES, funcName);
}

void Perk_PerfectBalance(ref chr, ref table, ref function, ref context, string funcName)
{
	int weaponType = GetAttributeInt(table, HAS + M_WEAPON_TYPE);
	if (weaponType != WEAPON_MEDIUM) return;

	SetModifierFromSourceDirect(table, M_REDUCE_DAMAGE, PERK_VALUE_PERFECT_BALANCE, funcName);
}

void Perk_Heartbreaker(ref chr, ref table, ref function, ref context, string funcName)
{
	int curve = GetAttributeInt(table, HAS + M_WEAPON_CURVATURE);
	if (curve != WEAPON_STRAIGHT) return;

	SetModifierFromSourceDirect(table, FORCE_STRIKE + "_" + M_DAMAGE, PERK_VALUE_HEARTBREAKER, funcName);
	SetModifierFromSourceDirect(table, FORCE_STRIKE + "_" + M_ACTION_SPEED, PERK_VALUE2_HEARTBREAKER, funcName);
}

void Perk_BladeDancer(ref chr, ref table, ref function, ref context, string funcName)
{
	if (GetAttributeInt(table, HAS + M_WEAPON_CURVATURE) != WEAPON_CURVE) return;

	SetModifierFromSourceDirect(table, ROUND_STRIKE + "_" + M_DAMAGE, PERK_VALUE_BLADE_DANCER, funcName);
}


void Perk_OttomanGrip(ref chr, ref table, ref function, ref context, string funcName)
{
	if (GetAttributeInt(table, HAS + M_WEAPON_CURVATURE) != WEAPON_CURVE) return;

	SetModifierFromSourceDirect(table, BLADE_ITEM_TYPE + "_" + M_DAMAGE, PERK_VALUE_OTTOMAN_GRIP, funcName);
}

void Perk_Puncher(ref chr, ref table, ref function, ref context, string funcName)
{
	if (GetAttributeInt(table, HAS + M_WEAPON_CURVATURE) != WEAPON_STRAIGHT) return;

	SetModifierFromSourceDirect(table, BLADE_ITEM_TYPE + "_" + M_DAMAGE, PERK_VALUE_PUNCHER, funcName);
}

void Perk_Dragoon(ref chr, ref table, ref function, ref context, string funcName)
{
	if (GetAttributeInt(table, HAS + M_WEAPON_TYPE) != WEAPON_MEDIUM) return;

	SetModifierFromSourceDirect(table, BLADE_ITEM_TYPE + "_" + M_DAMAGE, PERK_VALUE_DRAGOON, funcName);
}

void Perk_Virtuosity(ref chr, ref table, ref function, ref context, string funcName)
{
	if (GetAttributeInt(table, HAS + M_WEAPON_TYPE) != WEAPON_LIGHT) return;

	SetModifierFromSourceDirect(table, BLADE_ITEM_TYPE + "_" + M_DAMAGE, PERK_VALUE_VIRTUOSITY, funcName);
}

void Perk_Inertia(ref chr, ref table, ref function, ref context, string funcName)
{
	if (GetAttributeInt(table, HAS + M_WEAPON_TYPE) != WEAPON_HEAVY) return;

	SetModifierFromSourceDirect(table, BLADE_ITEM_TYPE + "_" + M_DAMAGE, PERK_VALUE_INERTIA, funcName);
}

void Perk_MeatGrinder(ref chr, ref table, ref function, ref context, string funcName)
{
	if (GetAttributeInt(table, HAS + M_WEAPON_LENGTH) != WEAPON_SHORT) return;

	SetModifierFromSourceDirect(table, BLADE_ITEM_TYPE + "_" + M_DAMAGE, PERK_VALUE_MEAT_GRINDER, funcName);
}

void Perk_Reach(ref chr, ref table, ref function, ref context, string funcName)
{
	if (GetAttributeInt(table, HAS + M_WEAPON_LENGTH) != WEAPON_LONG) return;

	SetModifierFromSourceDirect(table, BLADE_ITEM_TYPE + "_" + M_DAMAGE, PERK_VALUE_REACH, funcName);
}

void Perk_Stabbing(ref chr, ref table, ref function, ref context, string funcName)
{
	if (GetAttributeInt(table, HAS + M_WEAPON_LENGTH) != WEAPON_SHORT) return;

	SetModifierFromSourceDirect(table, BLADE_ITEM_TYPE + "_" + M_DAMAGE, PERK_VALUE_STABBING, funcName);
}

void Perk_NeckStrike(ref chr, ref table, ref function, ref context, string funcName)
{
	if (GetAttributeInt(table, HAS + M_WEAPON_LENGTH) != WEAPON_LONG) return;

	SetModifierFromSourceDirect(table, BLADE_ITEM_TYPE + "_" + M_DAMAGE, PERK_VALUE_NECK_STRIKE, funcName);
}

void Perk_Conquest(ref chr, ref table, ref function, ref context, string funcName)
{
	int length = GetAttributeInt(table, HAS + M_WEAPON_LENGTH);
	if (length != WEAPON_LONG) return;

	SetModifierFromSourceDirect(table, FAST_STRIKE  + "_" + M_DAMAGE, PERK_VALUE_CONQUEST, funcName);
	SetModifierFromSourceDirect(table, BREAK_STRIKE + "_" + M_DAMAGE, PERK_VALUE_CONQUEST, funcName);
}

void Perk_SabreHurricane(ref chr, ref table, ref function, ref context, string funcName)
{
	int curve = GetAttributeInt(table, HAS + M_WEAPON_CURVATURE);
	int type = GetAttributeInt(table, HAS + M_WEAPON_TYPE);
	float damageBonus = 0.0;
	if (type == WEAPON_MEDIUM) damageBonus += PERK_VALUE_SABRE_HURRICANE;
	if (curve == WEAPON_CURVE) damageBonus += PERK_VALUE3_SABRE_HURRICANE;

	SetModifierFromSourceDirect(table, FAST_STRIKE  + "_" + M_DAMAGE, damageBonus, funcName);
	SetModifierFromSourceDirect(table, FORCE_STRIKE + "_" + M_DAMAGE, damageBonus, funcName);
	SetModifierFromSourceDirect(table, FAST_STRIKE  + "_" + M_STRIKE_ANGLE, PERK_VALUE2_SABRE_HURRICANE, funcName);
	SetModifierFromSourceDirect(table, FORCE_STRIKE + "_" + M_STRIKE_ANGLE, PERK_VALUE2_SABRE_HURRICANE, funcName);
}

void Perk_PalaceGuard(ref chr, ref table, ref function, ref context, string funcName)
{
	int curve = GetAttributeInt(table, HAS + M_WEAPON_CURVATURE);
	int type = GetAttributeInt(table, HAS + M_WEAPON_TYPE);
	float damageBonus = 0.0;
	if (type == WEAPON_HEAVY) damageBonus += PERK_VALUE_PALACE_GUARD;
	if (curve == WEAPON_CURVE) damageBonus += PERK_VALUE2_PALACE_GUARD;
	if (damageBonus == 0.0) return;

	SetModifierFromSourceDirect(table, FAST_STRIKE  + "_" + M_DAMAGE, damageBonus, funcName);
	SetModifierFromSourceDirect(table, FORCE_STRIKE + "_" + M_DAMAGE, damageBonus, funcName);
	SetModifierFromSourceDirect(table, BREAK_STRIKE + "_" + M_DAMAGE, damageBonus, funcName);
	SetModifierFromSourceDirect(table, ROUND_STRIKE + "_" + M_DAMAGE, damageBonus, funcName);
}

void Perk_Bayonet(ref chr, ref table, ref function, ref context, string funcName)
{
	float value = PERK_VALUE_BAYONET;
	if (HasDescriptor(table, "Bayonet")) value += PERK_VALUE2_BAYONET;

	SetModifierFromSourceDirect(table, MUSKET_ITEM_TYPE + "_" + FAST_STRIKE  + "_" + M_DAMAGE, value, funcName);
	SetModifierFromSourceDirect(table, MUSKET_ITEM_TYPE + "_" + FORCE_STRIKE + "_" + M_DAMAGE, value, funcName);
	SetModifierFromSourceDirect(table, MUSKET_ITEM_TYPE + "_" + ROUND_STRIKE + "_" + M_DAMAGE, value, funcName);
	SetModifierFromSourceDirect(table, MUSKET_ITEM_TYPE + "_" + BREAK_STRIKE + "_" + M_DAMAGE, value, funcName);
}

void Perk_DarkHorse(ref chr, ref table, ref function, ref context, string funcName)
{
	int amuletsCount = GetAttributeInt(table, "descriptors." + M_AMULET_TYPE + "_" + AMULET_COMMON);
	float value = PERK_VALUE_DARK_HORSE * amuletsCount;

	SetModifierFromSourceDirect(table, M_MTP_HP_MAX, value, funcName);
	SetModifierFromSourceDirect(table, M_MTP_ENERGY_MAX, value, funcName);
	SetModifierFromSourceDirect(table, M_STAGGER_SPEED, func_fmin(PERK_VALUE3_DARK_HORSE, PERK_VALUE2_DARK_HORSE * amuletsCount), funcName);
}

void Perk_HardHitter(ref chr, ref table, ref function, ref context, string funcName)
{
	if (GetAttributeInt(table, HAS + M_WEAPON_TYPE) != WEAPON_HEAVY) return;

	SetModifierFromSourceDirect(table, BREAK_STRIKE + "_" + M_DAMAGE, PERK_VALUE_HARD_HITTER, funcName);
}

void Perk_Flanking(ref chr, ref table, ref function, ref context, string funcName)
{
	if (GetAttributeInt(table, HAS + M_WEAPON_CURVATURE) != WEAPON_CURVE) return;

	SetModifierFromSourceDirect(table, BLADE_ITEM_TYPE + "_" + M_ACTION_SPEED, PERK_VALUE_FLANKING, funcName);
}

void Perk_CunningStrike(ref chr, ref table, ref function, ref context, string funcName)
{
	if (GetAttributeInt(table, HAS + M_WEAPON_TYPE) != WEAPON_LIGHT) return;

	SetModifierFromSourceDirect(table, BLADE_ITEM_TYPE + "_" + M_CRIT_CHANCE, PERK_VALUE_CUNNING_STRIKE, funcName);
}


void Perk_TannedLeather(ref chr, ref table, ref function, ref context, string funcName)
{
	if (!HasPerk(chr, "TannedLeather")) return;
	if (GetAttributeIntOrDefault(table, HAS + M_ARMOR_TYPE, -1) != ARMOR_LIGHT) return;

	float allDefence = GetAttributeFloat(table, M_REDUCE_DAMAGE);
	float armorDefence = GetAttributeFloat(table, M_REDUCE_DAMAGE + ".cirass");
	SetModifierFromSourceDirect(table, M_REDUCE_DAMAGE, armorDefence * PERK_VALUE_TANNED_LEATHER, funcName);
}

void Perk_TieFit(ref chr, ref table, ref function, ref context, string funcName)
{
	if (!HasPerk(chr, "TieFit")) return;
	if (!IsMainCharacter(chr)) return;

	int fancyQty = table.descriptors.Fancy$int(0);
	int unremarkableQty = table.descriptors.Unremarkable$int(0);
	SetModifierFromSourceDirect(table, M_MTP_HP_MAX, fancyQty * PERK_VALUE3_TIE_FIT, funcName);
	SetModifierFromSourceDirect(table, M_MTP_ENERGY_MAX, unremarkableQty * PERK_VALUE3_TIE_FIT, funcName);
	SetModifierFromSourceDirect(table, SKILL_TYPE + SKILL_LEADERSHIP, fancyQty * PERK_VALUE_TIE_FIT, funcName);
	SetModifierFromSourceDirect(table, SKILL_TYPE + SKILL_SNEAK, unremarkableQty * PERK_VALUE_TIE_FIT, funcName);
}

void Perk_Gossip(ref chr, ref table, ref function, ref context, string funcName)
{
	if (!HasPerk(chr, "Gossip")) return;
	if (!IsCompanion(chr)) return;

	aref ptable = CT_GetTable(pchar, CT_EQUIP);
	SetModifierFromSourceDirect(&ptable, M_SQUADRON_POWER, PERK_VALUE_GOSSIP, funcName + "$" + GetFullName(chr));
}


void Perk_Practice(ref chr, ref table, ref function, ref context, string funcName)
{
	int alchemyCount = table.descriptors.Alchemy$int(0);

	for (int i=1; i <= SKILL_QTY; i++)
	{
		string skillName = GetSkillNameByIdx(i);
		SetModifierFromSourceDirect(table, SKILL_TYPE + skillName, alchemyCount * PERK_VALUE_PRACTICE, funcName);
	}
}

void Perk_Collection(ref chr, ref table, ref function, ref context, string funcName)
{
	if (IsMainCharacter(chr)) return;
	int exoticCount = GetAttributeInt(table, "descriptors.Exotic");
	float value = exoticCount * PERK_VALUE2_COLLECTION;

	SetModifierFromSourceDirect(table, FAST_STRIKE  + "_" + M_DAMAGE, value, funcName);
	SetModifierFromSourceDirect(table, FORCE_STRIKE + "_" + M_DAMAGE, value, funcName);
	SetModifierFromSourceDirect(table, ROUND_STRIKE + "_" + M_DAMAGE, value, funcName);
	SetModifierFromSourceDirect(table, BREAK_STRIKE + "_" + M_DAMAGE, value, funcName);
	SetModifierFromSourceDirect(table, SHOT_STRIKE  + "_" + M_DAMAGE, value, funcName);
}

void Perk_Mule(ref chr, ref table, ref function, ref context, string funcName)
{
	switch (GetAttributeInt(table, HAS + M_WEAPON_TYPE))
	{
		case WEAPON_HEAVY:
			SetModifierFromSourceDirect(table, BLADE_ITEM_TYPE + "_" + M_ACTION_SPEED, PERK_VALUE2_MULE * -WEAPON_HEAVY_ATTACK_SPEED_MTP, funcName);
		break;
		case WEAPON_MEDIUM:
			SetModifierFromSourceDirect(table, BLADE_ITEM_TYPE + "_" + M_ACTION_SPEED, PERK_VALUE2_MULE * -WEAPON_MEDIUM_ATTACK_SPEED_MTP, funcName);
		break;
	}

	switch (GetAttributeInt(table, HAS + M_ARMOR_TYPE))
	{
		case ARMOR_HEAVY:
			SetModifierFromSourceDirect(table, M_MOVE_SPEED, PERK_VALUE2_MULE * -ARMOR_HEAVY_MOVE_SPEED_MTP, funcName);
		break;
		case ARMOR_MEDIUM:
			SetModifierFromSourceDirect(table, M_MOVE_SPEED, PERK_VALUE2_MULE * -ARMOR_MEDIUM_MOVE_SPEED_MTP, funcName);
		break;
	}
}
void Perk_TieFitAlternate(ref chr, ref table, ref function, ref context, string funcName)
{
	if (IsMainCharacter(chr)) return;

	float weaponSpeedBonus = 0.0;
	float armorSpeedBonus = 0.0;
	switch (GetAttributeInt(table, HAS + M_WEAPON_TYPE))
	{
		case WEAPON_MEDIUM: weaponSpeedBonus = -WEAPON_MEDIUM_ATTACK_SPEED_MTP * PERK_VALUE2_TIE_FIT; break;
		case WEAPON_HEAVY:  weaponSpeedBonus = -WEAPON_HEAVY_ATTACK_SPEED_MTP  * PERK_VALUE2_TIE_FIT; break;
	}

	switch (GetAttributeInt(table, HAS + M_ARMOR_TYPE))
	{
		case ARMOR_MEDIUM: armorSpeedBonus = -ARMOR_MEDIUM_MOVE_SPEED_MTP * PERK_VALUE2_TIE_FIT; break;
		case ARMOR_HEAVY:  armorSpeedBonus = -ARMOR_HEAVY_MOVE_SPEED_MTP  * PERK_VALUE2_TIE_FIT; break;
	}

	if (weaponSpeedBonus > 0.0) SetModifierFromSourceDirect(table, BLADE_ITEM_TYPE + "_" + M_ACTION_SPEED, weaponSpeedBonus, "Perk_TieFit");
	if (armorSpeedBonus > 0.0)  SetModifierFromSourceDirect(table, M_MOVE_SPEED, armorSpeedBonus, "Perk_TieFit");
}

void Perk_Karoliner(ref chr, ref table, ref function, ref context, string funcName)
{
	int skillValue = GetSkillAfterPenalty(chr, SKILL_PISTOL);
	SetModifierFromSourceDirect(table, GUN_ITEM_TYPE + "_" + M_CRIT_DAMAGE, PERK_VALUE_KAROLINER * int(skillValue/PERK_VALUE2_KAROLINER), "Perk_Karoliner");
	SetModifierFromSourceDirect(table, MUSKET_ITEM_TYPE + "_" + M_CRIT_DAMAGE, PERK_VALUE_KAROLINER * int(skillValue/PERK_VALUE2_KAROLINER), "Perk_Karoliner");

	SetModifierFromSourceDirect(table, M_HEADSHOT_DAMAGE, PERK_VALUE_KAROLINER * int(skillValue/PERK_VALUE3_KAROLINER), "Perk_Karoliner");

	float critChanceValue = PERK_VALUE_KAROLINER * int(skillValue/PERK_VALUE4_KAROLINER);
	SetModifierFromSourceDirect(table, GUN_ITEM_TYPE + "_" + M_CRIT_CHANCE, critChanceValue, "Perk_Karoliner");
	SetModifierFromSourceDirect(table, MUSKET_ITEM_TYPE + "_" + M_CRIT_CHANCE, critChanceValue, "Perk_Karoliner");
}

void Perk_SwordArt(ref chr, ref table, ref function, ref context, string funcName)
{
	int skillValue = GetSkillAfterPenalty(chr, SKILL_FENCING);
	skillValue += GetSkillAfterPenalty(chr, SKILL_F_HEAVY);
	skillValue += GetSkillAfterPenalty(chr, SKILL_F_LIGHT);
	SetModifierFromSourceDirect(table, BLADE_ITEM_TYPE + "_" + M_DAMAGE_BASE, PERK_VALUE_SWORD_ART * int(skillValue/PERK_VALUE2_SWORD_ART), "Perk_SwordArt");
}

void Perk_DoubleBottom(ref chr, ref table, ref function, ref context, string funcName)
{
	SetModifierFromSourceDirect(table, M_REDUCE_DAMAGE, 0, "cirass");
	SetModifierFromSourceDirect(table, M_REDUCE_CRIT_DAMAGE, 0, "cirass");
	
	int skillValue = GetSkillAfterPenalty(chr, SKILL_LEADERSHIP);
	SetModifierFromSourceDirect(table, M_REDUCE_DAMAGE, float(PERK_VALUE_DOUBLE_BOTTOM * int(skillValue / PERK_VALUE2_DOUBLE_BOTTOM)), "Perk_DoubleBottom");
	SetModifierFromSourceDirect(table, M_REDUCE_CRIT_DAMAGE, float(PERK_VALUE_DOUBLE_BOTTOM * int(skillValue / PERK_VALUE3_DOUBLE_BOTTOM)), "Perk_DoubleBottom");
}

void Perk_Opportunist(ref chr, ref table, ref function, ref context, string funcName)
{
	int skillValue = GetSkillAfterPenalty(chr, SKILL_SNEAK);
	SetModifierFromSourceDirect(table, BLADE_ITEM_TYPE + "_" + M_CRIT_DAMAGE, PERK_VALUE2_OPPORTUNIST * int(skillValue/PERK_VALUE_OPPORTUNIST), "Perk_Opportunist");
	SetModifierFromSourceDirect(table, M_BACKSTAB + "_" + M_DAMAGE, PERK_VALUE4_OPPORTUNIST * int(skillValue/PERK_VALUE3_OPPORTUNIST), "Perk_Opportunist");
	SetModifierFromSourceDirect(table, BLADE_ITEM_TYPE + "_" + M_CRIT_CHANCE, PERK_VALUE6_OPPORTUNIST * int(skillValue/PERK_VALUE5_OPPORTUNIST), "Perk_Opportunist");
}

void Perk_Quiet(ref chr, ref table, ref function, ref context, string funcName)
{
	if (IsMainCharacter(chr)) return;
	SetModifierFromSourceDirect(table, M_BACKSTAB + "_" + M_DAMAGE, PERK_VALUE_QUIET, "Perk_Quiet");
}

void Perk_Chance(ref chr, ref table, ref function, ref context, string funcName)
{
	aref descriptors = GetEquipDescriptors(chr);

	if (descriptors.SingleCharge.(kstring(GUN_ITEM_TYPE))$bool(false))
	{
		SetModifierFromSourceDirect(table, GUN_ITEM_TYPE + "_" + M_CRIT_DAMAGE, PERK_VALUE_CHANCE, "Perk_Chance");
	}
	if (descriptors.SingleCharge.(kstring(MUSKET_ITEM_TYPE))$bool(false))
	{
		SetModifierFromSourceDirect(table, MUSKET_ITEM_TYPE + "_" + M_CRIT_DAMAGE, PERK_VALUE_CHANCE, "Perk_Chance");
	}
}