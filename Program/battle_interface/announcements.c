/*
	Система объявлений
	Объявления собираются вместе и подаются на старт в следующий кадр

	Процесс отрисовки разбит на фазы:
	fade_in - плавное появление
	hold - задержка после появления
	detail_fade - плавное пропадание верхнего блока подробностей
	shift - сдвиг блоков подробностей и заголовков вверх
	detail_hold - задержка перед следующим шагом анимации
	fade_out - плавное пропадание основного блока последнего заголовка

	Схема такая:
	fade_in -> hold -> detail_fade -> shift -> detail_hold -> detail_fade -> shift -> detail_hold -> ... -> detail_fade -> fade_out
*/

#define ANNOUNCEMENT_LAYER 100	// выставляем заведомо большой приоритет, чтобы объявления были поверх всего
#define ANNOUNCEMENT_SOUND "Ambient\Horror\horror4.wav"	// звук объявления

// базовые параметры заголовка
#define ANNOUNCEMENT_MAIN_FONT "interface_normal_bold"
#define ANNOUNCEMENT_MAIN_TEXT_SCALE 1.7
// базовые параметры текста с подробностями
#define ANNOUNCEMENT_DETAIL_FONT "interface_normal"
#define ANNOUNCEMENT_DETAIL_TEXT_SCALE 1.15

#define ANNOUNCEMENT_TITLE_INACTIVE_SCALE 0.6	// масштаб неактивного заголовка относительно основного
#define ANNOUNCEMENT_TITLE_TRAVEL_Y 32	// сдвиг заголовков

#define ANNOUNCEMENT_CENTER_Y 0.25	// вертикальная позиция центра относительно размеров экрана
#define ANNOUNCEMENT_MAIN_HEIGHT 60	// высота основного блока
#define ANNOUNCEMENT_DETAIL_HEIGHT 50	// высота блока подробностей
#define ANNOUNCEMENT_SPACING 10	// расстояние между соседними элементами по вертикали
#define ANNOUNCEMENT_MIN_Y 24	// минимальный Y (чтобы мы не уезжали наверх)
#define ANNOUNCEMENT_PADDING_MAIN 50	// свободное место слева и справа у основного блока (картинки должны быть шире текста)
#define ANNOUNCEMENT_PADDING_DETAILS 24	// свободное место слева и справа у блока подробностей (картинки должны быть шире текста)
#define ANNOUNCEMENT_OFFSET_Y 10	// вертикальный оффсет текста подробностей (чтобы красиво смотрелось с фоновой картинкой)

// тайминги в секундах
#define ANNOUNCEMENT_FADE_IN_TIME 0.45	// время появления
#define ANNOUNCEMENT_HOLD_TIME 2.6	// задержка после появления
#define ANNOUNCEMENT_DETAIL_HOLD_TIME 0.7	// задержка после сдвига
#define ANNOUNCEMENT_DETAIL_FADE_TIME 0.38	// время фейда блока подробностей
#define ANNOUNCEMENT_SHIFT_TIME 0.42	// время сдвига блока подробностей
#define ANNOUNCEMENT_FADE_OUT_TIME 0.55	// время исчезания основного блока

// отдельная картинка над заголовком
#define ANNOUNCEMENT_DECORATION_GROUP "MAIN_ICONS"
#define ANNOUNCEMENT_DECORATION_PICTURE "Level"
#define ANNOUNCEMENT_DECORATION_COLOR 0xFF808080
#define ANNOUNCEMENT_DECORATION_WIDTH 64
#define ANNOUNCEMENT_DECORATION_HEIGHT 64
#define ANNOUNCEMENT_DECORATION_SPACING 10

// фон основного блока
#define ANNOUNCEMENT_MAIN_GROUP "INFO_FADER_C"
#define ANNOUNCEMENT_MAIN_PICTURE "paper"
#define ANNOUNCEMENT_MAIN_BACK_COLOR 0xFF808080
// фон блока подробностей
#define ANNOUNCEMENT_DETAIL_GROUP "LE_ICONS"
#define ANNOUNCEMENT_DETAIL_PICTURE "tabbutton"
#define ANNOUNCEMENT_DETAIL_BACK_COLOR 0xFF808080

object Announcements;

