// Плавно скрывает персонажа; duration в секундах, 0 — мгновенно.
native bool CharacterVisual_FadeOut(ref character, float duration);
native string CharacterVisual_SkinOwner(string id, string heroModels);
native string CharacterVisual_CostumeSkinItem(string characterId, string equippedItem);
native string CharacterVisual_SkinCatalogueDirectory(bool item, string ownerId, string costumeItem);
native string CharacterVisual_SkinName(bool item, string ownerId, string costumeItem, string id, string model, string language);

// Плавно показывает персонажа, прерывая скрытие с текущей прозрачности.
native bool CharacterVisual_FadeIn(ref character, float duration);

native bool CharacterVisual_InitOutfitPreview(ref body, ref attachments, string characterId, string costumeItem, string model, string animation,
    string hatItem, string hat, string skin, string hatSkin, float x, float y, float z, float angle);
native bool CharacterVisual_SetOutfitPreviewSkin(ref preview, bool item, string ownerId, string costumeItem, string model, string skin);

#libriary "ScriptCharacterVisualLibrary"
