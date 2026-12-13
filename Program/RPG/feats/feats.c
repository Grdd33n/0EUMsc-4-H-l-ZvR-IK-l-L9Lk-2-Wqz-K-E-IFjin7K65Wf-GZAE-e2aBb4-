#include "characters\RPG\feats\feats.h"
#include "characters\RPG\feats\callbacks.c"
#include "characters\RPG\feats\effects.c"

object Feats;

extern void ExternInitFeats();

void InitFeats()
{
	if (!LoadSegment("characters\RPG\feats\init.c")) return;

	ExternInitFeats();
	UnloadSegment("characters\RPG\feats\init.c");
}

bool HasTrait(ref chr, string traitName)
{
	return GetTrait(chr) == traitName;
}

bool HasHobby(ref chr, string hobbyName)
{
	return GetHobby(chr) == hobbyName;
}

string GetTrait(ref chr)
{
	return GetAttributeOrDefault(chr, "personality." + FEAT_TYPE_TRAIT, "");
}

string GetHobby(ref chr)
{
	return GetAttributeOrDefault(chr, "personality." + FEAT_TYPE_HOBBY, "");
}

aref GetFeat(string featName)
{
	return GetAref(&Feats, "list." + featName);
}

void SetFeat(ref chr, string featType, string featName, bool forceCash = false, bool forceOverride = false)
{
	if (!forceOverride && CheckAttributeHasValue(chr, "personality." + featType)) return;

	chr.personality.(featType) = featName;
	aref table = CT_GetTable(chr, CT_STATIC);
	aref feat = GetAref(&Feats, "list." + featName);
	MergeAllModifiers(&table, &feat, "feat_" + featName);

	if (forceCash) CT_UpdateCashTables(chr);
}

string GetFeatName(string featName, ref chr = nullptr)
{
	object ctx;
	ctx.sex = chr == nullptr ? "man" : chr.sex;
	return DLG_Convert("feat_" + featName, "personality.txt", &ctx);
}

string GetFeatDescribe(string featName, ref chr = nullptr, bool description = true, bool effects = true)
{
	object ctx;
	ctx.sex = chr == nullptr ? "man" : chr.sex;

	string res = "";
	if (description) res += DLG_Convert("feat_descr_" + featName, "personality.txt", &ctx);
	if (!effects) return res;

	if (description) res += "\n";
	res += DLG_Convert("feat_effects_" + featName, "personality.txt", &ctx);
	return res;
}