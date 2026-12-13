// Здесь оставлены старые названия методов, чтобы пока не заменять их во всех использующих скиллы местах

float GetCharacterSkillToOld(ref _refCharacter, string skillName)
{
	return float(GetSkillAfterPenalty(_refCharacter, &skillName) / SKILL_TO_OLD);
}

float GetSkillAfterPenaltyToOld(ref chr, string skillName)
{
	return (GetSkillAfterPenalty(chr, &skillName) / SKILL_TO_OLD);
}

// по имени скила вернуть значение
int GetSkillValue(ref chr, string type, string skillName)
{
	if (CheckAttribute(chr, type + "." + skillName))
	{
		return int(chr.(type).(skillName));
	}
	return 0;
}
