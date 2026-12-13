
// table service
string GetReputationName(int reputation)
{
		if(reputation<11)
				return "REPUTATIONT_BAD_4";
		if(reputation<21)
				return "REPUTATIONT_BAD_3";
		if(reputation<31)
				return "REPUTATIONT_BAD_2";
		if(reputation<41)
				return "REPUTATIONT_BAD_1";
		if(reputation<51)
				return "REPUTATIONT_NEUTRAL";
		if(reputation<61)
				return "REPUTATIONT_GOOD_1";
		if(reputation<71)
				return "REPUTATIONT_GOOD_2";
		if(reputation<81)
				return "REPUTATIONT_GOOD_3";
		if(reputation<=90)
				return "REPUTATIONT_GOOD_4";

	return "REPUTATIONT_GOOD_4";
}

string GetMoraleName(int morale)
{
	if(morale<10)
		return MoraleTable[MORALET_TREACHEROUS];
	if(morale<20)
		return MoraleTable[MORALET_AWFUL];
	if(morale<30)
		return MoraleTable[MORALET_LOW];
	if(morale<40)
		return MoraleTable[MORALET_POOR];
	if(morale<50)
		return MoraleTable[MORALET_NORMAL];
	if(morale<60)
		return MoraleTable[MORALET_ELATED];
	if(morale<70)
		return MoraleTable[MORALET_GOOD];
	if(morale<80)
		return MoraleTable[MORALET_HIGH];
	if(morale<90)
		return MoraleTable[MORALET_EXCELLENT];
	if(morale<=100)
		return MoraleTable[MORALET_HEROIC];
	return "";
}

string GetLoyalityName(int iLoyality)
{
	if(iLoyality<10)
		return LoyalityTable[MORALET_TREACHEROUS];
	if(iLoyality<20)
		return LoyalityTable[MORALET_AWFUL];
	if(iLoyality<30)
		return LoyalityTable[MORALET_LOW];
	if(iLoyality<40)
		return LoyalityTable[MORALET_POOR];
	if(iLoyality<50)
		return LoyalityTable[MORALET_NORMAL];
	if(iLoyality<60)
		return LoyalityTable[MORALET_ELATED];
	if(iLoyality<70)
		return LoyalityTable[MORALET_GOOD];
	if(iLoyality<80)
		return LoyalityTable[MORALET_HIGH];
	if(iLoyality<90)
		return LoyalityTable[MORALET_EXCELLENT];
	if(iLoyality<=100)
		return LoyalityTable[MORALET_HEROIC];
	return "";
}

int ChangeCharacterNationReputation(ref chref, int _Nation, int incr, bool withNotification = true)
{
	return -ChangeCharacterHunterScore(chref, NationShortName(_Nation) + "hunter", -incr, withNotification); // все наоборот, - это хорошо, + есть НЗГ
}

// Отношения с державой: положительное значение означает хорошую репутацию.
int GetNationReputationValue(ref chr, int nation)
{
	string hunterName = NationShortName(nation) + "hunter";
	int hunterScore = chr.reputation.(hunterName)$int(-5);
	return -hunterScore;
}

// Дружелюбие начинается с 51; бонус плавно растёт до максимума без штрафов.
float GetNationSquadronPowerBonus(ref chr, int nation)
{
	return Bring2Range(0.0, NATION_REPUTATION_POWER_MAX, float(NATION_REPUTATION_FRIENDLY_BASE),
		float(NATION_REPUTATION_MAX), float(GetNationReputationValue(chr, nation)));
}

// Четыре национальных бонуса складываются с остальными модификаторами мощи.
float GetTotalNationSquadronPowerBonus(ref chr)
{
	float bonus = 0.0;
	for (int nation = ENGLAND; nation <= HOLLAND; nation++) bonus += GetNationSquadronPowerBonus(chr, nation);
	return bonus;
}

// Постоянная отметка на ГГ не позволяет повторно получить награду этой стороны.
void RewardMaximumRelation(ref chr, string side, float relation, bool withNotification = true)
{
	if (relation < NATION_REPUTATION_MAX || "reputation.maxRelationRewards." + side in chr) return;
	chr.reputation.maxRelationRewards.(side) = true;
	SetFreePerkPoints(chr, GetFreePerkPoints(chr, "self") + MAX_RELATION_REWARD_POINTS, "self");
	SetFreePerkPoints(chr, GetFreePerkPoints(chr, "ship") + MAX_RELATION_REWARD_POINTS, "ship");
	DeleteAttribute(&InterfaceStates, "markers." + chr.id);
	if (!withNotification) return;
	int nation = GetReputationNationByHunterName(side);
	string sideName = nation >= 0 ? GetNationNameByType(nation) : side;
	if (side == "Indian") sideName = "Indians";
	if (side == "Contraband") sideName = "Smugglers";

	object context;
	context.side = DLG_Convert(sideName, "");
	string rewardSource = DLG_Convert("Announcement_MaximumRelation", "Notification.txt", &context);
	Announcement_AbilityPoints(int(chr.rank), MAX_RELATION_REWARD_POINTS, MAX_RELATION_REWARD_POINTS, rewardSource);
}