void InitAnnouncements()
{
	SetEventHandler("Announcement_Start", "Announcement_Start", 0);
	ClearPostEventsForEvent("Announcement_Start");

	if ("pending.count" !in &Announcements)
		Announcements.pending.count = 0;
	if ("active" !in &Announcements)
		Announcements.active = false;

	aref arMain = touchattr(Announcements.ui.main);
	if ("visible" !in arMain)
		arMain.visible = false;
	arMain.layer = ANNOUNCEMENT_LAYER;
	arMain.images.back.group = ANNOUNCEMENT_MAIN_GROUP;
	arMain.images.back.picture = ANNOUNCEMENT_MAIN_PICTURE;
	arMain.images.decoration.group = ANNOUNCEMENT_DECORATION_GROUP;
	arMain.images.decoration.picture = ANNOUNCEMENT_DECORATION_PICTURE;

	UIGroup_Unregister("announcement_main");
	UIGroup_Register("announcement_main", arMain, UI_GROUP_LOG, UI_GROUP_FRAME);

	int iCount = Announcements.total$int(0);
	for (int iIndex = 0; iIndex < iCount; iIndex++)	// загрузили сейв с активным объявлением
	{
		UIGroup_Unregister("announcement_detail_" + iIndex);	// на всякий случай почистим группы
		Announcement_PrepareDetail(iIndex);
		Announcement_PrepareTitle(iIndex);
	}
	Announcements.layout.ready = false;

	if (Announcements.active$bool(false))	// загрузили сейв с активным объявлением
	{
		Announcement_Layout();	// обязательная перераскладка
		SetEventHandler("frame", "Announcement_Update", 0);
	}
	else
	{
		DelEventHandler("frame", "Announcement_Update");
		if (Announcements.pending.count$int(0) > 0)
			PostEventNoTimeScale("Announcement_Start", 0);
	}
}

void Announcement_PrepareDetail(int iIndex)
{
	string sSlot = "detail_" + iIndex;
	string sName = "announcement_" + sSlot;
	aref arDetail = touchattr(Announcements.ui.(sSlot));
	if ("visible" !in arDetail)
		arDetail.visible = false;
	arDetail.layer = ANNOUNCEMENT_LAYER;
	arDetail.images.back.group = ANNOUNCEMENT_DETAIL_GROUP;
	arDetail.images.back.picture = ANNOUNCEMENT_DETAIL_PICTURE;
	arDetail.richtexts.text.font = ANNOUNCEMENT_DETAIL_FONT;
	arDetail.richtexts.text.align = "center";
	arDetail.richtexts.text.adaptive = true;
	if (!UIGroup_IsRegistered(sName))
		UIGroup_Register(sName, arDetail, UI_GROUP_LOG, UI_GROUP_FRAME);
}

void Announcement_PrepareTitle(int iIndex)
{
	string sSlot = "detail_" + iIndex;
	string sTitle = "title_" + iIndex;
	aref arTitle = touchattr(Announcements.ui.main.richtexts.(sTitle));
	arTitle.text = Announcements.ui.(sSlot).title;
	arTitle.font = ANNOUNCEMENT_MAIN_FONT;
	arTitle.align = "center";
	arTitle.valign = "bottom";	// пока выставляю вертикальное выравнивание по низу, потому что этот конкретный шрифт не знает свой скейл
	arTitle.adaptive = true;
	arTitle.opacity = 0;	// на старте полная прозрачность
}

// функция для вызова
void announcement(string sTitle, string sDetails)
{
	if ("pending.count" !in &Announcements)
		InitAnnouncements();
	int iIndex = Announcements.pending.count$int(0);
	string sItem = "item_" + iIndex;
	aref arPending = touchattr(Announcements.pending.items.(sItem));
	arPending.title = sTitle;
	arPending.detail = sDetails;
	Announcements.pending.count = iIndex + 1;
	if (iIndex == 0 && !Announcements.active$bool(false))
		PostEventNoTimeScale("Announcement_Start", 0);	// в следующем кадре обработаем одновременно все объявления, которые поступили в этом кадре
}

void Announcement_Start()
{
	// защита от дубликатов
	if (Announcements.active$bool(false))
		return;
	if (Announcement_Show())
		SetEventHandler("frame", "Announcement_Update", 0);	// назначаем обновление, только если запуск прошёл удачно
}

