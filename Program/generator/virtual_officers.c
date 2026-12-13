#define VO_TYPE_OFFSET_SKILLS 0.18 // сдвиг в среднем скилле от типа фантома, 0.1=10%

// Выдать персонажу-капитану виртуальных офицеров на корабельные должности
void GiveCaptainOfficers(ref chr, bool upNavy)
{
	RemoveChrModifier(chr, "officer");
	chr.personality.hasCrew = true;

	if (CheckAttributeEqualTo(chr, "personality.upNavy", "1")) upNavy = true;
	else chr.personality.upNavy = upNavy;

	int shipClass = GetCharacterShipClass(chr);
	if (shipClass > 6) return; // офицеров не будет на лодках

	// накинем до 20% от харизмы потому что можем
	float score = GetSkillSum(chr) / 16;
	score *= Bring2Range(1.0, 1.2, 1.0, 100.0, float(GetSkillWithEffects(chr, SKILL_LEADERSHIP)));
	string personalSeed = GetAttributeOrDefault(chr, "personality.personalSeed", "");

	int goodScore = int(score * (1+VO_TYPE_OFFSET_SKILLS));
	int perkPoints = int(score / 7);
	int goodPerkPoints = int(goodScore / 7);
	int badScore = int(score * (1-VO_TYPE_OFFSET_SKILLS));
	int badPerkPoints = int(badScore / 7);
	GiveCaptainVirtualOfficerNoCash(chr, perkPoints, score, JOB_NAVIGATOR, personalSeed);

	string phantomType = GetAttributeOrDefault(chr, "PhantomType", "none");

	switch (phantomType)
	{
		case "marginal":
		{
			GiveCaptainVirtualOfficerNoCash(chr, goodPerkPoints, badScore, JOB_NAVIGATOR, personalSeed);
			GiveCaptainVirtualOfficerNoCash(chr, goodPerkPoints, goodScore, JOB_CANNONER, personalSeed);
			GiveCaptainVirtualOfficerNoCash(chr, goodPerkPoints, goodScore, JOB_BOATSWAIN, personalSeed);
			GiveCaptainVirtualOfficerNoCash(chr, perkPoints, badScore, JOB_DOCTOR, personalSeed);
			GiveCaptainVirtualOfficerNoCash(chr, perkPoints, goodScore, JOB_CARPENTER, personalSeed);
			GiveCaptainVirtualOfficerNoCash(chr, badPerkPoints, badScore, JOB_TREASURER, personalSeed);
		}
		break;
		case "hunter":
		{
			GiveCaptainVirtualOfficerNoCash(chr, goodPerkPoints, goodScore, JOB_NAVIGATOR, personalSeed);
			GiveCaptainVirtualOfficerNoCash(chr, goodPerkPoints, goodScore, JOB_CANNONER, personalSeed);
			GiveCaptainVirtualOfficerNoCash(chr, goodPerkPoints, goodScore, JOB_BOATSWAIN, personalSeed);
			GiveCaptainVirtualOfficerNoCash(chr, perkPoints, badScore, JOB_DOCTOR, personalSeed);
			GiveCaptainVirtualOfficerNoCash(chr, perkPoints, goodScore, JOB_CARPENTER, personalSeed);
			GiveCaptainVirtualOfficerNoCash(chr, badPerkPoints, badScore, JOB_TREASURER, personalSeed);
		}
		break;
		case "pirate":
		{
			GiveCaptainVirtualOfficerNoCash(chr, goodPerkPoints, score, JOB_NAVIGATOR, personalSeed);
			GiveCaptainVirtualOfficerNoCash(chr, goodPerkPoints, goodScore, JOB_CANNONER, personalSeed);
			GiveCaptainVirtualOfficerNoCash(chr, goodPerkPoints, goodScore, JOB_BOATSWAIN, personalSeed);
			GiveCaptainVirtualOfficerNoCash(chr, perkPoints, badScore, JOB_DOCTOR, personalSeed);
			GiveCaptainVirtualOfficerNoCash(chr, perkPoints, goodScore, JOB_CARPENTER, personalSeed);
			GiveCaptainVirtualOfficerNoCash(chr, badPerkPoints, badScore, JOB_TREASURER, personalSeed);
		}
		break;
		case "citizen":
		{
			GiveCaptainVirtualOfficerNoCash(chr, goodPerkPoints, score, JOB_NAVIGATOR, personalSeed);
			GiveCaptainVirtualOfficerNoCash(chr, badPerkPoints, badScore, JOB_CANNONER, personalSeed);
			GiveCaptainVirtualOfficerNoCash(chr, badPerkPoints, badScore, JOB_BOATSWAIN, personalSeed);
			GiveCaptainVirtualOfficerNoCash(chr, badPerkPoints, score, JOB_DOCTOR, personalSeed);
			GiveCaptainVirtualOfficerNoCash(chr, perkPoints, score, JOB_CARPENTER, personalSeed);
			GiveCaptainVirtualOfficerNoCash(chr, goodPerkPoints, goodScore, JOB_TREASURER, personalSeed);
		}
		break;
		case "officer":
		{
			GiveCaptainVirtualOfficerNoCash(chr, goodPerkPoints, goodScore, JOB_NAVIGATOR, personalSeed);
			GiveCaptainVirtualOfficerNoCash(chr, goodPerkPoints, goodScore, JOB_CANNONER, personalSeed);
			GiveCaptainVirtualOfficerNoCash(chr, goodPerkPoints, goodScore, JOB_BOATSWAIN, personalSeed);
			GiveCaptainVirtualOfficerNoCash(chr, goodPerkPoints, badScore, JOB_DOCTOR, personalSeed);
			GiveCaptainVirtualOfficerNoCash(chr, goodPerkPoints, badScore, JOB_CARPENTER, personalSeed);
			GiveCaptainVirtualOfficerNoCash(chr, goodPerkPoints, badScore, JOB_TREASURER, personalSeed);
		}
		break;
		case "soldier":
		{
			GiveCaptainVirtualOfficerNoCash(chr, goodPerkPoints, goodScore, JOB_NAVIGATOR, personalSeed);
			GiveCaptainVirtualOfficerNoCash(chr, goodPerkPoints, goodScore, JOB_CANNONER, personalSeed);
			GiveCaptainVirtualOfficerNoCash(chr, goodPerkPoints, goodScore, JOB_BOATSWAIN, personalSeed);
			GiveCaptainVirtualOfficerNoCash(chr, goodPerkPoints, badScore, JOB_DOCTOR, personalSeed);
			GiveCaptainVirtualOfficerNoCash(chr, goodPerkPoints, badScore, JOB_CARPENTER, personalSeed);
			GiveCaptainVirtualOfficerNoCash(chr, goodPerkPoints, badScore, JOB_TREASURER, personalSeed);
		}
		break;
		case "quest":
		{
			GiveCaptainVirtualOfficerNoCash(chr, goodPerkPoints, goodScore, JOB_NAVIGATOR, personalSeed);
			GiveCaptainVirtualOfficerNoCash(chr, goodPerkPoints, goodScore, JOB_CANNONER, personalSeed);
			GiveCaptainVirtualOfficerNoCash(chr, goodPerkPoints, goodScore, JOB_BOATSWAIN, personalSeed);
			GiveCaptainVirtualOfficerNoCash(chr, goodPerkPoints, badScore, JOB_DOCTOR, personalSeed);
			GiveCaptainVirtualOfficerNoCash(chr, goodPerkPoints, badScore, JOB_CARPENTER, personalSeed);
			GiveCaptainVirtualOfficerNoCash(chr, goodPerkPoints, badScore, JOB_TREASURER, personalSeed);
		}
		break;
		case "governor":
		{
			GiveCaptainVirtualOfficerNoCash(chr, goodPerkPoints, goodScore, JOB_NAVIGATOR, personalSeed);
			GiveCaptainVirtualOfficerNoCash(chr, goodPerkPoints, goodScore, JOB_CANNONER, personalSeed);
			GiveCaptainVirtualOfficerNoCash(chr, goodPerkPoints, goodScore, JOB_BOATSWAIN, personalSeed);
			GiveCaptainVirtualOfficerNoCash(chr, goodPerkPoints, badScore, JOB_DOCTOR, personalSeed);
			GiveCaptainVirtualOfficerNoCash(chr, goodPerkPoints, badScore, JOB_CARPENTER, personalSeed);
			GiveCaptainVirtualOfficerNoCash(chr, goodPerkPoints, badScore, JOB_TREASURER, personalSeed);
		}
		break;
	}

	if (upNavy)
	{
		int needSkill = GetShipClassNavySkill(shipClass);
		GiveCaptainVirtualOfficerSkill(chr, SKILL_SAILING, score, needSkill+TagRandomSafe(5, personalSeed, SKILL_SAILING), "");
	}


	GiveNationFlagPerk(chr);
	if (shipClass < 5) SetCharacterPerkWithRequiredNoCash(chr, "Captain");
	CT_UpdateCashTables(chr);
}