// Старые сейвы получают награды за текущие максимумы без сброса уже выданных.
void RewardCurrentMaximumRelations(ref chr)
{
	for (int nation = ENGLAND; nation <= HOLLAND; nation++)
	{
		RewardMaximumRelation(chr, NationShortName(nation) + "hunter", float(GetNationReputationValue(chr, nation)), false);
	}
	RewardMaximumRelation(chr, "Indian", chr.questTemp.Indian.relation$float(0.0), false);
	RewardMaximumRelation(chr, "Contraband", chr.questTemp.Contraband.relation$float(0.0), false);
}

string GetNationReputation(ref chref, int _Nation)
{
    return GetNationReputationName(_Nation, ChangeCharacterNationReputation(chref, _Nation, 0));
}

int GetNationReputationTier(int relation)
{
	if (relation <= -50) return 0;
	if (relation <= -30) return 1;
	if (relation <= -16) return 2;
	if (relation <= -10) return 3;
	if (relation <= 20)  return 4;
	if (relation <= 50)  return 5;
	if (relation <= 80)  return 6;
	if (relation <= 100) return 7;
	return 4;
}

string GetNationReputationName(int _Nation, int i)
{
	return DLG_Convert("RPGUtilite_" + (14 + GetNationReputationTier(i)), "Localization_Assets\characters\RPGUtilite.txt");
}

int GetReputationNationByHunterName(string hunterName)
{
	for (int nation = ENGLAND; nation <= HOLLAND; nation++)
	{
		if (hunterName == NationShortName(nation) + "hunter") return nation;
	}
	return -1;
}

void AnnounceNationReputationChange(int nation, int relation, int tier, bool alert, int personalPoints, int shipPoints = 0, int threat = -1)
{
	int laurel = 0;
	if (tier == 1 || tier == 6) laurel = 1;
	if (tier == 0 || tier == 7) laurel = 2;

	string nationName = GetNationNameByType(nation);
	object context;
	context.nation = DLG_Convert(nationName, "");
	context.status = GetNationReputationName(nation, relation);
	string details = DLG_Convert("Announcement_NationDetails", "Notification.txt", &context);
	string mergedKey = alert ? "Announcement_NationWorsenedDetails" : "Announcement_NationImprovedDetails";
	string mergedDetails = DLG_Convert(mergedKey, "Notification.txt", &context);
	if (threat < 0) threat = wdmGetNationThreat(nation);
	if (threat > 0)
	{
		context.value = threat;
		string threatDetails = " | " + DLG_Convert("Announcement_NationThreat", "Notification.txt", &context);
		details += threatDetails;
		mergedDetails += threatDetails;
	}
	string subtitleKey = alert ? "Announcement_NationWorsened" : "Announcement_NationImproved";
	Announcement_Queue(DLG_Convert("Announcement_NationRelations", "Notification.txt"), details,
		"Badge" + nationName, "", laurel, "", 0.0, alert, 40, "", personalPoints, shipPoints, false,
		DLG_Convert(subtitleKey, "Notification.txt"), mergedDetails);
}

string GetFactionReputationName(int i)
{
	if (i <= 5)  return StringFromKey("RPGUtilite_14");
	if (i <= 19)  return StringFromKey("RPGUtilite_15");
	if (i <= 39)  return StringFromKey("RPGUtilite_16");
	if (i <= 60)  return StringFromKey("RPGUtilite_18");
	if (i <= 80)  return StringFromKey("RPGUtilite_19");
	if (i <= 94)  return StringFromKey("RPGUtilite_20");
	if (i <= 100)  return StringFromKey("RPGUtilite_21");

	return StringFromKey("RPGUtilite_18"); // Нейтралитет
}
// boal 04.04.04
string NationShortName(int iNation)
{
	switch(iNation)
	{
		case ENGLAND:
		return "eng";
		break;
		case FRANCE:
		return "fra";
		break;
		case SPAIN:
		return "spa";
		break;
		case HOLLAND:
		return "hol";
		break;
		case PIRATE:
		return "pir";
		break;
	}
	return "eng";
}