bool Announcement_Show()
{
	int iCount = Announcements.pending.count$int(0);
	if (iCount < 1)
		return false;
	Announcements.active = true;
	Announcements.startSoundPending = true;
	Announcements.phase = "fade_in";
	Announcements.time = 0.0;
	Announcements.first = 0;
	Announcements.total = iCount;
	aref arMain = touchattr(Announcements.ui.main);
	DeleteAttribute(arMain, "richtexts");
	DeleteAttribute(arMain, "layout.titles");
	arMain.visible = true;
	for (int iIndex = 0; iIndex < iCount; iIndex++)
	{
		Announcement_PrepareDetail(iIndex);
		string sSlot = "detail_" + iIndex;
		string sItem = "item_" + iIndex;
		aref arDetail = touchattr(Announcements.ui.(sSlot));
		arDetail.richtexts.text.text = Announcements.pending.items.(sItem).detail;
		arDetail.title = Announcements.pending.items.(sItem).title;
		Announcement_PrepareTitle(iIndex);
		arDetail.visible = true;
		Announcement_SetDetailAlpha(iIndex, 0);
	}
	DeleteAttribute(&Announcements, "pending.items");
	Announcements.pending.count = 0;
	Announcement_SetMainAlpha(0);
	Announcements.layout.ready = false;
	Announcement_Layout();
	return true;
}

// полная раскладка, из-за дороговизны делаем один раз при старте или загрузке
bool Announcement_Layout()
{
	// используем новые худ-атрибуты showWindow
	float fRatio = float(showWindow.hudHeight) / iHudScale;
	aref arLayout = touchattr(Announcements.layout);
	arLayout.ready = false;
	arLayout.paddingMain = int(ANNOUNCEMENT_PADDING_MAIN * fRatio);
	arLayout.paddingDetails = int(ANNOUNCEMENT_PADDING_DETAILS * fRatio);
	arLayout.offsetY = int(ANNOUNCEMENT_OFFSET_Y * fRatio);
	arLayout.spacing = int(ANNOUNCEMENT_SPACING * fRatio);
	arLayout.center = (int(showWindow.left) + int(showWindow.right)) / 2;
	arLayout.mainScale = ANNOUNCEMENT_MAIN_TEXT_SCALE * fRatio;
	arLayout.titleTravel = ANNOUNCEMENT_TITLE_TRAVEL_Y * fRatio;
	aref arMain = touchattr(Announcements.ui.main);
	arMain.layout.blockHeight = int(ANNOUNCEMENT_MAIN_HEIGHT * fRatio);
	arMain.layout.stride = int(arMain.layout.blockHeight) + int(arLayout.spacing);	// пусть будет stride, а не step, чтобы не было путаницы с шагами-фазами
	int iOffset = int(arMain.layout.stride);
	int iRemoved = 0;
	for (int iIndex = 0; iIndex < Announcements.total$int(0); iIndex++)
	{
		string sSlot = "detail_" + iIndex;
		aref arDetail = touchattr(Announcements.ui.(sSlot));
		aref arText = touchattr(arDetail.richtexts.text);
		string sTitle = "title_" + iIndex;
		aref arTitle = touchattr(arMain.richtexts.(sTitle));
		int iTitleWidth = GetRichTextWidth(arTitle.text, arTitle.font, float(arLayout.mainScale));
		if (iTitleWidth < 0)
			return false;
		arMain.layout.titles.(sTitle).width = iTitleWidth;
		arText.scale = ANNOUNCEMENT_DETAIL_TEXT_SCALE * fRatio;
		if (!Announcement_MeasureBlock(arDetail, arText, int(ANNOUNCEMENT_DETAIL_HEIGHT * fRatio)))	// блок подробностей сразу измеряем и заполняем его layout
			return false;
		arDetail.layout.offset = iOffset;
		iOffset += int(arDetail.layout.stride);
		if (iIndex < Announcements.first$int(0))
			iRemoved += int(arDetail.layout.stride);
	}
	int iDecorationWidth = int(ANNOUNCEMENT_DECORATION_WIDTH * fRatio);
	int iDecorationHeight = int(ANNOUNCEMENT_DECORATION_HEIGHT * fRatio);
	int iDecorationStride = iDecorationHeight + int(ANNOUNCEMENT_DECORATION_SPACING * fRatio);
	int iTop = int(showWindow.hudTop) + int(float(showWindow.hudHeight) * ANNOUNCEMENT_CENTER_Y) - (iDecorationStride + iOffset - int(arLayout.spacing)) / 2;
	int iMinimum = int(showWindow.hudTop) + int(ANNOUNCEMENT_MIN_Y * fRatio);
	if (iTop < iMinimum)
		iTop = iMinimum;
	int iDecorationLeft = int(arLayout.center) - iDecorationWidth / 2;
	arMain.images.decoration.pos = GetPosString(iDecorationLeft, iTop, iDecorationLeft + iDecorationWidth, iTop + iDecorationHeight);
	arMain.images.decoration.color = ANNOUNCEMENT_DECORATION_COLOR;
	arLayout.top = iTop + iDecorationStride;
	arLayout.removed = iRemoved;
	// размещаем заголовки
	for (int iTitleIndex = 0; iTitleIndex < Announcements.total$int(0); iTitleIndex++)
		Announcement_PositionTitle(iTitleIndex, 0.0, iTitleIndex < Announcements.first$int(0) ? -1.0 : 1.0);
	// если раскладка произошла не на старте, то восстанавливаем прогресс
	float fProgress = 1.0;
	if (Announcements.phase == "shift")
		fProgress = Announcement_Ease(float(Announcements.time) / ANNOUNCEMENT_SHIFT_TIME);
	Announcement_PositionDetails(fProgress);
	Announcement_PositionMain(fProgress);
	// восстанавливаем альфу
	if (Announcements.phase != "shift")
	{
		int iMainAlpha = 255;
		if (Announcements.phase == "fade_in")
			iMainAlpha = int(255.0 * Announcement_Ease(float(Announcements.time) / ANNOUNCEMENT_FADE_IN_TIME));
		else if (Announcements.phase == "fade_out")
			iMainAlpha = int(255.0 * (1.0 - Announcement_Ease(float(Announcements.time) / ANNOUNCEMENT_FADE_OUT_TIME)));
		Announcement_SetMainAlpha(iMainAlpha);
	}
	arLayout.ready = true;	// готовность только в самом конце выставляем
	return true;
}

