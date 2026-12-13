#include "characters\RPG\_old_alias.c"

// Получить базовый уровень скилла без бонусов
int GetSkillBase(ref chr, kstring skillName)
{
	return chr.(SKILL_TYPE + skillName)$int(0);
}

// Получить уровень скилла со шмотками и эффектами, но без офицеров и штрафа от навигации
int GetSkillWithEffects(ref chr, string skillName)
{
	if (!LAi_IsArmed(chr)) return GetSkillBase(chr, skillName);

	int skillValue;
	string modifierName = SKILL_TYPE + skillName;
	if (!CheckAttribute(chr, "ct." + CT_COMMON + "." + modifierName)) CT_UpdateCommonTable(chr);
	if (IsMainCharacter(chr) && isShipTypeSkill(skillName)) 
	{
		skillValue = CT_GetInt(chr, CT_COMMON, modifierName + ".officer.backup");
	}
	else skillValue = CT_GetInt(chr, CT_COMMON, modifierName);

	skillValue += GetStatusIntValue(chr, skillName);
	return iClamp(1, SKILL_MAX, skillValue);
}

// Получить уровень скилла с учётом офицеров
int GetSkillWithOfficer(ref chr, string skillName)
{
	string modifierName = SKILL_TYPE + skillName;
	if (!CheckAttribute(chr, "ct." + CT_COMMON + "." + modifierName)) CT_UpdateCommonTable(chr);
	int skillValue = CT_GetInt(chr, CT_COMMON, &modifierName) + GetStatusIntValue(chr, &skillName);
	return iClamp(1, SKILL_MAX, skillValue);
}

int GetSkillWithOfficerKS(ref chr, kstring skillName)
{
	string modifierName = SKILL_TYPE + string(skillName);
	kstring ksModNaame = kstring(modifierName);
	aref arAttr = chr.ct.(kstring(CT_COMMON) + ksModNaame)$aref;
	if (!arAttr)
	{
		CT_UpdateCommonTable(chr);
		arAttr = chr.ct.(kstring(CT_COMMON) + ksModNaame)$aref;
	}
	int skillValue = arAttr$int(0) + GetStatusIntValue(chr, skillName);
	return iClamp(1, SKILL_MAX, skillValue);
}

// Получить уровень скилла с учётом офицеров и штрафом от навигации
int GetSkillAfterPenalty(ref chr, string skillName)
{
	if (!LAi_IsArmed(chr)) return GetSkillBase(chr, &skillName);

	int skillValue = GetSkillWithOfficer(chr, &skillName);
	skillValue -= chr.ct.com.navyPenaltySkill$int(0);
	return iClamp(1, SKILL_MAX, skillValue);
}

int GetSkillAfterPenaltyKS(ref chr, kstring skillName)
{
	if (!LAi_IsArmed(chr)) return GetSkillBase(chr, skillName);

	int skillValue = GetSkillWithOfficerKS(chr, &skillName);
	skillValue -= chr.ct.com.navyPenaltySkill$int(0);
	return iClamp(1, SKILL_MAX, skillValue);
}

void SetSelfSkill(ref _refCharacter, int _fl, int _f, int _fh, int _p, int _fr)
{
	_refCharacter.Skill.FencingL      = _fl;
	_refCharacter.Skill.FencingS      = _f;
	_refCharacter.Skill.FencingH      = _fh;
	_refCharacter.Skill.Pistol        = _p;
}

void SetShipSkill(ref _refCharacter, int _ld, int _cr, int _ac, int _cn, int _sl, int _re, int _gr, int _de, int _sn)
{
	_refCharacter.Skill.Leadership = _ld;
	_refCharacter.Skill.Commerce   = _cr;
	_refCharacter.Skill.Cannons    = _cn;
	_refCharacter.Skill.Sailing    = _sl;
	_refCharacter.Skill.Repair     = _re;
	_refCharacter.Skill.Grappling  = _gr;
	_refCharacter.Skill.Defence    = _de;
	_refCharacter.Skill.Sneak      = _sn;
}

void SetOrderedSkillsSelf(ref chr, int s1, int s2, int s3, int s4, int s5, int s6)
{
	SetAttribute(chr, "skill." + SKILL_LEADERSHIP, s1);
	SetAttribute(chr, "skill." + SKILL_F_LIGHT, s2);
	SetAttribute(chr, "skill." + SKILL_FENCING, s3);
	SetAttribute(chr, "skill." + SKILL_F_HEAVY, s4);
	SetAttribute(chr, "skill." + SKILL_PISTOL, s5);
	SetAttribute(chr, "skill." + SKILL_SNEAK, s6);
}

void SetOrderedSkillsShip(ref chr, int s1, int s2, int s3, int s4, int s5, int s6)
{
	SetAttribute(chr, "skill." + SKILL_SAILING, s1);
	SetAttribute(chr, "skill." + SKILL_CANNONS, s2);
	SetAttribute(chr, "skill." + SKILL_GRAPPLING, s3);
	SetAttribute(chr, "skill." + SKILL_DEFENCE, s4);
	SetAttribute(chr, "skill." + SKILL_REPAIR, s5);
	SetAttribute(chr, "skill." + SKILL_COMMERCE, s6);
}