// table service
string GetReputationComplexName(int reputation, string repName)
{	
	switch(repName)
	{
		case "fame" 	:
			if(reputation < 21)  return "REPUTATION_FAME_1";
			if(reputation < 41)  return "REPUTATION_FAME_2";
			if(reputation < 61)  return "REPUTATION_FAME_3";
			if(reputation < 81)  return "REPUTATION_FAME_4";
			return "REPUTATION_FAME_5";
		break;
		
		case "nobility" :
			if(reputation < 6)   return "REPUTATION_NOBILITY_1";
			if(reputation < 16)  return "REPUTATION_NOBILITY_2";
			if(reputation < 31)  return "REPUTATION_NOBILITY_3";
			if(reputation < 48)  return "REPUTATION_NOBILITY_4";
			if(reputation < 53)  return "REPUTATION_NOBILITY_5";
			if(reputation < 71)  return "REPUTATION_NOBILITY_6";
			if(reputation < 86)  return "REPUTATION_NOBILITY_7";
			if(reputation < 96)  return "REPUTATION_NOBILITY_8";
			return "REPUTATION_NOBILITY_9";
		break;
	}
}

string GetFullReputationComplexName(ref chref)
{
	string sReputation, sFame, sNobility;
	
	if(CheckAttribute(chref,"reputation.fame")) 
	{
		sFame = GetReputationComplexName(int(chref.reputation.fame), "fame");
	}	
	else 
	{
		sFame = "REPUTATION_FAME_1";	
	}	
	
	if(CheckAttribute(chref,"reputation.nobility")) 
	{
		sNobility = GetReputationComplexName(int(chref.reputation.nobility), "nobility");
	}	
	else
	{
		sNobility = "REPUTATION_NOBILITY_5";	
	}	
	sReputation = XI_ConvertString(sFame) + " " + XI_ConvertString(sNobility);
	
	return sReputation;
}

// Возвращает лояльность в общей шкале и нормализует старые сохранённые значения.
int GetCharacterLoyality(ref chr)
{
	if ("loyality" !in chr) return 0;
	int loyality = iClamp(0, MAX_LOYALITY, chr.loyality$int(0));
	chr.loyality = loyality;
	return loyality;
}

// Общие уровни для эффектов, поведения и интерфейса: 0 — низкая, 1 — нейтральная, 2 — уверенность, 3 — обожание.
int GetCharacterLoyalityLevel(ref chr)
{
	int loyality = GetCharacterLoyality(chr);
	if (loyality < LOYALITY_NEUTRAL_MIN) return 0;
	if (loyality < LOYALITY_CONFIDENCE_MIN) return 1;
	if (loyality < LOYALITY_ADORATION_MIN) return 2;
	return 3;
}

// Доля бонуса к максимуму здоровья и энергии; лояльность ГГ и отсутствующий показатель бонуса не дают.
float GetCharacterLoyalityBonus(ref chr)
{
	if ("loyality" !in chr || IsMainCharacter(chr)) return 0.0;
	int loyality = GetCharacterLoyality(chr);
	if (loyality <= LOYALITY_CONFIDENCE_MIN) return 0.0;
	return LOYALITY_HP_ENERGY_BONUS_MAX * float(loyality - LOYALITY_CONFIDENCE_MIN) / float(MAX_LOYALITY - LOYALITY_CONFIDENCE_MIN);
}

// Только обычный недовольный офицер может начать уход по собственной лояльности.
bool CanOfficerLeaveForLoyality(ref chr)
{
	if ("loyality" !in chr || "prisoned" in chr || "OfficerWantToGo.DontGo" in chr || !GetRemovable(chr)) return false;
	return GetCharacterLoyalityLevel(chr) == 0;
}

// Получить строку для изменения лояльности типа «выросла/упала»
string MoraleStrDiff(string input)
{
	int value = int(input);
	if (value > 20)  return GetConvertStr("moraleDiff_up3", "StoryFrames/effects.txt");
	if (value > 10)  return GetConvertStr("moraleDiff_up2", "StoryFrames/effects.txt");
	if (value > 0)   return GetConvertStr("moraleDiff_up1", "StoryFrames/effects.txt");
	if (value < -20) return GetConvertStr("moraleDiff_down3", "StoryFrames/effects.txt");
	if (value < -10) return GetConvertStr("moraleDiff_down2", "StoryFrames/effects.txt");
	if (value < 0)   return GetConvertStr("moraleDiff_down1", "StoryFrames/effects.txt");
	return GetConvertStr("moraleDiff_stay", "StoryFrames/effects.txt");
}