// ежефреймовое обновление (если будет усложняться, можно перевести на request, но тогда ручками обновлять)
void Announcement_Update()
{
	if (!Announcements.active$bool(false))
	{
		DelEventHandler("frame", "Announcement_Update");	// случайно зашли - удаляем обработчик
		return;
	}
	if (InterfaceStates.Launched$bool(false))	// при открытом xinterface ждём, но обработчик не удаляем
		return;
	aref arLayout = touchattr(Announcements.layout);
	if (!arLayout.ready$bool(false))
	{
		if (!Announcement_Layout())	// повторяем попытку, если раскладка ещё не готова
			return;
	}
	if (fRealDeltaTime <= 0.0)
		return;
	// звук запускается только вместе с анимацией
	if (Announcements.startSoundPending$bool(false))
	{
		Announcements.startSoundPending = false;
		PlayStereoSound(ANNOUNCEMENT_SOUND);
	}
	// обрабатываем текущую фазу
	string sPhase = Announcements.phase;
	float fDuration = Announcement_GetDuration(sPhase);
	float fTime = Announcements.time$float(0.0) + 0.001 * fRealDeltaTime;
	if (fTime < 0.0)
		fTime = 0.0;
	if (fTime > fDuration)
		fTime = fDuration;
	Announcements.time = fTime;
	Announcement_ApplyPhase(sPhase, fTime, fDuration);
	if (fTime < fDuration)	// дальше идём, только если фаза меняется
		return;

	Announcements.time = 0.0;
	switch (sPhase)
	{
		case "fade_in":
			Announcements.phase = "hold";
		break;
		case "hold":
		case "detail_hold":
			Announcements.phase = "detail_fade";
		break;
		case "detail_fade":
			int iFirst = Announcements.first$int(0);
			string sSlot = "detail_" + iFirst;
			Announcements.ui.(sSlot).visible = false;
			arLayout.removed = int(arLayout.removed) + int(Announcements.ui.(sSlot).layout.stride);
			Announcements.first = iFirst + 1;
			Announcements.phase = iFirst + 1 < Announcements.total$int(0) ? "shift" : "fade_out";
		break;
		case "shift":
			Announcements.phase = "detail_hold";
		break;
		case "fade_out":
			Announcements.ui.main.visible = false;
			Announcements.active = false;
			if (Announcement_Show())	// если есть, что показывать, оставляем обработчик
				return;
			DelEventHandler("frame", "Announcement_Update");
		break;
	}
}

