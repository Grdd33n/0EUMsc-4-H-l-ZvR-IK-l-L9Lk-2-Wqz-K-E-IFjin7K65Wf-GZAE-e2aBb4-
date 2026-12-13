#define CHARACTER_NOTUSED_NAME	"Noname"
#define BASE_CHARACTER_ONE 0
#define BASE_CHARACTER_TWO 1

#define MORALE_MAX  100
#define EXP_MAX  100
#define MORALE_NORMAL   50
#define MORALE_MIN      0
#define MORALE_TABLE_SIZE	10
#define MORALET_TREACHEROUS	0	//Ужасная
#define MORALET_AWFUL		1	//Отвратительная
#define MORALET_LOW			2	//Плохая
#define MORALET_POOR		3	//Низкая
#define MORALET_NORMAL		4	//Средняя
#define MORALET_ELATED		5	//Приподнятая
#define MORALET_GOOD		6	//Хорошая
#define MORALET_HIGH		7	//Высокая
#define MORALET_EXCELLENT	8	//Отличная
#define MORALET_HEROIC		9	//Героическая
string  MoraleTable[MORALE_TABLE_SIZE];
string  LoyalityTable[MORALE_TABLE_SIZE];

#define REPUTATION_MIN          1
#define REPUTATION_NEUTRAL      45
#define REPUTATION_MAX          90

#define COMPLEX_REPUTATION_MIN		1
#define COMPLEX_REPUTATION_MAX		100
#define COMPLEX_REPUTATION_NEUTRAL	50 

#define NATION_REPUTATION_MAX 100
#define NATION_REPUTATION_FRIENDLY_BASE 50
#define NATION_REPUTATION_POWER_MAX 0.20
#define MAX_RELATION_REWARD_POINTS 1

#define MAX_LOYALITY            35
#define LOYALITY_NEUTRAL_MIN     9
#define LOYALITY_CONFIDENCE_MIN 18
#define LOYALITY_ADORATION_MIN  27
#define LOYALITY_HP_ENERGY_BONUS_MAX 0.10

// Банковские ставки в процентах за месяц; лимиты вкладов в песо.
#define USURER_CREDIT_RATE 4.0
#define USURER_DEPOSIT_PESO_RATE 1.0
#define USURER_LOAN_SUM_MTP 3
#define USURER_DEPOSIT_PESO_SMALL 300000
#define USURER_DEPOSIT_PESO_MEDIUM 900000
#define USURER_DEPOSIT_PESO_LARGE 1500000

#define PASSENGERS_MAX	64
#define PRISONER_MAX	32
#define COMPANION_MAX	5

#define SKILL_MAX           100
#define SKILL_MAX_TOTAL	    100
#define PIRATES_MAX         10
#define SKILL_TO_OLD        10.0
// личные
#define SKILL_LEADERSHIP	"Leadership"
#define SKILL_F_LIGHT		"FencingL"
#define SKILL_FENCING		"FencingS"
#define SKILL_F_HEAVY		"FencingH"
#define SKILL_PISTOL		"Pistol"
#define SKILL_SNEAK		    "Sneak"

// корабельные
#define SKILL_COMMERCE		"Commerce"
#define SKILL_CANNONS		"Cannons"
#define SKILL_SAILING		"Sailing"
#define SKILL_REPAIR		"Repair"
#define SKILL_GRAPPLING		"Grappling"
#define SKILL_DEFENCE		"Defence"

#define SKILL_QTY		     12

// Характеристики
#define PIRATES_P	"Strength"   // Сила
#define PIRATES_I	"Perception" // Восприятие
#define PIRATES_R	"Agility"    // Реакция
#define PIRATES_A	"Charisma"   // Лидерство
#define PIRATES_T	"Intellect"  // Талант
#define PIRATES_E	"Endurance"  // Выносливость

#define PIRATES_TYPE	"SPECIAL"
#define SKILL_TYPE	    "Skill"
#define HERO_TYPE "HeroType"
#define HERO_TYPE_GYMNAST "HT1"    // Дуэлянт
#define HERO_TYPE_ACCOUNTANT "HT2" // Счетовод
#define HERO_TYPE_ATHLETE "HT3"    // Атлет
#define HERO_TYPE_SHOOTER "HT4"    // Стрелок
#define HERO_TYPE_COMMANDER "HT5"  // Командир
#define HERO_TYPE_WEASEL "HT6"    // Проныра
// boal <--

#define KILL_BY_BALL		1
#define KILL_BY_ABORDAGE	2
#define KILL_BY_SPY			3
#define KILL_BY_ISLAND		4
#define KILL_BY_TOUCH		5
#define KILL_BY_SELF        6 ///boal

// Анимации
#define RUN_MOVE "run"
#define WALK_MOVE "walk"
#define FIRE_MOVE "fire"
#define MUSKET_RUN_MOVE "musket_run"
#define AIMING_WALK_MOVE "aiming_walk"
#define SPRINT_MOVE "sprint"
#define STRAFE_B_MOVE "recoil"
#define STRAFE_L_MOVE "strafe_l"
#define STRAFE_R_MOVE "strafe_r"