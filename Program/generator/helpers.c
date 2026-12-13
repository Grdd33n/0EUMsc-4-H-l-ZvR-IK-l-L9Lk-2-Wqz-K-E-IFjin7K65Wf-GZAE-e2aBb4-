// Сглаживаем значения по рангу ГГ, чтобы рандомные разбросы были адекватны
int GEN_SmoothBonusByRank(int bonus, int playerRank)
{
	if (bonus == 0) return 0;

	float mdf = Bring2Range(0.4, 1.2, 3.0, 26.0, float(playerRank));
	return int(float(bonus) * mdf + 0.5);
}

// Суммируем очки умений, чтобы выдать нужное число очков навыков
void GEN_SummPerkPoints(ref chr, ref points)
{
	int self = GEN_SELF_PERKS_PENALTY;
	int ship = GEN_SHIP_PERKS_PENALTY;
	int selfRate = GetFreePoints_SelfRate(chr);
	int shipRate = GetFreePoints_ShipRate(chr);
	string skillName;

	for (int i = 1; i <= 6; i++)
	{
		skillName = GetSkillNameByTRIdx("SelfType", i);
		self += int(chr.skill.(skillName));

		skillName = GetSkillNameByTRIdx("ShipType", i);
		ship += int(chr.skill.(skillName));
	}

	points.self = int(self / selfRate);
	points.ship = int(ship / shipRate);
	points.self_left = self % selfRate;
	points.ship_left = ship % shipRate;
}

// 0 основной, 1 вторичный
string GEN_GetArchetype(ref chr, int order)
{
	string attr = "personality.mainArchetype";
	if (order == 1)
		attr = "personality.secondaryArchetype";
	if (!CheckAttribute(chr, attr))
		return "None";
	return chr.(attr);
}

int GEN_GetPowerLevelRankOffset(int powerLevel)
{
	switch (powerLevel)
	{
	case GEN_COMMONER:
		return GEN_COMMONER_RANK_OFFSET;
		break;
	case GEN_ELITE:
		return GEN_ELITE_RANK_OFFSET;
		break;
	case GEN_MINIBOSS:
		return GEN_MINIBOSS_RANK_OFFSET;
		break;
	case GEN_BOSS:
		return GEN_BOSS_RANK_OFFSET;
		break;
	}
}

void GEN_GetPowerLevelPirates(int powerLevel, ref base, ref random)
{
	switch (powerLevel)
	{
	case GEN_COMMONER:
	{
		base = GEN_COMMONER_PIRATES_BONUS;
		random = GEN_COMMONER_PIRATES_BONUS_RANDOM;
	}
	break;
	case GEN_ELITE:
	{
		base = GEN_ELITE_PIRATES_BONUS;
		random = GEN_ELITE_PIRATES_BONUS_RANDOM;
	}
	break;
	case GEN_MINIBOSS:
	{
		base = GEN_MINIBOSS_PIRATES_BONUS;
		random = GEN_MINIBOSS_PIRATES_BONUS_RANDOM;
	}
	break;
	case GEN_BOSS:
	{
		base = GEN_BOSS_PIRATES_BONUS;
		random = GEN_BOSS_PIRATES_BONUS_RANDOM;
	}
	break;
	}
}