void Announcement_ApplyPhase(string sPhase, float fTime, float fDuration)
{
	if (sPhase == "hold" || sPhase == "detail_hold")	// задержка
		return;
	float fProgress = Announcement_Ease(fTime / fDuration);
	if (sPhase == "shift")	// сдвиг
	{
		Announcement_PositionDetails(fProgress);
		Announcement_PositionMain(fProgress);
		return;
	}
	int iAlpha = int(255.0 * (1.0 - fProgress));
	if (sPhase == "fade_in")	// проявление
	{
		iAlpha = int(255.0 * fProgress);
		Announcement_SetMainAlpha(iAlpha);
		for (int iIndex = 0; iIndex < Announcements.total$int(0); iIndex++)
			Announcement_SetDetailAlpha(iIndex, iAlpha);
	}
	else if (sPhase == "detail_fade")	// пропадание блока подробностей
		Announcement_SetDetailAlpha(Announcements.first$int(0), iAlpha);
	else if (sPhase == "fade_out")	// пропадание основного блока в конце
		Announcement_SetMainAlpha(iAlpha);
}

void Announcement_SetMainAlpha(int iAlpha)
{
	aref arMain = touchattr(Announcements.ui.main);
	arMain.images.back.color = SetAlphaIntoColor(ANNOUNCEMENT_MAIN_BACK_COLOR, iAlpha);
	arMain.images.decoration.color = SetAlphaIntoColor(ANNOUNCEMENT_DECORATION_COLOR, iAlpha);
	int iIndex = Announcements.first$int(0);
	if (iIndex >= Announcements.total$int(0))
		iIndex = Announcements.total$int(0) - 1;
	if (iIndex < 0)
		return;
	string sTitle = "title_" + iIndex;
	arMain.richtexts.(sTitle).opacity = iAlpha;
}

void Announcement_SetDetailAlpha(int iIndex, int iAlpha)
{
	string sSlot = "detail_" + iIndex;
	aref arDetail = touchattr(Announcements.ui.(sSlot));
	if (arDetail.richtexts.text.opacity$int(-1) == iAlpha)
		return;
	arDetail.images.back.color = SetAlphaIntoColor(ANNOUNCEMENT_DETAIL_BACK_COLOR, iAlpha);
	arDetail.richtexts.text.opacity = iAlpha;
}

void Announcement_PositionTitle(int iIndex, float fVisibility, float fOffset)
{
	string sTitle = "title_" + iIndex;
	aref arTitle = touchattr(Announcements.ui.main.richtexts.(sTitle));
	aref arLayout = touchattr(Announcements.layout);
	int iWidth = int(Announcements.ui.main.layout.titles.(sTitle).width);
	if (iWidth < 1)
		iWidth = 1;
	int iLeft = int(arLayout.center) - iWidth / 2;
	int iTop = int(arLayout.top) + int(fOffset * float(arLayout.titleTravel));
	arTitle.scale = float(arLayout.mainScale) * (ANNOUNCEMENT_TITLE_INACTIVE_SCALE + (1.0 - ANNOUNCEMENT_TITLE_INACTIVE_SCALE) * fVisibility);
	arTitle.opacity = int(255.0 * fVisibility);
	arTitle.pos = GetPosString(iLeft, iTop, iLeft + iWidth, iTop + int(Announcements.ui.main.layout.blockHeight));
}

