#define FULLSCREEN_ANNOUNCEMENT_LAYER 100
#define ANNOUNCEMENT_ATLAS "ANNOUNCEMENT_ICONS"
#define ANNOUNCEMENT_LAUREL_NONE 0
#define ANNOUNCEMENT_LAUREL_SILVER 1
#define ANNOUNCEMENT_LAUREL_GOLD 2
#define ANNOUNCEMENT_SILVER_RANK 10
#define ANNOUNCEMENT_GOLD_RANK 20
#define ANNOUNCEMENT_READ_TIME 6.0
#define ANNOUNCEMENT_GAP 0.20
#define ANNOUNCEMENT_ART_SIZE 210.0
#define ANNOUNCEMENT_EMBLEM_RATIO 0.76
#define ANNOUNCEMENT_CALIBRATION_SCALE 0.75
#define ANNOUNCEMENT_ART_ENTRANCE 0.68
#define ANNOUNCEMENT_EMBLEM_PEAK 0.33
#define ANNOUNCEMENT_EMBLEM_SETTLE 0.53
#define ANNOUNCEMENT_TITLE_IN 0.13
#define ANNOUNCEMENT_DETAILS_IN 0.58
#define ANNOUNCEMENT_DETAILS_STAGGER 0.16
#define ANNOUNCEMENT_DETAILS_SLIDE 0.23
#define ANNOUNCEMENT_DETAILS_SETTLE 0.13
#define ANNOUNCEMENT_DETAILS_ACCENT_END 0.46
#define ANNOUNCEMENT_FADE_OUT 0.5
#define ANNOUNCEMENT_IMAGE_COLOR 0xFF808080
#define ANNOUNCEMENT_TITLE_MAX_WIDTH 468.0
#define ANNOUNCEMENT_TITLE_SHADOW_COLOR 0xE01B0F08
#define ANNOUNCEMENT_DETAIL_OPACITY 220
#define ANNOUNCEMENT_DETAIL_FIRE_OPACITY 115
#define ANNOUNCEMENT_DETAIL_FIRE_FLASH 96
#define ANNOUNCEMENT_TEXT_COLOR 0xFFEBDB9C
#define ANNOUNCEMENT_ALERT_TEXT_COLOR 0xFFFFA28B
#define ANNOUNCEMENT_MAX_DETAIL_LINES 3
#define FULLSCREEN_ANNOUNCEMENT_SOUND "interface\announcement_scandalous.wav"
#define ANNOUNCEMENT_ATLAS_TEXTURE "interfaces\le\battle_interface\announcement_icons.dds"
#define ANNOUNCEMENT_SILVER_ATLAS_LEFT 4.5
#define ANNOUNCEMENT_SILVER_ATLAS_TOP 4.5
#define ANNOUNCEMENT_SILVER_ATLAS_SIZE 255.0
#define ANNOUNCEMENT_ATLAS_WIDTH 1320.0
#define ANNOUNCEMENT_ATLAS_HEIGHT 1056.0
#define ANNOUNCEMENT_SHEEN_BANDS 3
#define ANNOUNCEMENT_FIRE_TEXTURE "interfaces\le\TextureSequence\particles.tga"
#define ANNOUNCEMENT_FIRE_COLUMNS 8
#define ANNOUNCEMENT_FIRE_ROWS 32
#define ANNOUNCEMENT_FIRE_FRAME_TIME 0.030

object FullscreenAnnouncements;
object FullscreenAnnouncementEvent;
int FullscreenAnnouncementEventDepth = 0;

void InitFullscreenAnnouncements()
{
	if (FullscreenAnnouncements.version$int(0) != 1)
	{
		DeleteAttribute(&FullscreenAnnouncements, "");
		FullscreenAnnouncements.version = 1;
	}

	aref ui = touchattr(FullscreenAnnouncements.ui);
	ui.layer = FULLSCREEN_ANNOUNCEMENT_LAYER;
	ui.visible = false;
	FullscreenAnnouncements.layoutWidth = 0;
	UIGroup_Unregister("fullscreen_announcement_main");
	UIGroup_Register("fullscreen_announcement_main", ui, UI_GROUP_LOG, UI_GROUP_FRAME);

	if (FullscreenAnnouncements.read$int(0) < FullscreenAnnouncements.write$int(0))
		SetEventHandler("frame", "FullscreenAnnouncement_Update", 0);
}

void Announcement_Push(ref card)
{
	if ("ui.layer" !in &FullscreenAnnouncements)
		InitFullscreenAnnouncements();

	int personal = card.personalPoints$int(0);
	int ship = card.shipPoints$int(0);
	if (card.abilityPoints$bool(false))
	{
		int points = personal + ship;
		string titleKey = points == 1 ? "Announcement_AbilityPoint" : "Announcement_AbilityPoints";
		card.title = DLG_Convert(titleKey, "Notification.txt");
	}
	card.details = Announcement_AppendPointResults(card.details, personal, ship);

	int writeIndex = FullscreenAnnouncements.write$int(0);
	string slot = "item_" + writeIndex;
	CopyAttributes(touchattr(FullscreenAnnouncements.pending.(slot)), card);
	FullscreenAnnouncements.write = writeIndex + 1;
	if (writeIndex == FullscreenAnnouncements.read$int(0))
		SetEventHandler("frame", "FullscreenAnnouncement_Update", 0);
}

// Карточки FIFO. Только явно связанные синхронные результаты объединяются в событие.
// Позиционный параметр звука сохранён для совместимости старых скриптов.
// duration задаёт время чтения после появления карточки. 0.0 использует стандартное время.
void Announcement_Queue(string title, string details, string picture, string value = "", int laurel = ANNOUNCEMENT_LAUREL_NONE,
	string unusedSound = "", float duration = 0.0, bool alert = false, int priority = 0, string summary = "",
	int personalPoints = 0, int shipPoints = 0, bool abilityPoints = false, string subtitle = "", string mergedDetails = "")
{
	object card;
	card.title = title;
	card.details = details;
	card.picture = picture;
	card.value = value;
	card.laurel = laurel;
	card.duration = func_fmax(duration, ANNOUNCEMENT_READ_TIME);
	card.alert = alert;
	if (subtitle != "") card.subtitle = subtitle;
	if (personalPoints > 0) card.personalPoints = personalPoints;
	if (shipPoints > 0) card.shipPoints = shipPoints;
	if (abilityPoints) card.abilityPoints = true;
	if (FullscreenAnnouncementEventDepth == 0 || priority <= 0)
	{
		Announcement_Push(&card);
		return;
	}
	card.priority = priority;
	card.summary = summary;
	if (mergedDetails != "") card.mergedDetails = mergedDetails;
	string slot = "item_" + @FullscreenAnnouncementEvent;
	CopyAttributes(touchattr(FullscreenAnnouncementEvent.(slot)), &card);
}