void GEN_GetArchetypePirates(ref chr, ref _p, ref _i, ref _r, ref _a, ref _t, ref _e, string personalSeed)
{
	string archetype = chr.personality.mainArchetype;
	int bigBonus = 2 + TagRandomSafe(1, personalSeed);
	int smallBonus = 1 + TagRandomSafe(1, personalSeed);
	switch (archetype)
	{
	case GEN_ARCHETYPE_DUELIST:
	{
		if (PercentChance(int(SKILL_GROWTH_FENCINGL_REACTION * 100.0 + 0.5), personalSeed))
		{
			_i += smallBonus;
			_r += bigBonus;
		}
		else
		{
			_i += bigBonus;
			_r += smallBonus;
		}
	}
	break;
	case GEN_ARCHETYPE_PIRATE:
	{
		if (PercentChance(50, personalSeed))
		{
			_p += smallBonus;
			_r += bigBonus;
		}
		else
		{
			_p += bigBonus;
			_r += smallBonus;
		}
	}
	break;
	case GEN_ARCHETYPE_GUNMAN:
	{
		if (PercentChance(int(SKILL_GROWTH_PISTOL_PERCEPTION * 100.0 + 0.5), personalSeed))
		{
			_i += bigBonus;
			_r += smallBonus;
		}
		else
		{
			_i += smallBonus;
			_r += bigBonus;
		}
	}
	break;
	case GEN_ARCHETYPE_SOLDIER:
	{
		if (PercentChance(int(SKILL_GROWTH_FENCINGH_ENDURANCE * 100.0 + 0.5), personalSeed))
		{
			_p += smallBonus;
			_e += bigBonus;
		}
		else
		{
			_p += bigBonus;
			_e += smallBonus;
		}
	}
	break;
	case GEN_ARCHETYPE_PEASANT:
	{
		_p += TagRandomSafe(1, personalSeed);
		_e += TagRandomSafe(2, personalSeed);
	}
	break;
	case GEN_ARCHETYPE_FREE:
	{
		_p += TagRandomSafe(1, personalSeed);
		_e += TagRandomSafe(2, personalSeed);
	}
	break;
	case GEN_ARCHETYPE_TREASURER:
	{
		if (PercentChance(int(SKILL_GROWTH_COMMERCE_TALENT * 100.0 + 0.5), personalSeed))
		{
			_t += bigBonus;
			_i += smallBonus;
		}
		else
		{
			_t += smallBonus;
			_i += bigBonus;
		}
	}
	break;
	case GEN_ARCHETYPE_CARPENTER:
	{
		if (PercentChance(int(SKILL_GROWTH_REPAIR_STRENGTH * 100.0 + 0.5), personalSeed))
		{
			_e += smallBonus;
			_p += bigBonus;
		}
		else
		{
			_e += bigBonus;
			_p += smallBonus;
		}
	}
	break;
	case GEN_ARCHETYPE_BOATSWAIN:
	{
		if (PercentChance(int(SKILL_GROWTH_GRAPPLING_REACTION * 100.0 + 0.5), personalSeed))
		{
			_a += smallBonus;
			_r += bigBonus;
		}
		else
		{
			_a += bigBonus;
			_r += smallBonus;
		}
	}
	break;
	case GEN_ARCHETYPE_CANNONER:
	{
		if (PercentChance(int(SKILL_GROWTH_CANNONS_PERCEPTION * 100.0 + 0.5), personalSeed))
		{
			_p += smallBonus;
			_i += bigBonus;
		}
		else
		{
			_i += smallBonus;
			_p += bigBonus;
		}
	}
	break;
	case GEN_ARCHETYPE_NAVIGATOR:
	{
		if (PercentChance(int(SKILL_GROWTH_SAILING_REACTION * 100.0 + 0.5), personalSeed))
		{
			_r += bigBonus;
			_t += smallBonus;
		}
		else
		{
			_r += smallBonus;
			_t += bigBonus;
		}
	}
	break;
	case GEN_ARCHETYPE_DOCTOR:
	{
		if (PercentChance(50, personalSeed))
		{
			_e += smallBonus;
			_a += bigBonus;
		}
		else
		{
			_e += bigBonus;
			_a += smallBonus;
		}
	}
	break;
	}
}

bool SetAutolevel(ref chr, int chrtype, int powerLvl, string mainArchetype, string secondaryArchetype, bool randomPirates, float selfToShip)
{
	SetAttribute(&TEV, "QCharAutolevel." +  chr.id, true);
	DeleteAttribute(chr, "personality.adaptiveRank");
	chr.personality.chrtype = chrtype;
	chr.personality.powerLvl = powerLvl;
	chr.personality.mainArchetype = mainArchetype;
	chr.personality.secondaryArchetype = secondaryArchetype;
	chr.personality.randomPirates = randomPirates;
	chr.personality.selfToShip = selfToShip;
	return true;
}

void ForceAutolevel(ref chr, int chrtype, int powerLvl, string mainArchetype, string secondaryArchetype, bool randomPirates, float selfToShip)
{
	if (!CheckAttribute(pchar, "personalseed")) return;

	SetAutolevel(chr, chrtype, powerLvl, mainArchetype, secondaryArchetype, randomPirates, selfToShip);
	InitChrRebalance(chr);
}

void ForceAdaptivelevel(ref chr, int rank, int chrtype, int powerLvl, string mainArchetype, string secondaryArchetype, bool randomPirates, float selfToShip)
{
	if (!CheckAttribute(pchar, "personalseed")) return;

	SetAdaptivelevel(chr, rank, chrtype, powerLvl, mainArchetype, secondaryArchetype, randomPirates, selfToShip);
	InitChrRebalance(chr);
}