void GiveNationFlagPerk(ref chr)
{
	switch (GetAttributeIntOrDefault(chr, "nation", PIRATE))
	{
		case ENGLAND: SetCharacterPerkNoCash(chr, "FlagEng", false); break;
		case FRANCE: SetCharacterPerkNoCash(chr, "FlagFra", false); break;
		case SPAIN: SetCharacterPerkNoCash(chr, "FlagSpa", false); break;
		case HOLLAND: SetCharacterPerkNoCash(chr, "FlagHol", false); break;
		case PIRATE: SetCharacterPerkNoCash(chr, "FlagPir", false); break;
	}
}

void GiveCaptainVirtualOfficerNoCash(ref chr, int perkPoints, int score, string job, string personalSeed)
{
	string skillName = GetSkillNameByJob(job);
	RemoveCaptainVirtualOfficersPerksNoCash(chr, job);
	GiveCaptainVirtualOfficerSkill(chr, skillName, score, -1, personalSeed);
	if (job == JOB_CANNONER) GiveCaptainVirtualOfficerSkill(chr, SKILL_CANNONS, score, -1, personalSeed); // исключение для канонира, там 2 скилла

	object perksTemplate;
	perksTemplate.seed = TagRandomSafe(2, personalSeed, job);
	FillPersonTemplate(&perksTemplate, job);
	aref perksList;
	makearef(perksList, perksTemplate.list);

	object chrPerks;
	int counter = 0;

	while (counter < 20)
	{
		if (perkPoints < 1) break;
		if (GetAttributesNum(&perksList) < 1) break;

		string perkName = GetAttributeName(GetAttributeN(&perksList, 0));
		string resultPerkName = GetPerkOrRequired(&chrPerks, perkName);
		int cost = GetPerkPrice(resultPerkName);
		if (cost > perkPoints) break;

		perkPoints -= cost;
		DeleteAttribute(&perksList, resultPerkName);
		chrPerks.(resultPerkName) = true;
		SetCharacterPerkFromOfficer(chr, resultPerkName, true);
		counter++;
	}
}