void Announcement_BeginEvent()
{
	if (FullscreenAnnouncementEventDepth == 0) DeleteAttribute(&FullscreenAnnouncementEvent, "");
	FullscreenAnnouncementEventDepth++;
}

void Announcement_AddDetail(ref rows, string line)
{
	if (line == "") return;
	for (aref row: rows)
		if (string(row) == line) return;
	string slot = "line_" + @rows;
	rows.(slot) = line;
}

void Announcement_CollectDetails(ref rows, string details)
{
	int start = 0;
	int separator = FindSubStr(details, " | ", start);
	while (separator >= 0)
	{
		if (separator > start)
			Announcement_AddDetail(rows, strcut(details, start, separator - 1));
		start = separator + 3;
		separator = FindSubStr(details, " | ", start);
	}
	if (start < strlen(details))
		Announcement_AddDetail(rows, strcut(details, start, strlen(details) - 1));
}

void Announcement_EndEvent()
{
	if (FullscreenAnnouncementEventDepth <= 0) return;
	FullscreenAnnouncementEventDepth--;
	if (FullscreenAnnouncementEventDepth > 0) return;

	int primaryPriority = 0;
	string primaryName = "";
	int personalPoints = 0;
	int shipPoints = 0;
	for (string slot, aref card: &FullscreenAnnouncementEvent)
	{
		personalPoints += card.personalPoints$int(0);
		shipPoints += card.shipPoints$int(0);
		int priority = int(card.priority);
		if (priority <= primaryPriority) continue;
		primaryPriority = priority;
		primaryName = slot;
	}
	if (primaryName == "") return;

	aref primary = touchattr(FullscreenAnnouncementEvent.(primaryName));
	object rows;
	Announcement_CollectDetails(&rows, primary.details);
	int relatedPriority = primaryPriority;
	while (relatedPriority > 0)
	{
		int nextPriority = 0;
		for (string slot, aref related: &FullscreenAnnouncementEvent)
		{
			int priority = int(related.priority);
			if (priority < relatedPriority && priority > nextPriority) nextPriority = priority;
			if (priority != relatedPriority || slot == primaryName) continue;

			string mergedDetails = related.mergedDetails$string("");
			if (mergedDetails != "")
			{
				Announcement_CollectDetails(&rows, mergedDetails);
				continue;
			}
			string summary = related.summary;
			string details = related.details;
			if (summary == "" && details == "") summary = related.title;
			Announcement_CollectDetails(&rows, summary);
			Announcement_CollectDetails(&rows, details);
		}
		relatedPriority = nextPriority;
	}
	string details = "";
	for (aref row: &rows)
	{
		if (details != "") details += " | ";
		details += string(row);
	}
	primary.details = details;
	if (personalPoints > 0) primary.personalPoints = personalPoints;
	if (shipPoints > 0) primary.shipPoints = shipPoints;
	Announcement_Push(&primary);
	DeleteAttribute(&FullscreenAnnouncementEvent, "");
}

int Announcement_PlaySound()
{
	return PlayStereoSound(FULLSCREEN_ANNOUNCEMENT_SOUND);
}

string Announcement_AppendLevelResult(string details, string key, string value)
{
	object context;
	context.value = value;
	if (details != "")
		details += " | ";
	return details + DLG_Convert(key, "Notification.txt", &context);
}

string Announcement_AppendPointResults(string details, int personal, int ship)
{
	if (personal > 0)
		details = Announcement_AppendLevelResult(details, "Announcement_PersonalPoints", ToHumanModifier(personal));
	if (ship > 0)
		details = Announcement_AppendLevelResult(details, "Announcement_ShipPoints", ToHumanModifier(ship));
	return details;
}

int Announcement_RankLaurel(int rank)
{
	if (rank >= ANNOUNCEMENT_GOLD_RANK) return ANNOUNCEMENT_LAUREL_GOLD;
	if (rank >= ANNOUNCEMENT_SILVER_RANK) return ANNOUNCEMENT_LAUREL_SILVER;
	return ANNOUNCEMENT_LAUREL_NONE;
}

string Announcement_HeroPortrait(int faceId)
{
	switch (faceId)
	{
		case 201: return "PortraitCharles";
		case 202: return "PortraitWilly";
		case 203: return "PortraitDiego";
	}
	return "Star";
}

void Announcement_LevelUp(int rank, float health, float energy, int personal, int ship = 0, string picture = "")
{
	string details = "";
	int roundedHealth = int(health + 0.5);
	int roundedEnergy = int(energy + 0.5);
	if (roundedHealth > 0)
		details = Announcement_AppendLevelResult(details, "Announcement_LevelHealth", ToHumanModifier(roundedHealth));
	if (roundedEnergy > 0)
		details = Announcement_AppendLevelResult(details, "Announcement_LevelEnergy", ToHumanModifier(roundedEnergy));

	object context;
	context.rank = rank;
	string title = DLG_Convert("Announcement_LevelUp", "Notification.txt", &context);
	if (picture == "") picture = Announcement_HeroPortrait(int(pchar.FaceId));
	Announcement_Queue(title, details, picture, "",
		Announcement_RankLaurel(rank), "", 0.0, false, 50, title, personal, ship);
}

void Announcement_AbilityPoints(int rank, int personal, int ship, string source = "")
{
	if (personal <= 0 && ship <= 0) return;
	Announcement_Queue("", source, "Star", "", Announcement_RankLaurel(rank),
		"", 0.0, false, 10, "", personal, ship, true);
}

