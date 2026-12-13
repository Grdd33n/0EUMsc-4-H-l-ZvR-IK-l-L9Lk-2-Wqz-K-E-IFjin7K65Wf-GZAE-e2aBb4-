// Здесь эффекты фитов не на колбэках

void Feat_Hunt_EF(ref attacker, ref enemy, ref damageMtp)
{
	if (!HasHobby(attacker, FEAT_HUNT)) return;
	if (LAi_GetCharacterRelHP(enemy) < 1.0) return;
	damageMtp += HUNT_DAMAGE_BONUS;
}

void Feat_HammerThrow_EF(ref attacker, ref enemy)
{
	if (!HasHobby(attacker, FEAT_HAMMER_THROW)) return;

	Lai_CharacterChangeEnergy(enemy, -float(enemy.chr_ai.energy) * HAMMER_THROW_ENERGY_LOSE);
}

void Feat_Irritable_EF(ref attacker, ref enemy, ref damageMtp)
{
	if (!HasTrait(attacker, FEAT_IRRITABLE)) return;
	if (LAi_GetCharacterRelHP(enemy) < 1.0) return;
	damageMtp += IRRITABLE_DAMAGE_BUFF;
}

aref StF_GetEffect(ref chr, string effectName)
{
	return GetAref(chr, "statusEffect." + effectName, true);
}

void Feat_Box_EF(ref attacker, ref enemy, ref damageMtp)
{
	if (!HasHobby(attacker, FEAT_BOX)) return;
	if (LAi_GetCharacterRelEnergy(enemy) >= 0.5) return;
	damageMtp += BOX_DAMAGE_BONUS;
}