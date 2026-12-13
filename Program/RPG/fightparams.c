
// Защита от урона
float GetDamageReduction(ref table)
{
	return GetAttributeFloat(table, M_REDUCE_DAMAGE);
}

// Защита от урона огнестрелом
float GetRangeDamageReduction(ref table)
{
	return GetAttributeFloat(table, RANGE + M_REDUCE_DAMAGE);
}

// Защита от критического урона
float GetCritDefence(ref table)
{
	return GetAttributeFloat(table, M_REDUCE_CRIT_DAMAGE);
}

// Снижение длительности ошеломления: экипировка/перки и водка, с общим верхним пределом.
float GetStaggerResistance(ref chr)
{
	float resistance = GetEquipModifierFloat(chr, M_STAGGER_SPEED);
	if (CheckAttribute(chr, "VodkaEffect")) resistance += VODKA_STAGGER_RESISTANCE;
	return func_fmin(MAX_STAGGER_RESISTANCE, resistance);
}

// Движку нужна скорость анимации; 10% сопротивления означают ровно 10% меньшую длительность.
float GetStaggerAnimationSpeed(ref chr)
{
	return 1.0 / (1.0 - GetStaggerResistance(chr));
}

// Крит шанс
float GetCritChance(ref table, string type)
{
	return GetAttributeFloat(table, type + "_" + M_CRIT_CHANCE);
}

// Крит урон
float GetCritDamageMtp(ref table, string type)
{
	return GetAttributeFloat(table, type + "_" + M_CRIT_DAMAGE);
}

// Скорость перезарядки пистолета/мушкета
float GetReloadSpeed(ref table, string type)
{
	return GetAttributeFloat(table, type + "_" + M_RELOAD_SPEED);
}

// Множитель урона
float GetDamageMtp(ref table, string strike, string weaponType)
{
	string modifier = strike + "_" + M_DAMAGE;
	float res = GetAttributeFloat(table, modifier);
	if (strike == SHOT_STRIKE) return res;

	modifier = weaponType + "_" + modifier;
	res += GetAttributeFloat(table, modifier);
	return res;
}

float GetHeadshotDamageMtp(ref table)
{
	return GetAttributeFloat(table, M_HEADSHOT_DAMAGE);
}

float GetPoisonChance(ref chr, ref table)
{
	if (chr.sex == "skeleton" || chr.sex == "crab" || CheckAttribute(chr, "viper")) return 0.15;
	return GetAttributeFloat(chr, "ct." + CT_LAND + "." + M_POISON_CHANCE);
}

float GetStabMtp(ref chr)
{
	return chr.ct.equip.(kstring(M_BACKSTAB + "_" + M_DAMAGE))$float(0.0);
}

float GetDamageAmmoMtp(ref table, string ammo)
{
	return GetAttributeFloat(table, ammo + "_" + M_DAMAGE);
}

// Модификатор базового урона оружия, применяемый после умений/рандома, но до других модификаторов
float GetBaseBonusDamage(ref chr)
{
	return chr.ct.(kstring(CT_EQUIP + "." + BLADE_ITEM_TYPE + "_" + M_DAMAGE_BASE))$float(0.0);
}