void Announcement_PirateThreat(int threat)
{
	int laurel = ANNOUNCEMENT_LAUREL_NONE;
	if (threat >= 3) laurel = ANNOUNCEMENT_LAUREL_SILVER;
	if (threat >= 5) laurel = ANNOUNCEMENT_LAUREL_GOLD;
	object context;
	context.value = threat;
	Announcement_Queue(DLG_Convert("Announcement_PirateThreat", "Notification.txt"),
		DLG_Convert("Announcement_NationThreat", "Notification.txt", &context),
		"BadgePirates", "", laurel);
}

bool Announcement_CanShow()
{
	return !bMainMenu && !bGameMenuStart && !dialogRun && !InterfaceStates.Launched$bool(false)
		&& !questMovieIsLockPlayerCtrl && !IsCinematicCameraPlaying()
		&& !bSeaReloadStarted && !IsEntity(&reload_fader)
		&& !Character_IsInteractionTransitionLocked(pchar)
		&& !Announcements.active$bool(false) && Announcements.pending.count$int(0) == 0;
}

void Announcement_Picture(aref image, string groupName, string picture, string pos, int priority)
{
	image.group = groupName;
	image.picture = picture;
	image.pos = pos;
	image.priority = priority;
}

void Announcement_Label(aref label, string text, string font, string pos, float scale, int color)
{
	label.text = text;
	label.font = font;
	label.align = "center";
	label.valign = "center";
	label.adaptive = true;
	label.scale = scale;
	label.color = color;
	label.pos = pos;
}

bool Announcement_FormatDetails(string details, ref lines)
{
	if (details == "") return false;
	bool hasMarkup = FindSubStr(details, "[", 0) >= 0;
	string separator = hasMarkup ? " " : " | ";
	DLG_ReplaceAllMatches(&details, `\r\n`, separator);
	DLG_ReplaceAllMatches(&details, `\r`, separator);
	DLG_ReplaceAllMatches(&details, `\n`, separator);
	DLG_ReplaceAllMatches(&details, "\r\n", separator);
	DLG_ReplaceAllMatches(&details, "\r", separator);
	DLG_ReplaceAllMatches(&details, "\n", separator);
	object rows;
	if (hasMarkup) Announcement_AddDetail(&rows, details);
	else Announcement_CollectDetails(&rows, details);
	int index = 0;
	string lastName = "line_" + (ANNOUNCEMENT_MAX_DETAIL_LINES - 1);
	for (aref row: &rows)
	{
		if (index >= ANNOUNCEMENT_MAX_DETAIL_LINES)
		{
			lines.(lastName) = string(lines.(lastName)) + " | " + string(row);
		}
		else
		{
			string name = "line_" + index;
			lines.(name) = string(row);
		}
		index++;
	}
	return index > ANNOUNCEMENT_MAX_DETAIL_LINES;
}

string Announcement_AccentDetails(string details, int textColor, ref baseDetails)
{
	// Теги могут содержать картинки. Слой подсветки рисует только числа в обычном тексте.
	if (FindSubStr(details, "[", 0) >= 0) return "";
	int length = strlen(details);
	int copied = 0;
	string base = "";
	string accent = "";
	string baseColor = "255," + ((textColor >> 16) & 255) + "," + ((textColor >> 8) & 255) + "," + (textColor & 255);
	for (int i = 0; i + 1 < length; i++)
	{
		string sign = GetSymbol(details, i);
		if (sign != "+" && sign != "-" && sign != "−") continue;
		if (!IsDigit(details, i + 1)) continue;
		if (i > 0)
		{
			string previous = GetSymbol(details, i - 1);
			if (previous != " " && previous != " " && previous != " " && previous != "\n" && previous != "(") continue;
		}

		int end = i + 2;
		while (end < length)
		{
			string symbol = GetSymbol(details, end);
			if (!IsDigit(details, end) && !((symbol == "." || symbol == ",") && end + 1 < length && IsDigit(details, end + 1))) break;
			end++;
		}
		string prefix = copied < i ? strcut(details, copied, i - 1) : "";
		string number = strcut(details, i, end - 1);
		base += prefix + RT_ColorEx(number, baseColor);
		accent += prefix + RT_ColorEx(number, "255,255,250,211");
		copied = end;
		i = end - 1;
	}
	if (copied == 0) return "";
	// Одинаковое дробление на цветовые участки исключает разное округление ширины глифов.
	string suffix = copied < length ? strcut(details, copied, length - 1) : "";
	baseDetails = base + suffix;
	return accent + suffix;
}

string Announcement_SilverUV(float left, float right)
{
	float startU = (ANNOUNCEMENT_SILVER_ATLAS_LEFT + ANNOUNCEMENT_SILVER_ATLAS_SIZE * left) / ANNOUNCEMENT_ATLAS_WIDTH;
	float endU = (ANNOUNCEMENT_SILVER_ATLAS_LEFT + ANNOUNCEMENT_SILVER_ATLAS_SIZE * right) / ANNOUNCEMENT_ATLAS_WIDTH;
	return fts(startU, 6) + "," + fts(ANNOUNCEMENT_SILVER_ATLAS_TOP / ANNOUNCEMENT_ATLAS_HEIGHT, 6) + "," + fts(endU, 6)
		+ "," + fts((ANNOUNCEMENT_SILVER_ATLAS_TOP + ANNOUNCEMENT_SILVER_ATLAS_SIZE) / ANNOUNCEMENT_ATLAS_HEIGHT, 6);
}

string Announcement_DetailPanelUV(float crop)
{
	// LE_ICONS / tabbutton. Смещаем UV вместе с отсечением верхней части панели.
	return fts(44.5 / 1024.0, 6) + "," + fts((743.5 + 63.0 * crop) / 1024.0, 6)
		+ "," + fts(299.5 / 1024.0, 6) + "," + fts(806.5 / 1024.0, 6);
}

