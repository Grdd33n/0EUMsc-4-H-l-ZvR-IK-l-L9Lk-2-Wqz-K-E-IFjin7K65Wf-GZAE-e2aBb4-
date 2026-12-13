#define BASE_HP 200
#define BASE_HP_FOR_RANK 10
#define MAIN_HP_BONUS		0.0

float GetCharacterBaseHPValue(ref chr)
{
	float base = float(BASE_HP);
	NormalizeByPiratesF(&base, chr, PIRATES_P, PIRATES_E, 0.7, 0.3);

	float perRank = float(BASE_HP_FOR_RANK * (GetAttributeInt(chr, "rank")-1));
	NormalizeByPiratesF(&perRank, chr, PIRATES_P, PIRATES_E, 0.3, 0.7);

	return base + perRank;
}

//Получить хп персонажа
float LAi_GetCharacterHP(ref chr)
{
	float curHp = 0.0;
	if(CheckAttribute(chr, "chr_ai.hp"))
	{
		curHp = float(chr.chr_ai.hp);
	}
	float maxHp = LAi_GetCharacterMaxHP(chr);
	if(curHp > maxHp) curHp = maxHp;
	chr.chr_ai.hp = curHp;
	chr.chr_ai.hp_max = maxHp;
	return curHp;
}

//Получить максимальные хп персонажа
float LAi_GetCharacterMaxHP(ref chr)
{
	return GetAttributeFloatOrDefault(chr, "chr_ai.hp_max", BASE_HP);
}

//Получить относительные хп персонажа 0..1
float LAi_GetCharacterRelHP(ref chr)
{
	float hp = LAi_GetCharacterHP(chr);
	float maxhp = LAi_GetCharacterMaxHP(chr);
	if(maxhp <= 0.0) return 0.0;
	if(maxhp > 0.0)
	{
		return hp/maxhp;
	}
	return 0.0;
}

float LAi_HPRecoveryBonusSpeed(ref chr)
{
	return chr.ct.land.(kstring(M_HP_REGEN_MTP))$float(0.0);
}

// увеличение силы зелий
float LAi_HPPotionBonusPower(ref chr)
{
	return HasTrait(chr, FEAT_TOUGH) ? TOUGH_HEAL_POWER : 0.0;
}

// снижение урона от яда
float LAi_PoisonResitance(ref chr)
{
	return HasTrait(chr, FEAT_TOUGH) ? TOUGH_POISON_DAMAGE : 0.0;
}
