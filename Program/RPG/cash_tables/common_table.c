// Здесь таблица со скиллами и пиратес, кроме статусных эффектов типа алкоголя и перевеса
void CT_UpdateCommonTable(ref chr)
{
	DeleteAttribute(chr, "ct."+CT_COMMON);
	bool bHero = false;
	bool bOfficer = false;
	bool bCompanion = false;
	bool bEnableEffects = false;
	bool bAdmiralHat = false;
	aref table = CT_GetTable(chr, CT_COMMON);
	aref equipTable = CT_GetTable(chr, CT_EQUIP);
	int healthImpact = 0;
	if (IsMainCharacter(chr))
	{
		bHero = true;
		Log_TestInfo("Обновили кэш-таблицу ГГ");
	}
	
	if (CheckAttribute(chr, "Payment")) bOfficer = true;
	if (IsCompanion(chr) && GetRemovable(chr) && !bHero) bCompanion = true;


	// bEnableEffects = bHero || bCompanion || bOfficer;
	bEnableEffects = LAi_IsArmed(chr);
	table.flags.bHero = bHero;
	table.flags.bCompanion = bCompanion;
	table.flags.bEnableEffects = bEnableEffects;
	if (bHero && GetCharacterEquipByGroup(pchar, HAT_ITEM_TYPE) == "hat5")
	{
		bAdmiralHat = true;
		table.flags.bAdmiralHat = bAdmiralHat;
	}

	if (bCompanion) Log_TestInfo("Обновили кэш-таблицу компаньона: " + chr.name);

	CT_SetPIRATES(chr, &table, &equipTable, PIRATES_P, bHero);
	CT_SetPIRATES(chr, &table, &equipTable, PIRATES_I, bHero);
	CT_SetPIRATES(chr, &table, &equipTable, PIRATES_E, bHero);
	CT_SetPIRATES(chr, &table, &equipTable, PIRATES_A, bHero);
	CT_SetPIRATES(chr, &table, &equipTable, PIRATES_T, bHero);
	CT_SetPIRATES(chr, &table, &equipTable, PIRATES_R, bHero);

	CT_SetSkill(chr, &table, &equipTable, SKILL_F_LIGHT,    bHero, bEnableEffects, true);
	CT_SetSkill(chr, &table, &equipTable, SKILL_FENCING,    bHero, bEnableEffects, true);
	CT_SetSkill(chr, &table, &equipTable, SKILL_F_HEAVY,    bHero, bEnableEffects, true);
	CT_SetSkill(chr, &table, &equipTable, SKILL_PISTOL,     bHero, bEnableEffects, true);
	CT_SetSkill(chr, &table, &equipTable, SKILL_LEADERSHIP, bHero, bEnableEffects, true);
	CT_SetSkill(chr, &table, &equipTable, SKILL_SNEAK,      bHero, bEnableEffects, true);

	CT_SetSkill(chr, &table, &equipTable, SKILL_COMMERCE,  bHero, bEnableEffects, false);
	CT_SetSkill(chr, &table, &equipTable, SKILL_CANNONS,   bHero, bEnableEffects, false);
	CT_SetSkill(chr, &table, &equipTable, SKILL_SAILING,   bHero, bEnableEffects, false);
	CT_SetSkill(chr, &table, &equipTable, SKILL_REPAIR,    bHero, bEnableEffects, false);
	CT_SetSkill(chr, &table, &equipTable, SKILL_GRAPPLING, bHero, bEnableEffects, false);
	CT_SetSkill(chr, &table, &equipTable, SKILL_DEFENCE,   bHero, bEnableEffects, false);

	CT_SetNavyPenalty(chr, &table, bHero, bCompanion);
	if (bHero) CT_UpdateCashTablesAdmiral(&table);
	RunTableCallbacks(chr, CT_COMMON, &equipTable, &table);
}

void CT_SetSkill(ref chr, aref table, aref itemsTable, string skillName, bool bHero, bool bEnableEffects, bool bSelfSkill)
{
	aref modificator;
	string modifierName = SKILL_TYPE + skillName;
	makearef(modificator, table.(modifierName));

	if (!CheckAttribute(chr, "Skill."+skillName))
	{
		table.(modifierName) = 1;
		modificator.base = 1;
		return;
	}

	int skillN = int(chr.Skill.(skillName));
	
	if (!bEnableEffects)
	{
		table.(modifierName) =	skillN;
		return;
	}
	
	modificator.base = skillN;

	// Экипировка
	int equipN = 0;
	equipN += GetAttributeInt(itemsTable, modifierName);

	if (equipN > 0)
	{
		aref equipModifier;
		makearef(equipModifier, itemsTable.(modifierName));
		CopyAttributesSafe(modificator, equipModifier);
	}
	skillN += equipN;

	table.(modifierName) = skillN;
	if (bSelfSkill || !bHero) return;
	SetAttribute(table, modifierName + ".officer.backup", skillN);
	CT_SetOfficerOverride(&table, &skillName);
}

void CT_SetPIRATES(ref chr, aref table, aref itemsTable, string skillName, bool bHero)
{
	aref modificator;
	string modifierName = PIRATES_TYPE + skillName;
	makearef(modificator, table.(modifierName));
	if (!CheckAttribute(chr, "SPECIAL."+skillName))
	{
		table.(modifierName) = 3;
		modificator.base = 3;
		return;
	}

	int equipN = 0;
	int skillN = int(chr.SPECIAL.(skillName));
	modificator.base = skillN;

	// Экипировка
	equipN += GetAttributeInt(itemsTable, modifierName);
	if (equipN > 0)
	{
		aref equipModifier;
		makearef(equipModifier, itemsTable.(modifierName));
		CopyAttributesSafe(modificator, equipModifier);
	}

	skillN += equipN;
	table.(modifierName) = skillN;
}