string Announcement_DetailFireUV(int frame, float crop)
{
	// PARTICLES из TextureSequence.ini, кадры 512×64. Срез остаётся внутри текущего кадра.
	int column = frame % ANNOUNCEMENT_FIRE_COLUMNS;
	int row = frame / ANNOUNCEMENT_FIRE_COLUMNS;
	float u = (column + 0.5 / 512.0) / ANNOUNCEMENT_FIRE_COLUMNS;
	float v = (row + (0.5 + 63.0 * crop) / 64.0) / ANNOUNCEMENT_FIRE_ROWS;
	float right = (column + 511.5 / 512.0) / ANNOUNCEMENT_FIRE_COLUMNS;
	float bottom = (row + 63.5 / 64.0) / ANNOUNCEMENT_FIRE_ROWS;
	return fts(u, 6) + "," + fts(v, 6) + "," + fts(right, 6) + "," + fts(bottom, 6);
}

int Announcement_EmblemOffsetY(string picture, int laurel, float ratio)
{
	int offsetY = picture == "Order" ? int(2.0 * ratio + 0.5) : 0;
	if (laurel == ANNOUNCEMENT_LAUREL_NONE) return offsetY;

	// Поправки в пикселях, подобранные при 2560×1440.
	int calibratedLift = 5;
	if (picture == "Star") calibratedLift = laurel == ANNOUNCEMENT_LAUREL_GOLD ? 24 : 23;
	else if (picture == "Order" || picture == "Heart") calibratedLift = 18;
	else if (picture == "BadgePirates") calibratedLift = 22;
	else if (IsStrLeft(picture, "Flag")) calibratedLift = 20;
	else if (IsStrLeft(picture, "Badge"))
	{
		offsetY = int(4.0 * ratio + 0.5);
		calibratedLift = 17;
	}
	else if (picture == "Book") calibratedLift = 23;

	float calibrationScale = ratio * ANNOUNCEMENT_CALIBRATION_SCALE;
	return offsetY + int(calibratedLift * calibrationScale + 0.5);
}

int Announcement_EmblemOffsetX(string picture, int laurel, float ratio)
{
	if (laurel == ANNOUNCEMENT_LAUREL_NONE) return 0;

	bool gold = laurel == ANNOUNCEMENT_LAUREL_GOLD;
	int calibratedShift = 0;
	switch (picture)
	{
		case "Heart": calibratedShift = gold ? 2 : 5; break;
		case "BadgePirates":
		case "FlagSpain": calibratedShift = 5; break;
		case "BadgeEngland": calibratedShift = 3; break;
		case "BadgeSpain": calibratedShift = gold ? 0 : 3; break;
		case "Book": calibratedShift = 7; break;
		case "BadgeFrance": calibratedShift = 4; break;
		case "FlagEngland": calibratedShift = 9; break;
		case "FlagHolland": calibratedShift = gold ? 11 : 13; break;
		case "FlagFrance": calibratedShift = 7; break;
	}

	float calibrationScale = ratio * ANNOUNCEMENT_CALIBRATION_SCALE;
	return int(calibratedShift * calibrationScale + 0.5);
}