void Announcement_PositionMain(float fProgress)
{
	int iIndex = Announcements.first$int(0);
	if (iIndex >= Announcements.total$int(0))
		iIndex = Announcements.total$int(0) - 1;
	if (iIndex < 0)
		return;
	string sTitle = "title_" + iIndex;
	aref arMain = touchattr(Announcements.ui.main);
	float fWidth = float(arMain.layout.titles.(sTitle).width);
	if (Announcements.phase == "shift" && iIndex > 0)
	{
		string sPrevious = "title_" + (iIndex - 1);
		fWidth = float(arMain.layout.titles.(sPrevious).width) * (1.0 - fProgress) + fWidth * fProgress;
		Announcement_PositionTitle(iIndex - 1, 1.0 - fProgress, -fProgress);	// красиво задвигаем предыдущий заголовок
		Announcement_PositionTitle(iIndex, fProgress, 1.0 - fProgress);	// красиво выдвигаем новый заголовок
	}
	else
		Announcement_PositionTitle(iIndex, 1.0, 0.0);
	int iWidth = int(fWidth) + 2 * int(Announcements.layout.paddingMain);
	int iLeft = int(Announcements.layout.center) - iWidth / 2;
	int iTop = int(Announcements.layout.top);
	arMain.images.back.pos = GetPosString(iLeft, iTop, iLeft + iWidth, iTop + int(arMain.layout.blockHeight));
}

void Announcement_PositionBlock(aref arGroup, aref arText, int iTop)
{
	int iCenter = int(Announcements.layout.center);
	int iBackWidth = int(arGroup.layout.backWidth);
	int iBackLeft = iCenter - iBackWidth / 2;
	int iHeight = int(arGroup.layout.blockHeight);
	int iTextWidth = int(arGroup.layout.width);
	if (iTextWidth < 1)
		iTextWidth = 1;
	int iTextLeft = iCenter - iTextWidth / 2;
	int iTextTop = iTop + int(Announcements.layout.offsetY);
	arGroup.images.back.pos = GetPosString(iBackLeft, iTop, iBackLeft + iBackWidth, iTop + iHeight);
	arText.pos = GetPosString(iTextLeft, iTextTop, iTextLeft + iTextWidth, iTop + iHeight);
}

void Announcement_PositionDetails(float fShiftProgress)
{
	int iScroll = int(Announcements.layout.removed);
	int iFirst = Announcements.first$int(0);
	string sSlot;
	if (Announcements.phase == "shift" && iFirst > 0)
	{
		sSlot = "detail_" + (iFirst - 1);
		iScroll -= int((1.0 - fShiftProgress) * int(Announcements.ui.(sSlot).layout.stride));
	}
	for (int iIndex = iFirst; iIndex < Announcements.total$int(0); iIndex++)
	{
		sSlot = "detail_" + iIndex;
		aref arDetail = touchattr(Announcements.ui.(sSlot));
		aref arText = touchattr(arDetail.richtexts.text);
		int iTop = int(Announcements.layout.top) + int(arDetail.layout.offset) - iScroll;
		Announcement_PositionBlock(arDetail, arText, iTop);
	}
}

bool Announcement_MeasureBlock(aref arGroup, aref arText, int iHeight)
{
	aref curLayout = touchattr(arGroup.layout);
	int iWidth = GetRichTextWidth(arText.text, arText.font, float(arText.scale));
	if (iWidth < 0)
		return false;
	curLayout.width = iWidth;
	curLayout.backWidth = int(curLayout.width) + 2 * int(Announcements.layout.paddingDetails);
	curLayout.blockHeight = iHeight;
	curLayout.stride = iHeight + int(Announcements.layout.spacing);
	return true;
}

float Announcement_GetDuration(string sPhase)
{
	switch (sPhase)
	{
		case "detail_hold":		return ANNOUNCEMENT_DETAIL_HOLD_TIME;
		case "detail_fade":		return ANNOUNCEMENT_DETAIL_FADE_TIME;
		case "shift":			return ANNOUNCEMENT_SHIFT_TIME;
		case "hold":			return ANNOUNCEMENT_HOLD_TIME;
		case "fade_out":		return ANNOUNCEMENT_FADE_OUT_TIME;
		default: 				return ANNOUNCEMENT_FADE_IN_TIME;
	}
}

// общий изинг для прозрачности и позиции
float Announcement_Ease(float fProgress)
{
	return fProgress * fProgress * (3.0 - 2.0 * fProgress);
}