void GiveCaptainVirtualOfficerSkill(ref chr, string skillName, int score, int fixScore, string personalSeed)
{
	int currentValue = int(chr.skill.(skillName));
	int tempScore;
	if (fixScore > 0) tempScore = fixScore;
	else tempScore = iClamp(1, 100, int(float(score) * (0.9+TagFrandSafe(0.20, personalSeed, skillName))));
	if (currentValue < tempScore) SetChrModifier(chr, SKILL_TYPE + skillName, tempScore-currentValue, "officer");
}

void RemoveCaptainVirtualOfficersPerksNoCash(ref chr, string job)
{
	aref perks, perk;
	makearef(perks, chr.perks.list);

	int perksQty = GetAttributesNum(perks)-1;
	for (int i=perksQty; i > -1; i--)
	{
		aref charPerk = GetAttributeN(perks, i);
		string perkName = GetAttributeName(charPerk);
		if (!CheckAttribute(charPerk, "fromOfficer")) continue;
		if (GetPerkJob(perkName) != job) continue;

		DelCharacterPerkNoCash(chr, perkName);
	}
}

void RemoveCaptainOfficers(ref chr)
{
	RemoveChrModifier(chr, "officer");
	DeleteAttribute(chr, "personality.HasCrew");
	aref perks, perk;
	makearef(perks, chr.perks.list);
		int perksQty = GetAttributesNum(perks)-1;
	for (int i=perksQty; i > -1; i--)
	{
		aref charPerk = GetAttributeN(perks, i);
		string perkName = GetAttributeName(charPerk);
		if (!CheckAttribute(charPerk, "fromOfficer")) continue;

		DelCharacterPerkNoCash(chr, perkName);
	}

	CT_UpdateCashTables(chr);
}