bool FullscreenAnnouncement_Layout(aref item, int width, int height)
{
	aref ui = touchattr(FullscreenAnnouncements.ui);
	float ratio = float(width) / 1920.0;
	if (float(height) / 1080.0 < ratio)
		ratio = float(height) / 1080.0;

	int center = (int(showWindow.left) + int(showWindow.right)) / 2;
	int top = showWindow.hudTop$int(0) + int(20.0 * ratio);
	int artSize = int(ANNOUNCEMENT_ART_SIZE * ratio);
	int artX = center - artSize / 2;
	int laurel = item.laurel$int(ANNOUNCEMENT_LAUREL_NONE);
	bool isPortrait = IsStrLeft(item.picture, "Portrait");
	float emblemRatio = ANNOUNCEMENT_EMBLEM_RATIO;
	if (laurel == ANNOUNCEMENT_LAUREL_NONE && isPortrait)
		emblemRatio = 0.92;
	int emblemSize = int(artSize * emblemRatio);
	int emblemOffsetX = Announcement_EmblemOffsetX(item.picture, laurel, ratio);
	int emblemX = center - emblemSize / 2 + emblemOffsetX;
	int emblemOffsetY = Announcement_EmblemOffsetY(item.picture, laurel, ratio);
	int emblemY = top + (artSize - emblemSize) / 2 - emblemOffsetY;
	string emblemBox = GetPosString(emblemX, emblemY, emblemX + emblemSize, emblemY + emblemSize);
	Announcement_Picture(touchattr(ui.images.emblem), ANNOUNCEMENT_ATLAS, item.picture, emblemBox, 2);
	if (laurel == ANNOUNCEMENT_LAUREL_NONE)
		DeleteAttribute(ui, "images.laurel");
	else
	{
		string artBox = GetPosString(artX, top, artX + artSize, top + artSize);
		string laurelPicture = laurel == ANNOUNCEMENT_LAUREL_GOLD ? "LaurelGold" : "LaurelSilver";
		Announcement_Picture(touchattr(ui.images.laurel), ANNOUNCEMENT_ATLAS, laurelPicture, artBox, 3);
	}
	if (laurel == ANNOUNCEMENT_LAUREL_GOLD)
	{
		int haloSize = int(artSize * 1.22);
		int haloX = center - haloSize / 2;
		int haloY = top + (artSize - haloSize) / 2;
		Announcement_Picture(touchattr(ui.images.halo), "LE_ICONS", "glow1", GetPosString(haloX, haloY, haloX + haloSize, haloY + haloSize), 1);
	}
	else DeleteAttribute(ui, "images.halo");
	for (int band = 0; band < ANNOUNCEMENT_SHEEN_BANDS; band++)
	{
		string bandName = "sheen_" + band;
		if (laurel != ANNOUNCEMENT_LAUREL_SILVER)
		{
			DeleteAttribute(ui, "images." + bandName);
			continue;
		}
		aref sheen = touchattr(ui.images.(bandName));
		sheen.texture = ANNOUNCEMENT_ATLAS_TEXTURE;
		sheen.priority = 4;
		sheen.color = 0;
		sheen.uv = Announcement_SilverUV(0.0, 1.0);
		sheen.pos = GetPosString(artX, top, artX + artSize, top + artSize);
	}

	int detailMaxWidth = int(width * 0.20);
	int pad = int(18.0 * ratio);
	int titleTop = top + int(187.0 * ratio);
	int titleBottom = titleTop + int(56.0 * ratio);
	float titleScale = 1.68 * ratio;
	float detailScale = 1.18 * ratio;
	object details;
	if (Announcement_FormatDetails(item.details, &details))
		detailMaxWidth = func_max(detailMaxWidth, int(540.0 * ratio));
	int detailMaxTextWidth = detailMaxWidth - 2 * pad;
	int detailLines = @details;
	int titleWidth = GetRichTextWidth(item.title, "interface_normal_bold", titleScale);
	int detailWidth = 0;
	if (titleWidth < 0) return false;
	for (aref detail: &details)
	{
		int widthPx = GetRichTextWidth(string(detail), "interface_normal", detailScale);
		if (widthPx < 0) return false;
		detail.width = widthPx;
		detailWidth = func_max(detailWidth, widthPx);
	}

	int titleMaxTextWidth = int(ANNOUNCEMENT_TITLE_MAX_WIDTH * ratio);
	if (titleWidth > titleMaxTextWidth)
	{
		titleScale *= float(titleMaxTextWidth) / titleWidth;
		titleWidth = titleMaxTextWidth;
	}
	int titleTextHalfWidth = (titleWidth + 1) / 2 + pad;
	// CharHeight для interface_normal_bold уже учитывает pcscale из fonts.ini.
	string language = LanguageGetLanguage();
	int titleFontHeight = 37;
	int detailFontHeight = 19;
	if (language == "chinese" || language == "korean" || language == "japanese")
	{
		titleFontHeight = 31;
		detailFontHeight = 16;
	}
	int titleLineStep = int(titleFontHeight * titleScale);
	int titleBoxPad = func_max(0, (titleLineStep - (titleBottom - titleTop) + 1) / 2);
	int titleLeft = center - titleTextHalfWidth;
	int titleRight = center + titleTextHalfWidth;
	string titleBox = GetPosString(titleLeft, titleTop - titleBoxPad, titleRight, titleBottom + titleBoxPad);
	int detailTextColor = item.alert$bool(false) ? ANNOUNCEMENT_ALERT_TEXT_COLOR : ANNOUNCEMENT_TEXT_COLOR;
	DeleteAttribute(ui, "images.detailBack");
	DeleteAttribute(ui, "images.titleBack");
	if ("richtexts.titleShadow" !in ui) DeleteAttribute(ui, "richtexts.title");
	int shadowOffset = func_max(1, int(2.0 * ratio + 0.5));
	string shadowBox = GetPosString(titleLeft + shadowOffset, titleTop - titleBoxPad + shadowOffset,
		titleRight + shadowOffset, titleBottom + titleBoxPad + shadowOffset);
	string shadowText = FindSubStr(item.title, "[", 0) < 0 ? item.title : "";
	aref titleShadow = touchattr(ui.richtexts.titleShadow);
	Announcement_Label(titleShadow, shadowText, "interface_normal_bold", shadowBox, titleScale, ANNOUNCEMENT_TITLE_SHADOW_COLOR);
	titleShadow.lineStep = titleLineStep;
	aref titleLabel = touchattr(ui.richtexts.title);
	Announcement_Label(titleLabel, item.title, "interface_normal_bold", titleBox, titleScale, ANNOUNCEMENT_TEXT_COLOR);
	titleLabel.lineStep = titleLineStep;
	int detailsTop = titleBottom;
	string subtitle = item.subtitle$string("");
	if (subtitle != "")
	{
		float subtitleScale = 1.18 * ratio;
		int subtitleWidth = GetRichTextWidth(subtitle, "interface_normal_bold", subtitleScale);
		if (subtitleWidth < 0) return false;
		if (subtitleWidth > titleMaxTextWidth)
		{
			subtitleScale *= float(titleMaxTextWidth) / subtitleWidth;
			subtitleWidth = titleMaxTextWidth;
		}
		int subtitleLineStep = int(titleFontHeight * subtitleScale);
		int subtitleHalfWidth = (subtitleWidth + 1) / 2 + pad;
		int subtitleLeft = center - subtitleHalfWidth;
		int subtitleRight = center + subtitleHalfWidth;
		int subtitleTop = titleBottom + titleBoxPad + int(2.0 * ratio);
		detailsTop = subtitleTop + subtitleLineStep;
		aref subtitleShadow = touchattr(ui.richtexts.subtitleShadow);
		string subtitleShadowBox = GetPosString(subtitleLeft + shadowOffset, subtitleTop + shadowOffset,
			subtitleRight + shadowOffset, detailsTop + shadowOffset);
		Announcement_Label(subtitleShadow, subtitle, "interface_normal_bold", subtitleShadowBox, subtitleScale, ANNOUNCEMENT_TITLE_SHADOW_COLOR);
		subtitleShadow.lineStep = subtitleLineStep;
		aref subtitleLabel = touchattr(ui.richtexts.subtitle);
		string subtitleBox = GetPosString(subtitleLeft, subtitleTop, subtitleRight, detailsTop);
		Announcement_Label(subtitleLabel, subtitle, "interface_normal_bold", subtitleBox, subtitleScale, ANNOUNCEMENT_TEXT_COLOR);
		subtitleLabel.lineStep = subtitleLineStep;
	}
	else
	{
		DeleteAttribute(ui, "richtexts.subtitle");
		DeleteAttribute(ui, "richtexts.subtitleShadow");
	}
	Announcement_Label(touchattr(ui.richtexts.value), item.value, "interface_normal_bold", emblemBox, 1.25 * ratio, 0xFF422509);

	DeleteAttribute(ui, "images.detailPanel");
	DeleteAttribute(ui, "images.detailFire");
	DeleteAttribute(ui, "richtexts.details");
	DeleteAttribute(ui, "richtexts.detailAccent");
	DeleteAttribute(&FullscreenAnnouncements, "detailLayout");
	int detailHalfWidth = func_min(detailWidth + 2 * pad, detailMaxWidth) / 2;
	int detailLeft = center - detailHalfWidth;
	int detailRight = center + detailHalfWidth;
	int rowHeight = int(32.0 * ratio + 0.5);
	int rowGap = int(3.0 * ratio + 0.5);
	int firstRowGap = subtitle == "" ? func_max(1, int(ratio + 0.5)) : rowGap;
	int textInsetY = func_max(1, int(4.0 * ratio + 0.5));
	int fireInsetX = func_max(int(5.0 * ratio), (detailRight - detailLeft) / 40);
	int fireInsetY = int(4.0 * ratio);
	for (int row = 0; row < ANNOUNCEMENT_MAX_DETAIL_LINES; row++)
	{
		string lineName = "line_" + row;
		string panelName = "detailPanel_" + row;
		string fireName = "detailFire_" + row;
		string textName = "details_" + row;
		string accentName = "detailAccent_" + row;
		if (row >= detailLines)
		{
			DeleteAttribute(ui, "images." + panelName);
			DeleteAttribute(ui, "images." + fireName);
			DeleteAttribute(ui, "richtexts." + textName);
			DeleteAttribute(ui, "richtexts." + accentName);
			continue;
		}

		int detailPanelTop = detailsTop + firstRowGap + row * (rowHeight + rowGap);
		int clipTop = row == 0 ? detailsTop : detailPanelTop - rowGap;
		int detailPanelBottom = detailPanelTop + rowHeight;
		int detailTop = detailPanelTop + textInsetY;
		int detailEnd = detailPanelBottom - textInsetY;
		string detailBox = GetPosString(detailLeft, detailTop, detailRight, detailEnd);
		aref detailPanel = touchattr(ui.images.(panelName));
		detailPanel.texture = "interfaces\le\le_icons.dds";
		detailPanel.priority = 0;
		detailPanel.color = 0;
		detailPanel.uv = Announcement_DetailPanelUV(0.0);
		detailPanel.pos = GetPosString(detailLeft, detailPanelTop, detailRight, detailPanelBottom);
		aref detailFire = touchattr(ui.images.(fireName));
		detailFire.texture = ANNOUNCEMENT_FIRE_TEXTURE;
		detailFire.priority = 1;
		detailFire.color = 0;
		detailFire.uv = Announcement_DetailFireUV(0, 0.0);
		detailFire.pos = GetPosString(detailLeft + fireInsetX, detailPanelTop + fireInsetY,
			detailRight - fireInsetX, detailPanelBottom - fireInsetY);

		aref detailLayout = touchattr(FullscreenAnnouncements.detailLayout.(lineName));
		detailLayout.left = detailLeft;
		detailLayout.right = detailRight;
		detailLayout.top = detailPanelTop;
		detailLayout.bottom = detailPanelBottom;
		detailLayout.clipTop = clipTop;
		detailLayout.textTop = detailTop;
		detailLayout.textBottom = detailEnd;
		detailLayout.fireInsetX = fireInsetX;
		detailLayout.fireInsetY = fireInsetY;
		detailLayout.textInsetY = textInsetY;
		detailLayout.settleDistance = int(4.0 * ratio + 0.5);
		detailLayout.fireFrame = -1;
		detailLayout.renderedClipTop = -1;
		detailLayout.renderedOffset = 0;

		aref detail = touchattr(details.(lineName));
		int lineWidth = int(detail.width);
		float lineScale = detailScale;
		if (lineWidth > detailMaxTextWidth) lineScale *= float(detailMaxTextWidth) / lineWidth;
		int detailLineStep = int(detailFontHeight * lineScale);
		string detailText = string(detail);
		string baseDetails = detailText;
		string accent = Announcement_AccentDetails(detailText, detailTextColor, &baseDetails);
		aref detailLabel = touchattr(ui.richtexts.(textName));
		Announcement_Label(detailLabel, baseDetails, "interface_normal", detailBox, lineScale, detailTextColor);
		detailLabel.lineStep = detailLineStep;
		detailLayout.hasAccent = accent != "";
		if (accent == "") DeleteAttribute(ui, "richtexts." + accentName);
		else
		{
			aref accentLabel = touchattr(ui.richtexts.(accentName));
			Announcement_Label(accentLabel, accent, "interface_normal", detailBox, lineScale, 0);
			accentLabel.lineStep = detailLineStep;
		}
	}

	FullscreenAnnouncements.detailLines = detailLines;
	FullscreenAnnouncements.detailClipTop = detailsTop;
	FullscreenAnnouncements.layoutWidth = width;
	FullscreenAnnouncements.layoutHeight = height;
	FullscreenAnnouncements.layoutTop = showWindow.hudTop$int(0);
	FullscreenAnnouncements.layoutCenter = center;
	FullscreenAnnouncements.artX = artX;
	FullscreenAnnouncements.artY = top;
	FullscreenAnnouncements.artSize = artSize;
	FullscreenAnnouncements.emblemSize = emblemSize;
	FullscreenAnnouncements.emblemOffsetX = emblemOffsetX;
	FullscreenAnnouncements.emblemOffsetY = emblemOffsetY;
	FullscreenAnnouncements.renderedEmblemSize = emblemSize;
	return true;
}