bool SetAdaptivelevel(ref chr, int rank, int chrtype, int powerLvl, string mainArchetype, string secondaryArchetype, bool randomPirates, float selfToShip)
{
	SetAttribute(&TEV, "QCharAutolevel." +  chr.id, true);
	chr.personality.adaptiveRankMin = rank;
	chr.personality.chrtype = chrtype;
	chr.personality.powerLvl = powerLvl;
	chr.personality.mainArchetype = mainArchetype;
	chr.personality.secondaryArchetype = secondaryArchetype;
	chr.personality.randomPirates = randomPirates;
	chr.personality.selfToShip = selfToShip;
	return true;
}

void ForceHeroAutolevel(ref chr)
{
	SetHeroAutolevel(chr);
	chr.personality.personalSeed = chr.name;
	InitChrRebalance(chr);
	ForceHeroPerks(chr);
}

void CheckAutolevel(ref chr)
{
	if (IsMainCharacter(chr)) return;
	if (!CheckAttribute(&TEV, "QCharAutolevel." +  chr.id)) return;
	
	InitChrRebalance(chr);
}

// Костыль для ребаланса старых персонажей из старых функций
void ForceOldGenerateToNew(ref chr, int rank)
{
	if (!CheckAttribute(pchar, "personalseed")) return;

	chr.personality.adaptiveRank = rank;
	chr.personality.chrtype = GEN_TYPE_ENEMY;
	chr.personality.powerLvl = GEN_BY_RANK;
	chr.personality.mainArchetype = GEN_ARCHETYPE_RANDOM;
	chr.personality.secondaryArchetype = GEN_ARCHETYPE_RANDOM;
	chr.personality.selfToShip = 0.6;
	InitChrRebalance(chr);
}

// Сглаживаем фиксированный ранг противника об ранг игрока для последующего автолевелинга
int GEN_GetTargetRankFromFixed(int rank)
{
	float pcharRank = GetAttributeFloatOrDefault(pchar, "rank", 1.0);
	return int(rank * pow((pcharRank / rank), 0.4));
}

// По сглаженному рангу получаем разряд персонажа
int GEN_GetPowerLvlByRank(int rank)
{
	int pcharRank = int(pchar.rank);
	int chrtype = GEN_COMMONER;
	if (rank - pcharRank >= GEN_BOSS_RANK_OFFSET) chrtype = GEN_BOSS;
	else if (rank - pcharRank >= GEN_MINIBOSS_RANK_OFFSET) chrtype = GEN_MINIBOSS;
	else if (rank - pcharRank >= GEN_ELITE_RANK_OFFSET) chrtype = GEN_ELITE;
	return chrtype;
}

void GEN_SetNavyFromShip(ref chr)
{
	int shipClass = GetCharacterShipClass(chr);
	if (shipClass > 6) return;
	int needSkill = GetShipClassNavySkill(shipClass);

	int currentValue = int(chr.skill.sailing);
	if (currentValue < needSkill) chr.skill.sailing = needSkill + TagRandomSafe(5, GetAttributeOrDefault(chr, "personality.personalSeed", ""));
}

// Установить случайную черту или фиксированную, если задана
void GEN_SetRandomTrait(ref chr)
{
	aref traits = Feats.traits$aref;

	if ("personality.fixedFeats" in chr)
	{
		string traitName = chr.personality.fixedFeats.trait$string("none");
		if (traitName in &traits) SetFeat(chr, FEAT_TYPE_TRAIT, traitName, false, true);
		else assert(false, "Missing trait " + traitName);
		
		aref hobbies = Feats.hobbies$aref;
		string hobbyName = chr.personality.fixedFeats.hobby$string("none");
		if (hobbyName == "none") return;

		if (hobbyName in &hobbies) SetFeat(chr, FEAT_TYPE_HOBBY, hobbyName, false, true);
		else assert(false, "Missing hobby " + traitName);
		return;
	}

	int randIdx = TagRandomSafe(@traits-1, chr.personality.personalSeed$string(""));
	int safetyCheck = 0;
	while (true)
	{
		string currentTrait = nameattr(&traits[randIdx]);
		aref trait = GetFeat(currentTrait);
		if ("PlayerOnly" !in trait)
		{
			SetFeat(chr, FEAT_TYPE_TRAIT, currentTrait, false, true);
			break;
		}

		randIdx++;
		safetyCheck++;
		if (randIdx == @traits) randIdx = 0;
		if (safetyCheck > @traits)
		{
			assert(false, "Can't find random trait for character");
			break;
		}
	}
}