float FullscreenAnnouncement_Ease(float fraction)
{
	fraction = fClamp(0.0, 1.0, fraction);
	return fraction * fraction * (3.0 - 2.0 * fraction);
}

float Announcement_Pulse(float time, float start, float peak, float finish)
{
	if (time <= peak) return FullscreenAnnouncement_Ease((time - start) / (peak - start));
	return FullscreenAnnouncement_Ease((finish - time) / (finish - peak));
}

void Announcement_AnimateEmblem(aref ui, float time)
{
	float scale = 0.92 + 0.12 * FullscreenAnnouncement_Ease(time / ANNOUNCEMENT_EMBLEM_PEAK);
	if (time > ANNOUNCEMENT_EMBLEM_PEAK)
		scale = 1.04 - 0.04 * FullscreenAnnouncement_Ease((time - ANNOUNCEMENT_EMBLEM_PEAK) / (ANNOUNCEMENT_EMBLEM_SETTLE - ANNOUNCEMENT_EMBLEM_PEAK));
	int size = int(int(FullscreenAnnouncements.emblemSize) * scale + 0.5);
	if (size == int(FullscreenAnnouncements.renderedEmblemSize)) return;
	int x = int(FullscreenAnnouncements.layoutCenter) - size / 2 + int(FullscreenAnnouncements.emblemOffsetX);
	int y = int(FullscreenAnnouncements.artY) + (int(FullscreenAnnouncements.artSize) - size) / 2 - int(FullscreenAnnouncements.emblemOffsetY);
	ui.images.emblem.pos = GetPosString(x, y, x + size, y + size);
	FullscreenAnnouncements.renderedEmblemSize = size;
}

void Announcement_AnimateSilver(aref ui, float time)
{
	float position = fClamp(0.0, 1.0, (time - 0.20) / 0.30);
	float middle = -0.07 + 1.14 * position;
	float intensity = Announcement_Pulse(time, 0.20, 0.35, 0.50);
	int artX = int(FullscreenAnnouncements.artX);
	int artY = int(FullscreenAnnouncements.artY);
	int artSize = int(FullscreenAnnouncements.artSize);
	for (int band = 0; band < ANNOUNCEMENT_SHEEN_BANDS; band++)
	{
		string bandName = "sheen_" + band;
		aref sheen = touchattr(ui.images.(bandName));
		float left = fClamp(0.0, 1.0, middle + (band - 1.5) * 0.041);
		float right = fClamp(0.0, 1.0, middle + (band - 0.5) * 0.041);
		int x1 = artX + int(artSize * left + 0.5);
		int x2 = artX + int(artSize * right + 0.5);
		int alpha = x2 > x1 ? int((band == 1 ? 145.0 : 54.0) * intensity) : 0;
		sheen.color = SetAlphaIntoColor(0xFFBFE2F6, alpha);
		if (alpha == 0) continue;
		// Отбираем тот же участок серебряного венка, над которым проходит блик.
		sheen.uv = Announcement_SilverUV(left, right);
		sheen.pos = GetPosString(x1, artY, x2, artY + artSize);
	}
}

int Announcement_AnimateDetailRow(aref ui, aref layout, int row, int clipTop, float time, float fadeOut)
{
	string panelName = "detailPanel_" + row;
	string fireName = "detailFire_" + row;
	string textName = "details_" + row;
	string accentName = "detailAccent_" + row;
	aref panel = touchattr(ui.images.(panelName));
	aref fire = touchattr(ui.images.(fireName));
	aref label = touchattr(ui.richtexts.(textName));
	float progress = fClamp(0.0, 1.0, time / ANNOUNCEMENT_DETAILS_SLIDE);
	float remaining = 1.0 - progress;
	int panelTop = int(layout.top);
	int panelBottom = int(layout.bottom);
	float settle = FullscreenAnnouncement_Ease((time - ANNOUNCEMENT_DETAILS_SLIDE) / ANNOUNCEMENT_DETAILS_SETTLE);
	float travel = (panelBottom - int(layout.clipTop)) * remaining * remaining * remaining;
	travel -= int(layout.settleDistance) * FullscreenAnnouncement_Ease(progress) * (1.0 - settle);
	int offset = int(travel + (travel < 0.0 ? -0.5 : 0.5));
	int visibleTop = func_max(clipTop, panelTop - offset);
	int visibleBottom = panelBottom - offset;
	int textTop = int(layout.textTop);
	bool hasAccent = bool(layout.hasAccent);
	bool reposition = offset != int(layout.renderedOffset) || clipTop != int(layout.renderedClipTop);
	if (reposition)
	{
		int left = int(layout.left);
		int right = int(layout.right);
		if (visibleBottom > visibleTop)
		{
			float crop = float(visibleTop - panelTop + offset) / (panelBottom - panelTop);
			panel.uv = Announcement_DetailPanelUV(crop);
			panel.pos = GetPosString(left, visibleTop, right, visibleBottom);
		}
		string textBox = GetPosString(left, textTop - offset, right, int(layout.textBottom) - offset);
		label.pos = textBox;
		if (hasAccent) ui.richtexts.(accentName).pos = textBox;
		layout.renderedOffset = offset;
		layout.renderedClipTop = clipTop;
	}

	float panelOpacity = visibleBottom > visibleTop ? FullscreenAnnouncement_Ease(progress / 0.35) * fadeOut : 0.0;
	panel.color = SetAlphaIntoColor(ANNOUNCEMENT_IMAGE_COLOR, int(ANNOUNCEMENT_DETAIL_OPACITY * panelOpacity));
	int fireInsetY = int(layout.fireInsetY);
	int fireTop = panelTop + fireInsetY - offset;
	int fireBottom = visibleBottom - fireInsetY;
	int fireVisibleTop = func_max(clipTop, fireTop);
	int fireOpacity = 0;
	if (panelOpacity > 0.0 && fireBottom > fireVisibleTop)
	{
		int frame = int(time / ANNOUNCEMENT_FIRE_FRAME_TIME) % (ANNOUNCEMENT_FIRE_COLUMNS * ANNOUNCEMENT_FIRE_ROWS);
		if (reposition || frame != int(layout.fireFrame))
		{
			float fireCrop = float(fireVisibleTop - fireTop) / (fireBottom - fireTop);
			fire.uv = Announcement_DetailFireUV(frame, fireCrop);
			layout.fireFrame = frame;
		}
		if (reposition)
		{
			int fireInsetX = int(layout.fireInsetX);
			fire.pos = GetPosString(int(layout.left) + fireInsetX, fireVisibleTop, int(layout.right) - fireInsetX, fireBottom);
		}
		float flash = Announcement_Pulse(time, 0.13, ANNOUNCEMENT_DETAILS_SLIDE, ANNOUNCEMENT_DETAILS_ACCENT_END);
		fireOpacity = int((ANNOUNCEMENT_DETAIL_FIRE_OPACITY + ANNOUNCEMENT_DETAIL_FIRE_FLASH * flash) * panelOpacity);
	}
	fire.color = SetAlphaIntoColor(ANNOUNCEMENT_IMAGE_COLOR, fireOpacity);
	// RichText без обрезки начинает проявляться после выхода ниже предыдущей плашки.
	float textOpacity = FullscreenAnnouncement_Ease(float(textTop - offset - clipTop) / int(layout.textInsetY)) * panelOpacity;
	label.opacity = int(255.0 * textOpacity);
	if (hasAccent)
		ui.richtexts.(accentName).opacity = int(210.0 * textOpacity * Announcement_Pulse(time, 0.15, 0.29, ANNOUNCEMENT_DETAILS_ACCENT_END));
	return panelOpacity > 0.0 ? visibleBottom : clipTop;
}

void Announcement_Animate(float time, float duration)
{
	float fadeOut = FullscreenAnnouncement_Ease((duration - time) / ANNOUNCEMENT_FADE_OUT);
	float emblemOpacity = FullscreenAnnouncement_Ease(time / 0.28) * fadeOut;
	float titleOpacity = FullscreenAnnouncement_Ease((time - ANNOUNCEMENT_TITLE_IN) / 0.29) * fadeOut;
	aref ui = touchattr(FullscreenAnnouncements.ui);
	Announcement_AnimateEmblem(ui, time);
	ui.images.emblem.color = SetAlphaIntoColor(ANNOUNCEMENT_IMAGE_COLOR, int(255.0 * emblemOpacity));
	ui.richtexts.value.opacity = int(255.0 * emblemOpacity);
	ui.richtexts.titleShadow.opacity = int(255.0 * titleOpacity);
	ui.richtexts.title.opacity = int(255.0 * titleOpacity);
	if ("richtexts.subtitle" in ui)
	{
		ui.richtexts.subtitleShadow.opacity = int(255.0 * titleOpacity);
		ui.richtexts.subtitle.opacity = int(255.0 * titleOpacity);
	}
	if ("images.laurel" in ui)
		ui.images.laurel.color = SetAlphaIntoColor(ANNOUNCEMENT_IMAGE_COLOR, int(255.0 * titleOpacity));
	if ("images.halo" in ui)
		ui.images.halo.color = SetAlphaIntoColor(ANNOUNCEMENT_IMAGE_COLOR, int(158.0 * Announcement_Pulse(time, 0.10, ANNOUNCEMENT_EMBLEM_PEAK, 0.60)));
	if ("images.sheen_0" in ui)
		Announcement_AnimateSilver(ui, time);
	int clipTop = int(FullscreenAnnouncements.detailClipTop);
	for (int row = 0; row < int(FullscreenAnnouncements.detailLines); row++)
	{
		string lineName = "line_" + row;
		float rowTime = time - ANNOUNCEMENT_DETAILS_IN - row * ANNOUNCEMENT_DETAILS_STAGGER;
		clipTop = Announcement_AnimateDetailRow(ui, touchattr(FullscreenAnnouncements.detailLayout.(lineName)), row, clipTop, rowTime, fadeOut);
	}
}

void FullscreenAnnouncement_Update()
{
	int readIndex = FullscreenAnnouncements.read$int(0);
	if (readIndex >= FullscreenAnnouncements.write$int(0))
	{
		FullscreenAnnouncements.read = 0;
		FullscreenAnnouncements.write = 0;
		FullscreenAnnouncements.elapsed = 0.0;
		FullscreenAnnouncements.gap = 0.0;
		FullscreenAnnouncements.ui.visible = false;
		DelEventHandler("frame", "FullscreenAnnouncement_Update");
		return;
	}
	if (!Announcement_CanShow())
	{
		FullscreenAnnouncements.ui.visible = false;
		return;
	}

	float delta = fRealDeltaTime * 0.001;
	if (delta <= 0.0)
		return;
	float gap = FullscreenAnnouncements.gap$float(0.0);
	if (gap > 0.0)
	{
		FullscreenAnnouncements.gap = gap - delta;
		return;
	}

	string slot = "item_" + readIndex;
	aref item = touchattr(FullscreenAnnouncements.pending.(slot));
	// В сохранённой очереди могут остаться карточки роста угрозы из прежней версии.
	if (item.picture == "BadgePirates" && item.alert$bool(false))
	{
		FullscreenAnnouncements.ui.visible = false;
		DeleteAttribute(&FullscreenAnnouncements, "pending." + slot);
		FullscreenAnnouncements.read = readIndex + 1;
		FullscreenAnnouncements.elapsed = 0.0;
		FullscreenAnnouncements.layoutWidth = 0;
		return;
	}
	int width = int(showWindow.right) - int(showWindow.left);
	int height = showWindow.height$int(0);
	int center = (int(showWindow.left) + int(showWindow.right)) / 2;
	if (width <= 0 || height <= 0)
		return;
	if (FullscreenAnnouncements.layoutWidth$int(0) != width || FullscreenAnnouncements.layoutHeight$int(0) != height
		|| FullscreenAnnouncements.layoutCenter$int(0) != center || FullscreenAnnouncements.layoutTop$int(0) != showWindow.hudTop$int(0))
	{
		if (!FullscreenAnnouncement_Layout(item, width, height))
			return;
	}

	float entranceTime = ANNOUNCEMENT_ART_ENTRANCE;
	int detailLines = int(FullscreenAnnouncements.detailLines);
	if (detailLines > 0)
		entranceTime = ANNOUNCEMENT_DETAILS_IN + (detailLines - 1) * ANNOUNCEMENT_DETAILS_STAGGER + ANNOUNCEMENT_DETAILS_ACCENT_END;
	float duration = entranceTime + func_fmax(item.duration$float(0.0), ANNOUNCEMENT_READ_TIME) + ANNOUNCEMENT_FADE_OUT;
	float time = FullscreenAnnouncements.elapsed$float(0.0);
	if (time == 0.0)
		Announcement_PlaySound();

	Announcement_Animate(time, duration);
	FullscreenAnnouncements.ui.visible = true;
	time += delta;
	FullscreenAnnouncements.elapsed = time;
	if (time < duration)
		return;

	FullscreenAnnouncements.ui.visible = false;
	DeleteAttribute(&FullscreenAnnouncements, "pending." + slot);
	FullscreenAnnouncements.read = readIndex + 1;
	FullscreenAnnouncements.elapsed = 0.0;
	FullscreenAnnouncements.layoutWidth = 0;
	FullscreenAnnouncements.gap = ANNOUNCEMENT_GAP;
}
