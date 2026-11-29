/* m_main.c -- menu routines */

#include "doomdef.h"
#include "texts.h"
#include "r_local.h"
#include "st_main.h"

extern void P_RefreshBrightness(void);

//intermission
int DrawerStatus;

/* the 15 actions of the binding menu, in the order of ACT_* (from 1) */
const char *ActionText[NUMACTIONS - 1] =
{
    "Shoot", "Use", "Weapon Up", "Weapon Down", "Menu", "Automap", "Speed",
    "Forward", "Backward", "Strafe Left", "Strafe Right",
    "Look Up", "Look Down", "Turn Left", "Turn Right"
};

#define M_TXT00	"Bindings"
#define M_TXT01	"Sound"
#define M_TXT02	"Display"
#define M_TXT03	"Password"
#define M_TXT04	"Main Menu"
#define M_TXT05	"Restart Level"
#define M_TXT06	"\x90 Return"
#define M_TXT07 "Music Volume"
#define M_TXT08 "Sound Volume"
#define M_TXT09 "Brightness"
#define M_TXT10 "Resume"
#define M_TXT11 "Options"
#define M_TXT12 "Default" // Default Audio
#define M_TXT13 "Default" // Default Display
#define M_TXT14 "New Game"
#define M_TXT15 "Be Gentle!"
#define M_TXT16 "Bring It On!"
#define M_TXT17 "I Own Doom!"
#define M_TXT18 "Watch Me Die!"
#define M_TXT19 "Merciless:" // Optional merciless difficulty to add to each difficulty
#define M_TXT20 "Yes"
#define M_TXT21 "No"
#define M_TXT22 "Features"
#define M_TXT23 "WARP TO LEVEL:"
#define M_TXT24 "INVULNERABLE:"
#define M_TXT25 "HEALTH BOOST:"
#define M_TXT26 "SECURITY KEYS:"
#define M_TXT27 "WEAPONS:"
#define M_TXT28 "Exit"
#define M_TXT29 "DEBUG:"
#define M_TXT30 "TEXTURE TEST:"
#define M_TXT31 "WALL BLOCKING:"
#define M_TXT32 "Center Video"
#define M_TXT33 "Messages:"
#define M_TXT34 "Status Bar:"
#define M_TXT35 "LOCK MONSTERS:"
#define M_TXT36 "SCREENSHOT:"
#define M_TXT37 "MAP EVERYTHING:"
#define M_TXT38 "MACRO PEEK:"
#define M_TXT39 "Music:"
#define M_TXT40 "WARP TO FUN:"
#define M_TXT41 "Controls"
#define M_TXT42 "Default"
#define M_TXT43 "Sensitivity"
#define M_TXT44 "Manage Pak"
#define M_TXT45 "Do not use Pak"
#define M_TXT46 "Try again"
#define M_TXT47 "Create game note"

// Doom 64 RE options

#define M_TXT48 "COLORS:"     // [GEC] NEW CHEAT CODE
#define M_TXT49 "FULL BRIGHT:"   // [GEC] NEW CHEAT CODE
#define M_TXT50 "Filtering:"   // Now Menu feature

#define M_TXT51 "Absolution"

// Early CE Menu Texts

#define M_TXT52 "Lost Levels"
#define M_TXT53 "Artifacts:"
#define M_TXT54 "Skill:"
#define M_TXT55 "Load Game"
#define M_TXT56 "Blood Style:"
#define M_TXT57 "Colored HUD:"

// [Immorpher] Additional Texts
#define M_TXT58 "Video"
#define M_TXT59 "Motion Bob:" // Motion bob scaler
#define M_TXT60 "Map Stats:" // Automap stats
#define M_TXT61 "Bonus Pak" // Bonus level hub
#define M_TXT62 "Beta 64" // Antnee's Beta 64
#define M_TXT63 "WARP TO FINAL:" // Final map warp
#define M_TXT64 "Credits" // Credits
#define M_TXT65 "Deadzone:" // Analog stick deadzone
#define M_TXT66 "Flash Level:" // Flash brightness
#define M_TXT67 "Bright Boost:" // Brightness boost using the gamma correct option
#define M_TXT68 "Autorun:" // Autorun toggle
#define M_TXT69 "Memory Pak" // Memory Pak menu to manage pak
#define M_TXT70 "HUD Margin:" // Adjust the HUD margin
#define M_TXT71 "Load Settings" // Load settings from memory pak slot
#define M_TXT72 "Save Settings" // Save settings into memory pak slot
#define M_TXT73 "Vehemence" // Vehemence community map jam
#define M_TXT74 "Show FPS:" // Frame rate counter
#define M_TXT75 "Look Mode:" // How the view looks up and down (spring or free)

const char *MenuText[] =   // 8005ABA0
{
    M_TXT00, M_TXT01, M_TXT02, M_TXT03, M_TXT04,
    M_TXT05, M_TXT06, M_TXT07, M_TXT08, M_TXT09,
    M_TXT10, M_TXT11, M_TXT12, M_TXT13, M_TXT14,
    M_TXT15, M_TXT16, M_TXT17, M_TXT18, M_TXT19,
    M_TXT20, M_TXT21, M_TXT22, M_TXT23, M_TXT24,
    M_TXT25, M_TXT26, M_TXT27, M_TXT28, M_TXT29,
    M_TXT30, M_TXT31, M_TXT32, M_TXT33, M_TXT34,
    M_TXT35, M_TXT36, M_TXT37, M_TXT38, M_TXT39,
    M_TXT40, M_TXT41, M_TXT42, M_TXT43, M_TXT44,
    M_TXT45, M_TXT46, M_TXT47, M_TXT48, M_TXT49,
	M_TXT50, M_TXT51, M_TXT52, M_TXT53, M_TXT54,
    M_TXT55, M_TXT56, M_TXT57, M_TXT58, M_TXT59,
	M_TXT60, M_TXT61, M_TXT62, M_TXT63, M_TXT64,
	M_TXT65, M_TXT66, M_TXT67, M_TXT68, M_TXT69,
	M_TXT70, M_TXT71, M_TXT72, M_TXT73, M_TXT74,
	M_TXT75
	
};

const menuitem_t Menu_Title[3] = // Title menu without controller pak save
{
    { 14, 115, 170 },   // New Game
    { 55, 115, 190 },   // Load Game
	{ 11, 115, 210 },   // Options
};

const menuitem_t Menu_TitleNoSave[3] = // Title menu with controller pak save
{
    { 14, 115, 170 },   // New Game
    {  3, 115, 190},    // Password
	{ 11, 115, 210 },   // Options
};

menuitem_t Menu_Skill[6] = // Skill select menu
{
    { 15, 102, 70 },    // Be Gentle!
    { 16, 102, 90},    // Bring it on!
    { 17, 102, 110},    // I own Doom!
    { 18, 102, 130},    // Watch me die!
    { 19, 102, 160},    // Merciless Mode Toggle
    { 6, 102, 200},    	// Return
};

const menuitem_t Menu_Episode[6] = // Episode select menu
{
    { 51, 102, 80 },    // Doom 64
    { 52, 102, 100},    // The Lost Levels
    { 62, 102, 120},    // Beta 64
    { 73, 102, 140},    // Vehemence
    { 61, 102, 160},    // Bonus Pak
    { 6, 102, 200},    	// Return
};

menuitem_t Menu_Options[8] = // Options menu
{
    { 41, 102, 60 },    // Controls
    {  1, 102, 80},    // Volume
    {  58, 102, 100},    // Video
    {  2, 102, 120},    // Display
    {  3, 102, 140},    // Password
    { 69, 102, 160},    // Memory Pak
    { 64, 102, 180},    // Credits
    {  6, 102, 200},    // Return
};

menuitem_t Menu_OptionsNoPak[7] = // Options menu
{
    { 41, 102, 60 },    // Controls
    {  1, 102, 80},    // Volume
    {  58, 102, 100},    // Video
    {  2, 102, 120},    // Display
    {  3, 102, 140},    // Password
    { 64, 102, 160},    // Credits
    {  6, 102, 200},    // Return
};

const menuitem_t Menu_MemoryPak[4] = // Memory Pak Menu
{
    { 44, 102, 60 },    // Manage Pak
    { 71, 102, 80},    // Load Settings
    { 72, 102, 100},    // Save settings
    {  6, 102, 200},    // Return
};

const menuitem_t Menu_Volume[5] = // Audio menu
{
    {  7, 102, 60 },    // Music Volume
    {  8, 102, 100},    // Sound Volume
    { 39, 102, 140},    // Music (song select)
    { 12, 102, 170},    // Default Volume
    {  6, 102, 200},    // Return
};

const menuitem_t Menu_Controls[7] = // Controls menu
{
    {  0, 102, 60 },    // Control bindings
    { 68, 102, 80 },    // Autorun
    { 43, 102, 100 },    // Sensitivity
    { 65, 102, 140},    // Deadzone
    { 75, 102, 160},    // Look Mode
    { 42, 102, 180},    // Defaults
    {  6, 102, 200},    // Return
};

const menuitem_t Menu_Video[7] =
{
    {  9, 102, 60 },    // Brightness
    { 67, 102, 100 },    // Brightness boost
    { 32, 102, 120 },    // Center Display
    { 50, 102, 140},    // Filtering
    { 59, 102, 160},    // Motion Bob
    { 66, 102, 180},    // Flash Level
    {  6, 102, 200},    // Return
};

const menuitem_t Menu_Display[8] = // 8005AA5C
{
    { 33, 102, 60},    // Messages
    { 34, 102, 80},    // Status Bar
	{ 60, 102, 100},    // Map Stats
    { 56, 102, 120},    // Blood Color
    { 57, 102, 140},    // Colored HUD
    { 70, 102, 160},    // HUD Margin
    { 13, 102, 180},    // Default Display
    {  6, 102, 200},    // Return
};

const menuitem_t Menu_Game[5] = // 8005AAA4
{
    { 11, 122, 80 },    // Options
    {  4, 122, 100},    // Main Menu
    {  5, 122, 120},    // Restart Level
    { 55, 122, 140},    // Load Game
    { 22, 122, 160},    // Features
};

const menuitem_t Menu_GameNoSave[4] =
{
    { 11, 122, 80 },    // Options
    {  4, 122, 100},    // Main Menu
    {  5, 122, 120},    // Restart Level
    { 22, 122, 140},    // Features
};

const menuitem_t Menu_Quit[2] = // 8005AAD4
{
    { 20, 142, 100},    // Yes
    { 21, 142, 120},    // No
};

const menuitem_t Menu_DeleteNote[2] = // 8005AAEC
{
    { 20, 142, 100},    // Yes
    { 21, 142, 120},    // No
};

const menuitem_t Menu_ControllerPakBad[2] = // 8005AB04
{
    { 46, 120, 100},    // Try again
    { 45, 120, 120},    // Do not use Pak
};

const menuitem_t Menu_ControllerPakFull[3] = // 8005AB1C
{
    { 44, 110, 90 },    // Manage Pak
    { 47, 110, 110},    // Create game note
    { 45, 110, 130},    // Do not use Pak
};

const menuitem_t Menu_CreateNote[3] = // 8005AB40
{
    { 20, 110, 90 },    // Yes
    { 45, 110, 110},    // Do not use Pak
    { 44, 110, 130},    // Manage Pak
};

#define MAXFEATURES 14
const menuitem_t Menu_Features[MAXFEATURES] = // 8005AB64
{
    { 23, 40, 50},      // WARP TO LEVEL
    { 54, 40, 60},      // SKILL
    { 19, 40, 70},      // Merciless mode
    { 24, 40, 80},      // INVULNERABLE
    { 25, 40, 90},      // HEALTH BOOST
    { 27, 40, 100},      // WEAPONS
    { 37, 40, 110},      // MAP EVERYTHING
    { 26, 40, 120},      // SECURITY KEYS
    { 53, 40, 130},      // ARTIFACTS
    { 31, 40, 140},      // WALL BLOCKING
    { 35, 40, 150},      // LOCK MONSTERS
    { 48, 40, 160},      // COLORS [GEC] NEW CHEAT CODE
    { 49, 40, 170},      // FULL BRIGHT [GEC] NEW CHEAT CODE
    { 74, 40, 180},      // SHOW FPS
};

menudata_t MenuData[8]; // 800A54F0
short MenuAnimationTic;   // 800a5570
short cursorpos;          // 800A5574
int m_vframe1;          // 800A5578
const menuitem_t *MenuItem;   // 800A5578
short itemlines;          // 800A5580
menufunc_t MenuCall;    // 800A5584

unsigned char linepos;            // 800A5588
int text_alpha_change_value;    // 800A558C
unsigned char MusicID;            // 800A5590
unsigned char m_actualmap;        // 800A5594
int last_ticon;         // 800A5598

skill_t startskill;     // 800A55A0
unsigned char startmap;           // 800A55A4
boolean EnableMemPak;       // 800A55A8

//-----------------------------------------

unsigned char MenuIdx = 0;                // 8005A7A4
short text_alpha = 255;           // 8005A7A8
unsigned char ConfgNumb = 0;              // 8005A7AC
char Display_X = 0;              // 8005A7B0
char Display_Y = 0;              // 8005A7B4
boolean enable_messages = true; // 8005A7B8
boolean enable_statusbar = true;// 8005A7BC
char SfxVolume = 96;             // Sound effect volume
char MusVolume = 96;             // Music volume
char brightness = 60;             // Gradient brightness now adjustable by tracing the circle
char PlayDeadzone = 10;			// Analog stick deadzone for the gameplay
char M_SENSITIVITY = 27;          // Analog stick sensitivity
int	 MotionBob = 0x100003;		// Video motion bob - 16 pixels of bob is 0x100000
char FlashLevel = 0;				// Flash reduction parameter, 0 is maximum flash brightness
boolean FeaturesUnlocked = true; // 8005A7D0
boolean runintroduction = false; // [Immorpher] New introduction sequence which gets turned on only when starting a new campaign
boolean MercilessMode = false; // [Immorpher] Returning merciless difficulty from Doom 64 Merciless Edition!
boolean BrightBoost = 0; // Brightness boost from the "gamma correct" video mode
boolean MercilessMenu = false; // Current menu setting for merciless mode, not necessarily enabled in menu
char TextureFilter = 0; // To have 3-point, nearest, or a combination of filters
char Autorun = 0; //  To have autorun on, off, or toggle
byte LookMode = LOOK_SPRING; // Vertical look: LOOK_SPRING returns to level when released, LOOK_FREE stays
byte SavedConfig[16]; // For the controller configuration
byte SavedBinds[16];  // The rest of a settings entry: the second half of the input bindings (see I_EncodeBindings)
#define SETTINGS_MARK 0xD6 // first byte of an entry that holds settings with input bindings. Entries of a game save start with 0.
char BloodStyle = 3; // Blood style: red, green, dust, combo
boolean ColoredHUD = true; // Hud color
boolean ShowStats = true; // Automap stats
boolean SettingsMode = false; // Turn on settings mode when trying to save settings
char HUDMargin = 20;			// [Immorpher] Margin for HUD
char ShowFPS = 0;				// Show the frame rate in the upper right corner

int TempConfiguration[13] = // 8005A80C
{
    PAD_LEFT, PAD_RIGHT, PAD_UP, PAD_DOWN,
    PAD_LEFT_C, PAD_RIGHT_C, PAD_UP_C, PAD_DOWN_C,
    PAD_L_TRIG, PAD_R_TRIG, PAD_A, PAD_B, PAD_Z_TRIG
};

int ActualConfiguration[13] = // 8005A840
{
    PAD_RIGHT, PAD_LEFT, PAD_UP, PAD_DOWN,
    PAD_Z_TRIG,
    PAD_RIGHT_C, PAD_UP_C, PAD_LEFT_C, PAD_DOWN_C,
    PAD_L_TRIG, PAD_R_TRIG, PAD_A, PAD_B
};

int DefaultConfiguration[6][13] = // 8005A840
{
    // Default 1
    {
        PAD_RIGHT, PAD_LEFT, PAD_UP, PAD_DOWN,
        PAD_Z_TRIG,
        PAD_RIGHT_C, PAD_UP_C, PAD_LEFT_C, PAD_DOWN_C,
        PAD_L_TRIG, PAD_R_TRIG, PAD_A, PAD_B
    },

    // Default 2
    {
        PAD_RIGHT, PAD_LEFT, PAD_UP, PAD_DOWN,
        PAD_Z_TRIG,
        PAD_RIGHT_C, PAD_UP_C,
        PAD_R_TRIG, PAD_L_TRIG,
        PAD_A, PAD_DOWN_C,
        PAD_B, PAD_LEFT_C
    },

    // Default 3
    {
        PAD_RIGHT, PAD_LEFT, PAD_UP, PAD_DOWN,
        PAD_Z_TRIG,
        PAD_UP_C, PAD_UP,
        PAD_R_TRIG,
        PAD_DOWN, PAD_LEFT_C, PAD_RIGHT_C,
        PAD_A, PAD_B
    },

    // Default 4
    {
        PAD_RIGHT_C, PAD_LEFT_C,
        PAD_UP, PAD_DOWN,
        PAD_Z_TRIG,
        PAD_UP, PAD_UP_C,
        PAD_L_TRIG,
        PAD_DOWN_C, PAD_LEFT, PAD_RIGHT,
        PAD_A, PAD_B
    },

    // Default 5
    {
        PAD_RIGHT, PAD_LEFT, PAD_UP, PAD_DOWN,
        PAD_A, PAD_RIGHT_C, PAD_UP_C, PAD_DOWN_C,
        PAD_Z_TRIG, PAD_L_TRIG, PAD_R_TRIG,
        PAD_B, PAD_LEFT_C
    },
	
    // Modern Controller
    {
        PAD_RIGHT, PAD_LEFT, PAD_UP_C, PAD_DOWN_C,
        PAD_Z_TRIG,
        PAD_B, PAD_A, PAD_UP, PAD_DOWN,
        PAD_LEFT_C, PAD_RIGHT_C, PAD_L_TRIG, PAD_R_TRIG
	}
};

//-----------------------------------------

void M_EncodeConfig(void)
{
    unsigned char i;
    int controlKey[13];


	SavedConfig[3] = (PlayDeadzone>>1) & 0x7; //0-7 - 3 bits
	SavedConfig[3] += (((HUDMargin-5)/5) & 0x3) << 3; //0-3 - 2 bits
	SavedConfig[3] += (LookMode & 0x1) << 5; // 1 bit
    SavedConfig[3] += (BloodStyle & 0x3) << 6; //0-3 - 2 bits

    SavedConfig[4] = MusVolume & 0x7F; //0-127 - 7 bits
    SavedConfig[4] += (FeaturesUnlocked & 0x1) << 7; // 1 bit
    
    SavedConfig[5] = SfxVolume & 0x7F; //0-127 - 7 bits
    SavedConfig[5] += (enable_messages & 0x1) << 7; // 1 bit

    SavedConfig[6] = brightness & 0x7F; //0-127 - 7 bits
    SavedConfig[6] += (enable_statusbar & 0x1) << 7; // 1 bit

    SavedConfig[7] = M_SENSITIVITY & 0x7F; //0-127 - 7 bits
	SavedConfig[7] += (ShowStats & 0x1) << 7; // 1 bit

    for (i = 0; i < 13; i++)
    {
        if (ActualConfiguration[i] == PAD_A)
        {
            controlKey[i] = 0;
        }
        else if (ActualConfiguration[i] == PAD_B)
        {
            controlKey[i] = 1;
        }
        else if (ActualConfiguration[i] == PAD_DOWN)
        {
            controlKey[i] = 2;
        }
        else if (ActualConfiguration[i] == PAD_DOWN_C)
        {
            controlKey[i] = 3;
        }
        else if (ActualConfiguration[i] & PAD_L_TRIG)
        {
            controlKey[i] = 4;
        }
        else if (ActualConfiguration[i] == PAD_LEFT)
        {
            controlKey[i] = 5;
        }
        else if (ActualConfiguration[i] == PAD_LEFT_C)
        {
            controlKey[i] = 6;
        }
        else if (ActualConfiguration[i] == PAD_R_TRIG)
        {
            controlKey[i] = 7;
        }
        else if (ActualConfiguration[i] == PAD_RIGHT)
        {
            controlKey[i] = 8;
        }
        else if (ActualConfiguration[i] == PAD_RIGHT_C)
        {
            controlKey[i] = 9;
        }
        else if (ActualConfiguration[i] == PAD_START)
        {
            controlKey[i] = 10;
        }
        else if (ActualConfiguration[i] == PAD_UP)
        {
            controlKey[i] = 11;
        }
        else if (ActualConfiguration[i] == PAD_UP_C)
        {
            controlKey[i] = 12;
        }
        else if (ActualConfiguration[i] == PAD_Z_TRIG)
        {
            controlKey[i] = 13;
        }
    }

    SavedConfig[8] = controlKey[0] & 0xF;
    SavedConfig[8] += (controlKey[1] & 0xF) << 4;

    SavedConfig[9] = controlKey[2] & 0xF;
    SavedConfig[9] += (controlKey[3] & 0xF) << 4;

    SavedConfig[10] = controlKey[4] & 0xF;
    SavedConfig[10] += (controlKey[5] & 0xF) << 4;

    SavedConfig[11] = controlKey[6] & 0xF;
    SavedConfig[11] += (controlKey[7] & 0xF) << 4;

    SavedConfig[12] = controlKey[8] & 0xF;
    SavedConfig[12] += (controlKey[9] & 0xF) << 4;

    SavedConfig[13] = controlKey[10] & 0xF;
    SavedConfig[13] += (controlKey[11] & 0xF) << 4;

    SavedConfig[14] = controlKey[12] & 0xF;
    SavedConfig[14] += (TextureFilter & 0x3) << 4; //0-2
    SavedConfig[14] += (Autorun & 0x3) << 6; //0-2
    
    SavedConfig[15] = (MotionBob/0x24925) & 0x7; //0-7 - 3 bits
	SavedConfig[15] += (FlashLevel & 0x7) << 3; //0-7 - 3 bits
    SavedConfig[15] += (ColoredHUD & 0x1) << 6; // 0-1 - 1bit
    SavedConfig[15] += (BrightBoost & 0x1) << 7; // 0-1 - 1bit
}

void M_DecodeConfig(boolean controls) // controls: settings entries have the controller setup, level saves do not
{
    unsigned char i;
    int controlKey[13];
	
    PlayDeadzone = (SavedConfig[3] & 0x7)<<1;
    HUDMargin = ((SavedConfig[3] >> 3) & 0x3)*5 + 5;
    LookMode = (SavedConfig[3] >> 5) & 0x1;
    BloodStyle = (SavedConfig[3] >> 6) & 0x3;

    MusVolume = SavedConfig[4] & 0x7F;
    FeaturesUnlocked = (SavedConfig[4] >> 7) & 0x1;

    SfxVolume = SavedConfig[5] & 0x7F;
    enable_messages = (SavedConfig[5] >> 7) & 0x1;

    brightness = SavedConfig[6] & 0x7F;
    enable_statusbar = (SavedConfig[6] >> 7) & 0x1;

    M_SENSITIVITY = SavedConfig[7] & 0x7F;
	ShowStats = (SavedConfig[7] >> 7) & 0x1;

    if (controls)
    {
        controlKey[0] = SavedConfig[8] & 0xF;
        controlKey[1] = (SavedConfig[8] >> 4) & 0xF;
    
        controlKey[2] = SavedConfig[9] & 0xF;
        controlKey[3] = (SavedConfig[9] >> 4) & 0xF;

        controlKey[4] = SavedConfig[10] & 0xF;
        controlKey[5] = (SavedConfig[10] >> 4) & 0xF;

        controlKey[6] = SavedConfig[11] & 0xF;
        controlKey[7] = (SavedConfig[11] >> 4) & 0xF;

        controlKey[8] = SavedConfig[12] & 0xF;
        controlKey[9] = (SavedConfig[12] >> 4) & 0xF;

        controlKey[10] = SavedConfig[13] & 0xF;
        controlKey[11] = (SavedConfig[13] >> 4) & 0xF;

        controlKey[12] = SavedConfig[14] & 0xF;

        for (i = 0; i < 13; i++)
        {
            if (controlKey[i] == 0)
            {
                ActualConfiguration[i] = PAD_A;
            }
            else if (controlKey[i] == 1)
            {
                ActualConfiguration[i] = PAD_B;
            }
            else if (controlKey[i] == 2)
            {
                ActualConfiguration[i] = PAD_DOWN;
            }
            else if (controlKey[i] == 3)
            {
                ActualConfiguration[i] = PAD_DOWN_C;
            }
            else if (controlKey[i] == 4)
            {
                ActualConfiguration[i] = PAD_L_TRIG;
            }
            else if (controlKey[i] == 5)
            {
                ActualConfiguration[i] = PAD_LEFT;
            }
            else if (controlKey[i] == 6)
            {
                ActualConfiguration[i] = PAD_LEFT_C;
            }
            else if (controlKey[i] == 7)
            {
                ActualConfiguration[i] = PAD_R_TRIG;
            }
            else if (controlKey[i] == 8)
            {
                ActualConfiguration[i] = PAD_RIGHT;
            }
            else if (controlKey[i] == 9)
            {
                ActualConfiguration[i] = PAD_RIGHT_C;
            }
            else if (controlKey[i] == 10)
            {
                ActualConfiguration[i] = PAD_START;
            }
            else if (controlKey[i] == 11)
            {
                ActualConfiguration[i] = PAD_UP;
            }
            else if (controlKey[i] == 12)
            {
                ActualConfiguration[i] = PAD_UP_C;
            }
            else if (controlKey[i] == 13)
            {
                ActualConfiguration[i] = PAD_Z_TRIG;
            }
        }
    }

    TextureFilter = (SavedConfig[14] >> 4) & 0x3;
    Autorun = (SavedConfig[14] >> 6) & 0x3;
	
    MotionBob = (SavedConfig[15] & 0x7)*0x24925; //0-7
    FlashLevel = (SavedConfig[15] >> 3) & 0x7; //0-7
    ColoredHUD = (SavedConfig[15] >> 6) & 0x1; //0-1
    BrightBoost = (SavedConfig[15] >> 7) & 0x1; //0-1

	// Set audio volumes
    wess_master_mus_vol_set(MusVolume);
	wess_master_sfx_vol_set(SfxVolume);
	
	// Set brightness boost if enabled
	if (BrightBoost)
		osViSetSpecialFeatures(OS_VI_GAMMA_ON|OS_VI_GAMMA_DITHER_ON|OS_VI_DIVOT_OFF|OS_VI_DITHER_FILTER_OFF);
	else
		osViSetSpecialFeatures(OS_VI_GAMMA_OFF|OS_VI_GAMMA_DITHER_OFF|OS_VI_DIVOT_OFF|OS_VI_DITHER_FILTER_OFF);
	
	P_RefreshBrightness(); // [Immorpher] - refresh brightness for new video options
}

int M_RunTitle(void) // 80007630
{
    int exit;
    boolean hasPak = false;
    boolean hasSave = false;

    hasPak = I_CheckControllerPak() == 0;
    hasSave = I_ReadPakFile() == 0;
    DrawerStatus = 0;
    startskill = sk_easy;
    startmap = 1;
    MenuIdx = 0;
    MenuItem =  hasPak && hasSave ? Menu_Title : Menu_TitleNoSave;
    MenuCall = M_MenuTitleDrawer;
    text_alpha = 0;
    itemlines = 3;
    cursorpos = 0;
    last_ticon = 0;

    S_StartMusic(MUS_MENU_SEQ);

    exit = MiniLoop(M_FadeInStart, M_MenuClearCall, M_MenuTicker, M_MenuGameDrawer);
    I_WIPE_FadeOutScreen();
    S_StopMusic();

    if (exit == ga_timeout)
        return ga_timeout;

    G_InitNew(startskill, startmap, ga_nothing);
    G_RunGame();

    return 0;
}

int M_ControllerPak(void) // 80007724
{
    int exit;
    int ret;
    boolean PakBad;

    PakBad = false;

    while(1)
    {
        ret = I_CheckControllerPak();

        if ((ret != PFS_ERR_NOPACK) && (ret != PFS_ERR_ID_FATAL))
            PakBad = true;

        if(ret == 0)
        {
            ret = I_ReadPakFile();

            // Free Pak_Data
            if (Pak_Data)
            {
                Z_Free(Pak_Data);
                Pak_Data = NULL;
            }

            if(ret == 0)
            {
                exit = ga_nothing;
                break;
            }

            // Create Memory Pak Note
            MenuItem = Menu_CreateNote;
            itemlines = 3;
            MenuCall = M_MenuTitleDrawer;
            cursorpos = 0;

            MiniLoop(M_FadeInStart, NULL, M_MenuTicker, M_MenuGameDrawer);
            M_FadeOutStart(8);

            if (cursorpos != 0)
            {
                exit = ga_exit;
                break;
            }

            // Check Memory and Files Used on Memory Pak
            if ((Pak_Memory > 0) && (FilesUsed != 16))
            {
                if (I_CreatePakFile() != 0)
                    goto ControllerPakBad;

                exit = ga_nothing;
                break;
            }

            // Show Memory Pak Full
            MenuItem = Menu_ControllerPakFull;
            itemlines = 3;
            MenuCall = M_MenuTitleDrawer;
            cursorpos = 0;

            MiniLoop(M_FadeInStart, NULL, M_MenuTicker, M_MenuGameDrawer);
            M_FadeOutStart(8);

            if (cursorpos != 1)
            {
                exit = ga_exit;
                break;
            }
        }
        else
        {
            if (PakBad == false)
            {
                exit = ga_exit;
                break;
            }

            // Show Memory Pak Bad
        ControllerPakBad:
            MenuItem = Menu_ControllerPakBad;
            itemlines = 2;
            MenuCall = M_MenuTitleDrawer;
            cursorpos = 0;

            MiniLoop(M_FadeInStart, NULL, M_MenuTicker, M_MenuGameDrawer);
            M_FadeOutStart(8);

            if (cursorpos != 0)
            {
                exit = ga_exit;
                break;
            }
        }
    }

    return exit;
}

int M_ButtonResponder(int buttons) // 80007960
{
    int sensitivity;
    int NewButtons;

    /* Copy Default Buttons */
    NewButtons = (buttons);

    /* Analyze Analog Stick (up / down) */
    sensitivity = (int)((buttons) << 24) >> 24;

    if (sensitivity <= -MenuDeadzone)
        NewButtons |= PAD_DOWN;
    else if (sensitivity >= MenuDeadzone)
        NewButtons |= PAD_UP;

    /* Analyze Analog Stick (left / right) */
    sensitivity = (int)(((buttons & 0xff00) >> 8) << 24) >> 24;

    if (sensitivity <= -MenuDeadzone)
        NewButtons |= PAD_LEFT;
    else if (sensitivity >= MenuDeadzone)
        NewButtons |= PAD_RIGHT;

    return NewButtons & 0xffff0000;
}

void M_AlphaInStart(void) // 800079E0
{
    text_alpha = 0;
    text_alpha_change_value = 20;
}

void M_AlphaOutStart(void) // 800079F8
{
    text_alpha = 255;
    text_alpha_change_value = -20;
}

int M_AlphaInOutTicker(void) // 80007A14
{
    if ((gamevbls < gametic) && ((gametic & 3U) == 0)) {
        MenuAnimationTic = (MenuAnimationTic + 1) & 7;
    }

    text_alpha += text_alpha_change_value;
    if (text_alpha_change_value < 0)
    {
        if (text_alpha < 0)
        {
            text_alpha = 0;
            return 8;
        }
    }
    else
    {
        if ((text_alpha_change_value > 0) && (text_alpha >= 256))
        {
            text_alpha = 255;
            return 8;
        }
    }

    return 0;
}

void M_FadeInStart(void) // 80007AB4
{
    MiniLoop(M_AlphaInStart, NULL, M_AlphaInOutTicker, M_MenuGameDrawer);
}

void M_FadeOutStart(int exitmode) // 80007AEC
{
    if (exitmode == 8)
        MiniLoop(M_AlphaOutStart, NULL, M_AlphaInOutTicker, M_MenuGameDrawer);
}

void M_SaveMenuData(void) // 80007B2C
{
    menudata_t *mdat;

    // Save Actual Menu Page
    mdat = &MenuData[MenuIdx];
    MenuIdx += 1;

    mdat->menu_item  = MenuItem;
    mdat->item_lines = itemlines;
    mdat->menu_call  = MenuCall;
    mdat->cursor_pos = cursorpos;

    // Start Menu Fade Out
    MiniLoop(M_AlphaOutStart, NULL, M_AlphaInOutTicker, M_MenuGameDrawer);
}

void M_RestoreMenuData(boolean alpha_in) // 80007BB8
{
    menudata_t *mdat;

    // Restore Previous Save Menu Page
    MenuIdx -= 1;
    mdat = &MenuData[MenuIdx];

    MenuItem  = mdat->menu_item;
    itemlines = mdat->item_lines;
    MenuCall  = mdat->menu_call;
    cursorpos = mdat->cursor_pos;

    // Start Menu Fade In
    if (alpha_in)
        MiniLoop(M_AlphaInStart, NULL, M_AlphaInOutTicker, M_MenuGameDrawer);
}

void M_MenuGameDrawer(void) // 80007C48
{
    if (DrawerStatus == 1) {
        P_Drawer();
    }
    else if (DrawerStatus == 2) {
        F_DrawerIntermission();
    }
    else if (DrawerStatus == 3) {
        F_Drawer();
    }
    else
    {
        I_ClearFrame();

        gDPPipeSync(GFX1++);
        gDPSetCycleType(GFX1++, G_CYC_FILL);
        gDPSetRenderMode(GFX1++,G_RM_NOOP,G_RM_NOOP2);
        gDPSetColorImage(GFX1++, G_IM_FMT_RGBA, G_IM_SIZ_32b, SCREEN_WD, OS_K0_TO_PHYSICAL(cfb[vid_side]));
        gDPSetFillColor(GFX1++, GPACK_RGBA5551(0,0,0,1) << 16 | GPACK_RGBA5551(0,0,0,1));
        gDPFillRectangle(GFX1++, 0, 0, SCREEN_WD-1, SCREEN_HT-1);
		
		M_DrawBackground(0, 0, 255, "TITLEBG"); // draw star background
		
        if ((MenuItem != Menu_Title && MenuItem != Menu_TitleNoSave) || MenuCall != M_MenuTitleDrawer) { // darken when not on title
            M_DrawOverlay(0, 0, 320, 240, text_alpha>>2);
        }
		else {
			M_DrawBackground(40, 15, (7*text_alpha)>>3, "TITLE"); // draw title
		}

        MenuCall();
        I_DrawFrame();
    }
}

extern mobj_t mobjhead;
extern mapthing_t *spawnlist;   // 800A5D74
extern int spawncount;          // 800A5D78
extern int gobalcheats; // [GEC]

int M_MenuTicker(void) // 80007E0C
{
    unsigned int buttons, oldbuttons;
    int exit, truebuttons, ret;
	boolean hasPak = false;
    unsigned char i;
    mobj_t *m;

    /* animate skull */
    if ((gamevbls < gametic) && ((gametic & 3U) == 0))
        MenuAnimationTic = (MenuAnimationTic + 1) & 7;

    buttons = M_ButtonResponder(ticbuttons[0]);
    oldbuttons = oldticbuttons[0] & 0xffff0000;

    /* exit menu if button press */
    if (buttons != 0)
        last_ticon = ticon;

    /* exit menu if time out */
    if ((MenuItem == Menu_Title || MenuItem == Menu_TitleNoSave) && ((ticon - last_ticon) >= 900)) // 30 * TICRATE
    {
        exit = ga_timeout;
    }
    else
    {
        /* check for movement */
        if (!(buttons & (PAD_Z_TRIG|ALL_JPAD)))
            m_vframe1 = 0;
        else
        {
            m_vframe1 = m_vframe1 - vblsinframe[0];
            if (m_vframe1 <= 0)
            {
                m_vframe1 = 0xf; // TICRATE / 2

                if (buttons & PAD_DOWN)
                {
                    cursorpos += 1;

                    if (cursorpos >= itemlines)
                        cursorpos = 0;

                    S_StartSound(NULL, sfx_switch1);
                }
                else if (buttons & PAD_UP)
                {
                    cursorpos -= 1;

                    if (cursorpos < 0)
                        cursorpos = itemlines-1;

                    S_StartSound(NULL, sfx_switch1);
                }
            }
        }

        if ((buttons & PAD_START) && !(oldticbuttons[0] & PAD_START))
        {
            if ((MenuItem == Menu_Title) ||
                (MenuItem == Menu_TitleNoSave) ||
                (MenuItem == Menu_ControllerPakBad) ||
                (MenuItem == Menu_CreateNote) ||
                (MenuItem == Menu_ControllerPakFull))
            {
                return ga_nothing;
            }
            else
            {
                if (MenuIdx != 0)
                    S_StartSound(NULL, sfx_pistol);

                return ga_exit;
            }
        }
        else
        {
			truebuttons = (0 < (buttons ^ oldbuttons));

			if (truebuttons)
				truebuttons = (0 < (buttons & ALL_BUTTONS));

			switch(MenuItem[cursorpos].casepos)
			{

			case 0: // Controller Bindings
				if (truebuttons)
				{
					S_StartSound(NULL, sfx_pistol);
					M_SaveMenuData();

					MenuCall = M_BindingsDrawer;
					cursorpos = 0;
					linepos = 0;
					M_BindingsStart();

					MiniLoop(M_FadeInStart,M_FadeOutStart,M_BindingsTicker,M_MenuGameDrawer);
					M_RestoreMenuData(true);
					return ga_nothing;
				}
				break;

			case 1: // Volume
				if (truebuttons)
				{
					S_StartSound(NULL, sfx_pistol);
					M_SaveMenuData();

					MenuItem = Menu_Volume;
					itemlines = 5;
					MenuCall = M_VolumeDrawer;
					cursorpos = 0;

					MiniLoop(M_FadeInStart,M_FadeOutStart,M_MenuTicker,M_MenuGameDrawer);
					M_RestoreMenuData(true);
					return ga_nothing;
				}
				break;

			case 2: // Display
				if (truebuttons)
				{
					S_StartSound(NULL, sfx_pistol);
					M_SaveMenuData();

					MenuItem = Menu_Display;
					itemlines = 8;
					MenuCall = M_DisplayDrawer;
					cursorpos = 0;

					MiniLoop(M_FadeInStart,M_FadeOutStart,M_MenuTicker,M_MenuGameDrawer);
					M_RestoreMenuData(true);
					return ga_nothing;
				}
				break;

			case 3: // Password
				if (truebuttons)
				{
					S_StartSound(NULL, sfx_pistol);
					M_SaveMenuData();

					MenuCall = M_PasswordDrawer;
					exit = MiniLoop(M_PasswordStart,M_PasswordStop,M_PasswordTicker,M_MenuGameDrawer);

					if (exit == ga_exit)
					{
						M_RestoreMenuData(true);
						return ga_nothing;
					}

					return exit;
				}
				break;

			case 4: // Main Menu
				if (truebuttons)
				{
					S_StartSound(NULL, sfx_pistol);
					M_SaveMenuData();

					MenuItem = Menu_Quit;
					itemlines = 2;
					MenuCall = M_MenuTitleDrawer;
					cursorpos = 1;

					exit = MiniLoop(M_FadeInStart,M_FadeOutStart,M_MenuTicker,M_MenuGameDrawer);
					M_RestoreMenuData((exit == ga_exit));
					if (exit == ga_exit) {
						return ga_nothing;
					}

					return ga_exitdemo;//ga_exitdemo;
				}
				break;

			case 5: // Restart Level - [Immorpher] Updated restart level so player can change difficulty at will
				if (truebuttons)
				{
					
					S_StartSound(NULL, sfx_pistol);
					M_SaveMenuData();

					MenuItem = Menu_Skill;
					itemlines = 6;
					MenuCall = M_MenuTitleDrawer;
					cursorpos = gameskill;  // Set default to current difficulty

					exit = MiniLoop(M_FadeInStart, M_FadeOutStart, M_MenuTicker, M_MenuGameDrawer);

					if (exit == ga_exit && cursorpos > 3) { // If not on a difficulty exit to menu
						M_RestoreMenuData((exit == ga_exit));
						return ga_nothing;
					}
					
					gameskill = cursorpos;
					
					startmap = gamemap;
					startskill = gameskill;
					
					return ga_warped;
				}
				break;

			case 6: // Return
				if (truebuttons)
				{
					S_StartSound(NULL, sfx_pistol);
					return ga_exit;
				}
				break;

			case 7: // Music Volume
				if (buttons & ALL_FORWARD)
				{
					if (MusVolume < 127)
					{
						MusVolume += 1;
						wess_master_mus_vol_set(MusVolume);
						S_StartSound(NULL, sfx_secmove);
						return ga_nothing;
					}
				}
				else if (buttons & ALL_BACK)
				{
					if (MusVolume > 0)
					{
						MusVolume -= 1;
						wess_master_mus_vol_set(MusVolume);
						S_StartSound(NULL, sfx_secmove);
						return ga_nothing;
					}
				}
				break;

			case 8: // Sound Volume
				if (buttons & ALL_FORWARD)
				{
					if (SfxVolume < 127)
					{
						SfxVolume += 1;
						wess_master_sfx_vol_set(SfxVolume);
						S_StartSound(NULL, sfx_secmove);
						return ga_nothing;
					}
				}
				else if (buttons & ALL_BACK)
				{
					if (SfxVolume > 0)
					{
						SfxVolume -= 1;
						wess_master_sfx_vol_set(SfxVolume);
						S_StartSound(NULL, sfx_secmove);
						return ga_nothing;
					}
				}
				break;

			case 9: // Brightness
				if (buttons & ALL_FORWARD)
				{
					if (brightness < 127)
					{
						brightness += 1;
						P_RefreshBrightness();
						S_StartSound(NULL, sfx_secmove);
						return ga_nothing;
					}
				}
				else if (buttons & ALL_BACK)
				{
					if (brightness > 0)
					{
						brightness -= 1;
						P_RefreshBrightness();
						S_StartSound(NULL, sfx_secmove);
						return ga_nothing;
					}
				}
				break;

			case 11: // Options
				if (truebuttons)
				{
					S_StartSound(NULL, sfx_pistol);
					M_SaveMenuData();
					
					// Check if memory pak is in and change options menu accordingly
					hasPak = I_CheckControllerPak() == 0;

					MenuItem = hasPak ? Menu_Options : Menu_OptionsNoPak;
					itemlines = hasPak ? 8 : 7;
					MenuCall = M_MenuTitleDrawer;
					cursorpos = 0;

					exit = MiniLoop(M_FadeInStart, M_FadeOutStart, M_MenuTicker, M_MenuGameDrawer);
					M_RestoreMenuData((exit == ga_exit));

					if (exit == ga_exit)
						return ga_nothing;

					return exit;
				}
				break;

			case 12: // Default Audio
				if (truebuttons)
				{
					S_StartSound(NULL, sfx_switch2);

					SfxVolume = 100;
					MusVolume = 100;

					wess_master_mus_vol_set(MusVolume);
					wess_master_sfx_vol_set(SfxVolume);

					return ga_nothing;
				}
				break;

			case 13: // Default Display
				if (truebuttons)
				{
					S_StartSound(NULL, sfx_switch2);

					enable_messages = true;
					enable_statusbar = true;

					BloodStyle = 3;
					ColoredHUD = 1;
					ShowStats = 1;
					HUDMargin = 20;
					
					return ga_nothing;
				}
				break;

			case 14: // New Game
				if (truebuttons)
				{

					S_StartSound(NULL, sfx_pistol);
					M_SaveMenuData();

					// Check ControllerPak
					EnableMemPak = (M_ControllerPak() == 0);

					MenuItem = Menu_Episode;
					itemlines = 6;
					MenuCall = M_MenuTitleDrawer;
					cursorpos = 0;

					exit = MiniLoop(M_FadeInStart, M_MenuClearCall, M_MenuTicker, M_MenuGameDrawer);
					M_RestoreMenuData((exit == ga_exit));
					
					if (exit == ga_exit)
						return ga_nothing;

					return exit;
				}
				break;

			case 51: // DOOM 64
				if (truebuttons)
				{
					startmap = MenuItem[cursorpos].casepos == 52 ? 34 : 1;
					
					S_StartSound(NULL, sfx_pistol);
					M_SaveMenuData();

					MenuItem = Menu_Skill;
					itemlines = 6;
					MenuCall = M_MenuTitleDrawer;
					cursorpos = 2;

					exit = MiniLoop(M_FadeInStart, M_MenuClearCall, M_MenuTicker, M_MenuGameDrawer);
					M_RestoreMenuData((exit == ga_exit));
					
					if (exit == ga_exit)
						return ga_nothing;
					
					nextmap = 1; // [Immorpher] For running introduction for Doom 64
					runintroduction = true; // [Immorpher] turn introduction on

					return exit;
				}
				break;
			case 52: // The Lost Levels
				if (truebuttons)
				{
					startmap = MenuItem[cursorpos].casepos == 52 ? LOSTLEVEL : 1;
					
					S_StartSound(NULL, sfx_pistol);
					M_SaveMenuData();

					MenuItem = Menu_Skill;
					itemlines = 6;
					MenuCall = M_MenuTitleDrawer;
					cursorpos = 2;

					exit = MiniLoop(M_FadeInStart, M_MenuClearCall, M_MenuTicker, M_MenuGameDrawer);
					M_RestoreMenuData((exit == ga_exit));
					
					if (exit == ga_exit)
						return ga_nothing;
					
					nextmap = LOSTLEVEL; // [Immorpher] For running introduction
					runintroduction = true; // [Immorpher] turn introduction on
					
					return exit;
				}
				break;

			case 15: // Be Gentle!
			case 16: // Bring it on!
			case 17: // I own Doom!
			case 18: // Watch me die!
				if (truebuttons)
				{
					startskill = MenuItem[cursorpos].casepos - 15;
					S_StartSound(NULL, sfx_pistol);
					return ga_restart;
				}
				break;
				
			case 19: // Merciless mode
				if (truebuttons)
				{
					S_StartSound(NULL, sfx_switch2);
					MercilessMenu ^= true; // Enable/disable merciless mode on next level load
					return ga_nothing;
				}
				break;

			case 20: // Yes
			case 46: // Try again
			case 47: // Create game note
				if (truebuttons)
				{
					S_StartSound(NULL, sfx_pistol);
					return ga_exitdemo; //ga_exitdemo;
				}
				break;

			case 21: // No
			case 45: // Do not use Pak
				if (truebuttons)
				{
					S_StartSound(NULL, sfx_pistol);
					return ga_exit;
				}
				break;

			case 22: // Features
				if (truebuttons)
				{
					S_StartSound(NULL, sfx_pistol);
					M_SaveMenuData();

					players[0].cheats &= 0xffff1fff;

					MenuItem = Menu_Features;
					itemlines = MAXFEATURES;
					MenuCall = M_FeaturesDrawer;
					cursorpos = 0;
					m_actualmap = gamemap;

					exit = MiniLoop(M_FadeInStart,M_FadeOutStart,M_MenuTicker,M_MenuGameDrawer);
					M_RestoreMenuData((exit == 8));

					if (exit == 8)
						return ga_nothing;

					return exit;
				}
				break;

			case 23: // WARP TO LEVEL
				if (buttons ^ oldbuttons)
				{
					if (buttons & PAD_LEFT)
					{
						int newmap = TX_PrevMap(m_actualmap);

						if (newmap >= 0)
						{
							m_actualmap = newmap;
							S_StartSound(NULL, sfx_switch2);
						}
						return ga_nothing;
					}
					else if (buttons & PAD_RIGHT)
					{
						int newmap = TX_NextMap(m_actualmap);	/* next map in DOOM64.TXT, after the last one back to the first */

						if (newmap >= 0)
						{
							m_actualmap = newmap;
							S_StartSound(NULL, sfx_switch2);
						}
						return ga_nothing;
					}
					else if (buttons & ALL_CBUTTONS)
					{
						gamemap = m_actualmap;
						startmap = m_actualmap;
						return ga_warped;
					}
				}
				break;

			case 24: // INVULNERABLE
				if (((gamemap != 32) & truebuttons))
				{
					players[0].cheats ^= CF_GODMODE;
					S_StartSound(NULL, sfx_switch2);
					return ga_nothing;
				}
				break;

			case 25: // HEALTH BOOST
				if (truebuttons)
				{
					players[0].cheats |= CF_HEALTH;
					players[0].health = 100;
					players[0].mo->health = 100;
					S_StartSound(NULL, sfx_switch2);
					return ga_nothing;
				}
				break;

			case 26: // SECURITY KEYS
				/* Not available in the release code */
				/*
				Reconstructed code based on Psx Doom
				*/
				if (truebuttons)
				{
					players[0].cheats |= CF_ALLKEYS;

					for (m = mobjhead.next; m != &mobjhead; m = m->next)
					{
						switch (m->type)
						{
						case MT_ITEM_BLUECARDKEY:
							players[0].cards[it_bluecard] = true;
							break;
						case MT_ITEM_REDCARDKEY:
							players[0].cards[it_redcard] = true;
							break;
						case MT_ITEM_YELLOWCARDKEY:
							players[0].cards[it_yellowcard] = true;
							break;
						case MT_ITEM_YELLOWSKULLKEY:
							players[0].cards[it_yellowskull] = true;
							break;
						case MT_ITEM_REDSKULLKEY:
							players[0].cards[it_redskull] = true;
							break;
						case MT_ITEM_BLUESKULLKEY:
							players[0].cards[it_blueskull] = true;
							break;
						default:
							break;
						}
					}

					for (i = 0; i < spawncount; i++)
					{
						switch (spawnlist[i].type)
						{
						case 5:
							players[0].cards[it_bluecard] = true;
							break;
						case 13:
							players[0].cards[it_redcard] = true;
							break;
						case 6:
							players[0].cards[it_yellowcard] = true;
							break;
						case 39:
							players[0].cards[it_yellowskull] = true;
							break;
						case 38:
							players[0].cards[it_redskull] = true;
							break;
						case 40:
							players[0].cards[it_blueskull] = true;
							break;
						default:
							break;
						}
					}

					S_StartSound(NULL, sfx_switch2);
					return ga_nothing;
				}
				break;

			case 27: // WEAPONS
				if (truebuttons)
				{
					players[0].cheats |= CF_WEAPONS;

					for(i = 0; i < NUMWEAPONS; i++) {
						players[0].weaponowned[i] = true;
					}

					for(i = 0; i < NUMAMMO; i++) {
						players[0].ammo[i] = players[0].maxammo[i];
					}

					S_StartSound(NULL, sfx_switch2);
					return ga_nothing;
				}
				break;

			case 28: // Exit
				/* nothing special */
				break;

			case 29: // DEBUG
				/* Not available in the release code */
				if (truebuttons)
				{
					players[0].cheats ^= CF_DEBUG;
					S_StartSound(NULL, sfx_switch2);
					return ga_nothing;
				}
				break;

			case 30: // TEXTURE TEST
				/* Not available in the release code */
				if (truebuttons)
				{
					players[0].cheats ^= CF_TEX_TEST;
					S_StartSound(NULL, sfx_switch2);
					return ga_nothing;
				}
				break;

			case 31: // WALL BLOCKING
				/* Not available in the release code */
				/*
				In my opinion it must have been the NOCLIP cheat code
				*/
				if (truebuttons)
				{
					players[0].cheats ^= CF_WALLBLOCKING;
					players[0].mo->flags ^= MF_NOCLIP;
					S_StartSound(NULL, sfx_switch2);
					return ga_nothing;
				}
				break;

			case 32: // Center Display
				if (truebuttons)
				{
					S_StartSound(NULL, sfx_pistol);
					M_SaveMenuData();

					MenuCall = M_CenterDisplayDrawer;

					MiniLoop(M_FadeInStart,M_FadeOutStart,M_CenterDisplayTicker,M_MenuGameDrawer);
					M_RestoreMenuData(true);

					return ga_nothing;
				}
				break;

			case 33: // Messages
				if (truebuttons)
				{
					S_StartSound(NULL, sfx_switch2);
					enable_messages ^= true;
					return ga_nothing;
				}
				break;

			case 34: // Status Bar
				if (truebuttons)
				{
					S_StartSound(NULL, sfx_switch2);
					enable_statusbar ^= true;
					return ga_nothing;
				}
				break;

			case 56: // Blood Style
				if ((buttons ^ oldbuttons) && (buttons & ALL_FORWARD))
				{
					BloodStyle += 1;
					S_StartSound(NULL, sfx_switch2);
					
					if (BloodStyle > 3)
					{
						BloodStyle = 0;
					}
					
					return ga_nothing;
				}
				else if ((buttons ^ oldbuttons) && (buttons & ALL_BACK))
				{
					S_StartSound(NULL, sfx_switch2);
					if (BloodStyle == 0)
					{
						BloodStyle = 3;
					}
					else
					{
						BloodStyle -= 1;
					}
					return ga_nothing;
				}
				break;

			case 57: // Colored HUD
				if (truebuttons)
				{
					S_StartSound(NULL, sfx_switch2);
					ColoredHUD ^= true; // Turn colored HUD on or off
					return ga_nothing;
				}
				break;

			case 35: // LOCK MONSTERS
				/* Not available in the release code */
				/*
				Reconstructed code based on Doom 64 Ex
				*/
				if (truebuttons)
				{
					players[0].cheats ^= CF_LOCKMOSTERS;
					S_StartSound(NULL, sfx_switch2);
					return ga_nothing;
				}
				break;

			case 36: // SCREENSHOT
				/* Not available in the release code */
				if (truebuttons)
				{
					players[0].cheats ^= CF_SCREENSHOT;
					S_StartSound(NULL, sfx_switch2);
					return ga_nothing;
				}
				break;

			case 37: // MAP EVERYTHING
				if (truebuttons)
				{
					players[0].cheats ^= CF_ALLMAP;
					S_StartSound(NULL, sfx_switch2);
					return ga_nothing;
				}
				break;

			case 38: // MACRO PEEK
				/* Not available in the release code */
				if (truebuttons)
				{
					players[0].cheats ^= CF_MACROPEEK;
					S_StartSound(NULL, sfx_switch2);
					return ga_nothing;
				}
				break;

			case 39: // Music (song select in the Volume menu)
				/* Not available in the release code */
				/*
				Reconstructed code in my interpretation
				*/
				if (buttons ^ oldbuttons)
				{
					if (buttons & PAD_LEFT)
					{
						MusicID -= 1;
						if (MusicID > 0)
						{
							S_StartSound(NULL, sfx_switch2);
							return ga_nothing;
						}
						MusicID = 1;
					}
					else if (buttons & PAD_RIGHT)
					{
						MusicID += 1;
						if (MusicID <= S_MusicTestMax())
						{
							S_StartSound(NULL, sfx_switch2);
							return ga_nothing;
						}
						MusicID = S_MusicTestMax();
					}
					else if (buttons & ALL_CBUTTONS)
					{
						S_StopMusic();
						S_StartMusic(MusicID+(NUMSFX-1));
						return ga_nothing;
					}
				}
				break;

			case 41: // Control Stick
				if (truebuttons)
				{
					S_StartSound(NULL, sfx_pistol);
					M_SaveMenuData();

					MenuItem = Menu_Controls;
					itemlines = 7;
					MenuCall = M_ControlsDrawer;
					cursorpos = 0;

					MiniLoop(M_FadeInStart, M_FadeOutStart, M_MenuTicker, M_MenuGameDrawer);
					M_RestoreMenuData(true);

					return ga_nothing;
				}
				break;

			case 42: // Default Control Stick
				if (truebuttons)
				{
					S_StartSound(NULL, sfx_switch2);
					M_SENSITIVITY = 27;
					PlayDeadzone = 10;
					LookMode = LOOK_SPRING;
					I_DefaultBindings();
				}
				break;

			case 43: // Sensitivity
				if (buttons & ALL_FORWARD)
				{
					if (M_SENSITIVITY < 127)
					{
						M_SENSITIVITY += 1;
						S_StartSound(NULL, sfx_secmove);
						return ga_nothing;
					}
				}
				else if (buttons & ALL_BACK)
				{
				   if (M_SENSITIVITY > 0)
					{
						M_SENSITIVITY -= 1;
						S_StartSound(NULL, sfx_secmove);
						return ga_nothing;
					}
				}
				break;

			case 44: // Manage Pak
				if (truebuttons)
				{
					S_StartSound(NULL, sfx_pistol);
					M_SaveMenuData();

					MenuCall = M_ControllerPakDrawer;
					linepos = 0;
					cursorpos = 0;

					exit = MiniLoop(M_FadeInStart, M_FadeOutStart, M_ScreenTicker, M_MenuGameDrawer);
					M_RestoreMenuData((exit == 8));

					if (exit == 8)
						return ga_nothing;

					return exit;
				}
				break;

			case 48: // COLORS [GEC] NEW CHEAT CODE
				if (truebuttons)
				{
				players[0].cheats ^= CF_NOCOLORS;
				gobalcheats ^= CF_NOCOLORS;
				P_RefreshBrightness();
				S_StartSound(NULL, sfx_switch2);
				return ga_nothing;
				}
				break;

			case 49: // FULL BRIGHT [GEC] NEW CHEAT CODE
				if (truebuttons)
				{
					players[0].cheats ^= CF_FULLBRIGHT;
					gobalcheats ^= CF_FULLBRIGHT;
					P_RefreshBrightness();
					S_StartSound(NULL, sfx_switch2);
					return ga_nothing;
				}
				break;

			case 74: // SHOW FPS
				if (truebuttons)
				{
					ShowFPS ^= 1;
					S_StartSound(NULL, sfx_switch2);
					return ga_nothing;
				}
				break;

			case 50: // Texture Filter
				if ((buttons ^ oldbuttons) && (buttons & ALL_FORWARD))
				{
					TextureFilter += 1;
					S_StartSound(NULL, sfx_switch2);
					
					if (TextureFilter > 2)
					{
						TextureFilter = 0;
					}
					
					return ga_nothing;
				}
				else if ((buttons ^ oldbuttons) && (buttons & ALL_BACK))
				{
					TextureFilter -= 1;
					S_StartSound(NULL, sfx_switch2);
					if (TextureFilter < 0)
					{
						TextureFilter = 2;
					}
					return ga_nothing;
				}
				break;

			case 53: // ARTIFACTS
				if (truebuttons)
				{
					players[0].artifacts |= 4;
					players[0].artifacts |= 2;
					players[0].artifacts |= 1;

					S_StartSound(NULL, sfx_switch2);
					return ga_nothing;
				}
				break;

			case 54: // SKILL
				if (buttons ^ oldbuttons)
				{
					if (buttons & ALL_FORWARD)
					{
						if (gameskill > sk_baby || startskill > sk_baby)
						{
							startskill -= 1;
							gameskill -= 1;
							S_StartSound(NULL, sfx_switch2);
							return ga_nothing;
						}
					}
					else if (buttons & ALL_BACK)
					{
						if (gameskill < sk_hard || startskill < sk_hard)
						{
							startskill += 1;
							gameskill += 1;
							S_StartSound(NULL, sfx_switch2);
							return ga_nothing;
						}
					}
				}
				break;

			case 55: // LOAD GAME
				if (truebuttons)
				{
					S_StartSound(NULL, sfx_pistol);
					M_SaveMenuData();

					ret = I_CheckControllerPak();
					exit = ga_exit;

					if (ret == 0)
					{
						if (I_ReadPakFile() == 0)
						{
							EnableMemPak = 1;
							MenuCall = M_LoadPakDrawer;
							exit = MiniLoop(M_LoadPakStart,M_LoadPakStop,M_LoadPakTicker,M_MenuGameDrawer);
						}
						else
							exit = ga_exit;
					}

					if (exit == ga_exit)
					{
						M_RestoreMenuData(true);
						return ga_nothing;
					}

					if (EnableMemPak != 0)
					{
						return exit;
					}

					EnableMemPak = (M_ControllerPak() == 0);
					return exit;
				}
				break;
				
			case 58: // Video
				if (truebuttons)
				{
					S_StartSound(NULL, sfx_pistol);
					M_SaveMenuData();
					MenuItem = Menu_Video;
					itemlines = 7;
					MenuCall = M_VideoDrawer;
					cursorpos = 0;

					MiniLoop(M_FadeInStart,M_FadeOutStart,M_MenuTicker,M_MenuGameDrawer);
					M_RestoreMenuData(true);
					return ga_nothing;
				}
				break;
								
			case 59: // Motion bob
				if ((buttons ^ oldbuttons) && (buttons & ALL_FORWARD))
				{
					S_StartSound(NULL, sfx_switch2);
					if (MotionBob >= 0x100003)
						MotionBob = 0;
					else
						MotionBob += 0x24925;
					
					return ga_nothing;
				}
				else if ((buttons ^ oldbuttons) && (buttons & ALL_BACK))
				{
					S_StartSound(NULL, sfx_switch2);
					if (MotionBob < 0x24925)
						MotionBob = 0x100003;
					else
						MotionBob -= 0x24925;
					
					return ga_nothing;
				}
				break;

			case 60: // Show Stats
				if (truebuttons)
				{
					S_StartSound(NULL, sfx_switch2);
					ShowStats ^= true;
					
					return ga_nothing;
				}
				break;
				
			case 61: // Bonus Pak
				if (truebuttons)
				{
					startmap = MenuItem[cursorpos].casepos == 61 ? 0 : 1;
					
					S_StartSound(NULL, sfx_pistol);
					M_SaveMenuData();

					MenuItem = Menu_Skill;
					itemlines = 6;
					MenuCall = M_MenuTitleDrawer;
					cursorpos = 2;

					exit = MiniLoop(M_FadeInStart, M_MenuClearCall, M_MenuTicker, M_MenuGameDrawer);
					M_RestoreMenuData((exit == ga_exit));
					
					if (exit == ga_exit)
						return ga_nothing;
					
					nextmap = 0; // [Immorpher] For running introduction for Bonus Pak
					runintroduction = true; // [Immorpher] turn introduction on

					return exit;
				}
				break;
				
			case 62: // Beta 64
				if (truebuttons)
				{
					startmap = MenuItem[cursorpos].casepos == 62 ? BETALEVEL : 1;
					
					S_StartSound(NULL, sfx_pistol);
					M_SaveMenuData();

					MenuItem = Menu_Skill;
					itemlines = 6;
					MenuCall = M_MenuTitleDrawer;
					cursorpos = 2;

					exit = MiniLoop(M_FadeInStart, M_MenuClearCall, M_MenuTicker, M_MenuGameDrawer);
					M_RestoreMenuData((exit == ga_exit));
					
					if (exit == ga_exit)
						return ga_nothing;

					nextmap = BETALEVEL; // [Immorpher] For running introduction
					runintroduction = true; // [Immorpher] turn introduction on
					
					return exit;
				}
				break;

			case 64: // Credits
				if (truebuttons)
				{
					S_StartSound(NULL, sfx_pistol);
					M_SaveMenuData();
					exit = D_Credits();
					M_RestoreMenuData(true);
					return ga_nothing;
				}
				break;
				
			case 65: // Deadzone
				if ((buttons ^ oldbuttons) && (buttons & ALL_FORWARD))
				{
					PlayDeadzone += 2;
					S_StartSound(NULL, sfx_switch2);
					
					if (PlayDeadzone > 14)
					{
						PlayDeadzone = 0;
					}
					
					return ga_nothing;
				}
				else if ((buttons ^ oldbuttons) && (buttons & ALL_BACK))
				{
					PlayDeadzone -= 2;
					S_StartSound(NULL, sfx_switch2);
					if (PlayDeadzone < 0)
					{
						PlayDeadzone = 14;
					}
					return ga_nothing;
				}
				break;
				
			case 66: // Flash Level - behind the scenes it works in opposite direction than typical
				if ((buttons ^ oldbuttons) && (buttons & ALL_FORWARD))
				{
					FlashLevel -= 1;
					S_StartSound(NULL, sfx_switch2);
					if (FlashLevel < 0)
					{
						FlashLevel = 7;
					}
					return ga_nothing;
				}
				else if ((buttons ^ oldbuttons) && (buttons & ALL_BACK))
				{
					FlashLevel += 1;
					S_StartSound(NULL, sfx_switch2);
					if (FlashLevel > 7)
					{
						FlashLevel = 0;
					}
					return ga_nothing;
				}
				break;		

			case 67: // Brightness Boost
				if (truebuttons)
				{
					S_StartSound(NULL, sfx_switch2);
					BrightBoost ^= true; // Turn brightness boost on or off
					
					if (BrightBoost)
						osViSetSpecialFeatures(OS_VI_GAMMA_ON|OS_VI_GAMMA_DITHER_ON|OS_VI_DIVOT_OFF|OS_VI_DITHER_FILTER_OFF);
					else
						osViSetSpecialFeatures(OS_VI_GAMMA_OFF|OS_VI_GAMMA_DITHER_OFF|OS_VI_DIVOT_OFF|OS_VI_DITHER_FILTER_OFF);
					
					return ga_nothing;
				}
				break;
				
			case 75: // Look Mode
				if (truebuttons || ((buttons ^ oldbuttons) && (buttons & (ALL_FORWARD | ALL_BACK))))
				{
					S_StartSound(NULL, sfx_switch2);
					LookMode ^= 1;
					return ga_nothing;
				}
				break;

			case 68: // Autorun
				if ((buttons ^ oldbuttons) && (buttons & ALL_FORWARD))
				{
					Autorun += 1;
					S_StartSound(NULL, sfx_switch2);
					
					if (Autorun > 2)
					{
						Autorun = 0;
					}
					
					return ga_nothing;
				}
				else if ((buttons ^ oldbuttons) && (buttons & ALL_BACK))
				{
					Autorun -= 1;
					S_StartSound(NULL, sfx_switch2);
					if (Autorun < 0)
					{
						Autorun = 2;
					}
					return ga_nothing;
				}
				break;
				
			case 69: // Memory Pak menu
				if (truebuttons)
				{
					S_StartSound(NULL, sfx_pistol);
					M_SaveMenuData();

					MenuItem = Menu_MemoryPak;
					itemlines = 4;
					MenuCall = M_MemoryPakDrawer;
					cursorpos = 0;

					MiniLoop(M_FadeInStart,M_FadeOutStart,M_MenuTicker,M_MenuGameDrawer);
					M_RestoreMenuData(true);
					return ga_nothing;
				}
				break;
				
			case 70: // HUD Margin - Increments by 5
				if ((buttons ^ oldbuttons) && (buttons & ALL_FORWARD))
				{
					S_StartSound(NULL, sfx_switch2);
					if (HUDMargin > 15)
					{
						HUDMargin = 5;
					}
					else
					{
						HUDMargin += 5;
					}
					return ga_nothing;
				}
				else if ((buttons ^ oldbuttons) && (buttons & ALL_BACK))
				{
					S_StartSound(NULL, sfx_switch2);
					if (HUDMargin < 10)
					{
						HUDMargin = 20;
					}
					else
					{
						HUDMargin -= 5;
					}
					return ga_nothing;
				}
				break;	
				
			case 71: // Load Settings
				if (truebuttons)
				{
					S_StartSound(NULL, sfx_pistol);
					M_SaveMenuData();

					EnableMemPak = (M_ControllerPak() == 0); // check if Doom 64 XE note exists, if not ask if one should be made
					
					ret = I_CheckControllerPak();
					exit = ga_exit;

					if (ret == 0)
					{
						if (I_ReadPakFile() == 0)
						{
							SettingsMode = true; // set to settings loading mode
							EnableMemPak = 1;
							MenuCall = M_LoadPakDrawer;
							exit = MiniLoop(M_LoadPakStart,M_LoadPakStop,M_LoadPakTicker,M_MenuGameDrawer);
						}
						else
							exit = ga_exit;
					}

					if (exit == ga_exit)
					{
						SettingsMode = false; // return to normal mode
						M_RestoreMenuData(true);
						return ga_nothing;
					}

					if (EnableMemPak != 0)
					{
						return exit;
					}

					return exit;
				}
				break;
				
			case 72: // Save settings
				if (truebuttons)
				{
					S_StartSound(NULL, sfx_pistol);
					M_SaveMenuData();
					
					EnableMemPak = (M_ControllerPak() == 0); // check if Doom 64 XE note exists, if not ask if one should be made

					ret = I_CheckControllerPak();
					exit = ga_exit;

					if (ret == 0)
					{
						if (I_ReadPakFile() == 0)
						{
							SettingsMode = true; // set to settings saving mode
							EnableMemPak = 1;
							MenuCall = M_SavePakDrawer;
							exit = MiniLoop(M_SavePakStart,M_SavePakStop,M_SavePakTicker,M_MenuGameDrawer);
						}
						else
							exit = ga_exit;
					}

					if (exit == ga_exit)
					{
						SettingsMode = false; // return to normal mode
						M_RestoreMenuData(true);
						return ga_nothing;
					}

					if (EnableMemPak != 0)
					{
						return exit;
					}

					return exit;
				}
				break;
				
			case 73: // Vehemence
				if (truebuttons)
				{
					startmap = MenuItem[cursorpos].casepos == 73 ? VEHEMENCELEVEL : 1;
					
					S_StartSound(NULL, sfx_pistol);
					M_SaveMenuData();

					MenuItem = Menu_Skill;
					itemlines = 6;
					MenuCall = M_MenuTitleDrawer;
					cursorpos = 2;

					exit = MiniLoop(M_FadeInStart, M_MenuClearCall, M_MenuTicker, M_MenuGameDrawer);
					M_RestoreMenuData((exit == ga_exit));
					
					if (exit == ga_exit)
						return ga_nothing;

					nextmap = VEHEMENCELEVEL; // [Immorpher] For running introduction
					runintroduction = true; // [Immorpher] turn introduction on
					
					return exit;
				}
				break;
				
			}
            exit = ga_nothing;
        }
    }

    return exit;
}

void M_MenuClearCall(int exit) // 80008E6C
{
    MenuCall = NULL;
}

void M_MenuTitleDrawer(void) // 80008E7C
{
	char *text;
    const menuitem_t *item;
    unsigned char i, casepos;

    if (MenuItem == Menu_Game || MenuItem == Menu_GameNoSave)
    {
        ST_DrawString(-1, 20, "Pause", text_alpha | 0xff000000);
            ST_DrawString(-1, 200, "press \x8d to resume", text_alpha | 0xffffff00);
			MercilessMenu = MercilessMode; // Restore merciless mode option
        }
        else if (MenuItem == Menu_Skill)
        {
            ST_DrawString(-1, 20, "Choose Your Skill...", text_alpha | 0xff000000);
        }
        else if (MenuItem == Menu_Episode)
        {
            ST_DrawString(-1, 20, "Choose Campaign", text_alpha | 0xff000000);
        }
        else if ((MenuItem == Menu_Options) || (MenuItem == Menu_OptionsNoPak))
        {
            ST_DrawString(-1, 20, "Options", text_alpha | 0xff000000);
        }
        else if (MenuItem == Menu_Quit)
        {
            ST_DrawString(-1, 20, "Quit Game?", text_alpha | 0xff000000);
        }
        else if (MenuItem == Menu_DeleteNote)
        {
            ST_DrawString(-1, 20, "Delete Game Note?", text_alpha | 0xff000000);
        }
        else if (MenuItem == Menu_ControllerPakBad)
        {
            ST_DrawString(-1, 20, "Memory Pak Bad", text_alpha | 0xff000000);
        }
        else if (MenuItem == Menu_ControllerPakFull)
        {
            ST_DrawString(-1, 20, "Memory Pak Full", text_alpha | 0xff000000);
        }
        else if (MenuItem == Menu_CreateNote)
        {
            ST_DrawString(-1, 20, "Create Game Note?", text_alpha | 0xff000000);
        }

        item = MenuItem;
        for(i = 0; i < itemlines; i++)
		{        
			casepos = item->casepos;
			if (casepos == 19) // Merciless Mode
			{
				text = MercilessMenu ? "On" : "Off";
			} else
			{
				text = NULL;
			}
			
			if (text)
				ST_DrawString(item->x + 110, item->y, text, text_alpha | 0xff000000);
			
			ST_DrawString(item->x, item->y, MenuText[item->casepos], text_alpha | 0xff000000);
			item++;
		}

    ST_DrawSymbol(MenuItem[0].x -37, MenuItem[cursorpos].y -9, MenuAnimationTic + 70, text_alpha | 0xffffff00);
}

void M_FeaturesDrawer(void) // 800091C0
{
    char *text, textbuff[32];
    const menuitem_t *item;
    unsigned char i;

    ST_DrawString(-1, 20, "Features", text_alpha | 0xff000000);
    item = MenuItem;

    for(i = 0; i < itemlines; i++)
    {
        if ((item->casepos == 23) && FUNLEVEL(m_actualmap))
        {
            /* Show "WARP TO FUN" text */
            ST_Message(item->x, item->y, MenuText[40], text_alpha | 0xffffff00);
        } else if ((item->casepos == 23) && FINLEVEL(m_actualmap))
        {
            /* Show "WARP TO FINAL" text */
            ST_Message(item->x, item->y, MenuText[63], text_alpha | 0xffffff00);
        }
        else
        {
            /* Show "WARP TO LEVEL" text */
            ST_Message(item->x, item->y, MenuText[item->casepos], text_alpha | 0xffffff00);
        }

        text = textbuff;
        switch(item->casepos)
        {
            case 19: /* Merciless Mode */
                text = (!MercilessMenu) ? "OFF": "ON";
                break;
            case 23: /* WARP TO LEVEL */
                sprintf(textbuff, "%s", TX_MapName(m_actualmap));
                break;
            case 24: /* INVULNERABLE */
                text = (!(players[0].cheats & CF_GODMODE)) ? "OFF": "ON";
                break;
            case 25: /* HEALTH BOOST */
                text = (!(players[0].cheats & CF_HEALTH)) ? "-" : "100%";
                break;
            case 26: /* SECURITY KEYS */
                text = (!(players[0].cheats & CF_ALLKEYS)) ? "-" : "100%";
                break;
            case 27: /* WEAPONS */
                text = (!(players[0].cheats & CF_WEAPONS)) ? "-" : "100%";
                break;
            case 28: /* Exit */
                break;
            case 29: /* DEBUG */
                text = (!(players[0].cheats & CF_DEBUG)) ? "OFF": "ON";
                break;
            case 30: /* TEXTURE TEST */
                text = (!(players[0].cheats & CF_TEX_TEST)) ? "OFF": "ON";
                break;
            case 31: /* WALL BLOCKING */
                text = (!(players[0].mo->flags & MF_NOCLIP)) ? "ON": "OFF";
                break;
            case 35: /* LOCK MONSTERS */
                text = (!(players[0].cheats & CF_LOCKMOSTERS)) ? "OFF": "ON";
                break;
            case 36: /* SCREENSHOT */
                text = (!(players[0].cheats & CF_SCREENSHOT)) ? "OFF": "ON";
                break;
            case 37: /* MAP EVERYTHING */
                text = (!(players[0].cheats & CF_ALLMAP)) ? "OFF": "ON";
                break;
            case 38: /* MACRO PEEK */
                text = ((players[0].cheats & CF_MACROPEEK)) ? "ON": "OFF";
                break;
            // [GEC] NEW CHEAT CODES
            case 48: /* COLORS */
                text = (!(players[0].cheats & CF_NOCOLORS)) ? "ON": "OFF";
                break;

            case 49: /* FULL BRIGHT */
                text = (!(players[0].cheats & CF_FULLBRIGHT)) ? "OFF": "ON";
                break;

            case 74: /* SHOW FPS */
                text = (!ShowFPS) ? "OFF": "ON";
                break;

            case 53: /* ARTIFACTS */
                text = (!(players[0].artifacts & 1 && players[0].artifacts & 2 && players[0].artifacts & 4)) ? "-" : "100%";
                break;

            case 54: /* SKILL */
                switch (gameskill)
                {
                    case 3:
                        text = M_TXT18;
                        break;
                    case 2:
                        text = M_TXT17;
                        break;
                    case 1:
                        text = M_TXT16;
                        break;
                    case 0:
                    default:
                        text = M_TXT15;
                        break;
                }
                break;

            default:
                text = "NOT IMPLEMENTED";
                break;
        }

        ST_Message(item->x + 130, item->y, text, text_alpha | 0xffffff00);
        item++;
    }

    ST_DrawSymbol(MenuItem->x -10, MenuItem[cursorpos].y -2, 78, text_alpha | 0xffffff00);
}

void M_VolumeDrawer(void) // 800095B4
{
    const menuitem_t *item;
    unsigned char i;
    char textbuff[32];

    ST_DrawString(-1, 20, "Sound", text_alpha | 0xff000000);
    item = Menu_Volume;

    for(i = 0; i < itemlines; i++)
    {
        if (item->casepos == 39) /* Music: label with the song number one space after the colon */
        {
            sprintf(textbuff, "%s %d", MenuText[39], MusicID);
            ST_DrawString(item->x, item->y, textbuff, text_alpha | 0xff000000);
        }
        else
            ST_DrawString(item->x, item->y, MenuText[item->casepos], text_alpha | 0xff000000);
        item++;
    }

    ST_DrawSymbol(MenuItem->x - 37, MenuItem[cursorpos].y - 9, MenuAnimationTic + 70, text_alpha | 0xffffff00);

    ST_DrawSymbol(102, 80, 68, text_alpha | 0xffffff00);
    ST_DrawSymbol(((101*MusVolume)>>7) + 103, 80, 69, text_alpha | 0xffffff00);

    ST_DrawSymbol(102, 120, 68, text_alpha | 0xffffff00);
    ST_DrawSymbol(((101*SfxVolume)>>7) + 103, 120, 69, text_alpha | 0xffffff00);
}

void M_MemoryPakDrawer(void) // 800095B4
{
    const menuitem_t *item;
    unsigned char i;

    ST_DrawString(-1, 20, "Memory Pak", text_alpha | 0xff000000);
    item = Menu_MemoryPak;

    for(i = 0; i < itemlines; i++)
    {
        ST_DrawString(item->x, item->y, MenuText[item->casepos], text_alpha | 0xff000000);
        item++;
    }

    ST_DrawSymbol(MenuItem->x - 37, MenuItem[cursorpos].y - 9, MenuAnimationTic + 70, text_alpha | 0xffffff00);
}

void M_ControlsDrawer(void) // 80009738
{
    char *text;
    const menuitem_t *item;
    unsigned char i, casepos;

    ST_DrawString(-1, 20, "Controls", text_alpha | 0xff000000);

    item = Menu_Controls;

    for(i = 0; i < itemlines; i++)
    {
		casepos = item->casepos;
		if (casepos == 65) { // Deadzone
            ST_DrawNumber(item->x + 110, item->y, PlayDeadzone>>1, 0, text_alpha | 0xff000000);
        }
		
        if (casepos == 68) // Autorun
        {
			switch (Autorun)
			{
				case 2:
					text = "Toggle";
					break;
				case 1:
					text = "On";
					break;
				case 0:
				default:
					text = "Off";
					break;
			}
            ST_DrawString(item->x + 100, item->y, text, text_alpha | 0xff000000);
        }
		
        if (casepos == 75) // Look Mode
            ST_DrawString(item->x + 115, item->y, LookMode == LOOK_FREE ? "Free" : "Spring", text_alpha | 0xff000000);

        ST_DrawString(item->x, item->y, MenuText[item->casepos], text_alpha | 0xff000000);
        item++;
    }

    ST_DrawSymbol(MenuItem->x - 37, MenuItem[cursorpos].y - 9, MenuAnimationTic + 70, text_alpha | 0xffffff00);

    ST_DrawSymbol(102,120,68,text_alpha | 0xffffff00);
    ST_DrawSymbol(((101*M_SENSITIVITY)>>7) + 103, 120, 69, text_alpha | 0xffffff00);
}

void M_VideoDrawer(void) // [Immorpher] Video menu for additional options
{
    char *text;
    const menuitem_t *item;
    unsigned char i, casepos;

    ST_DrawString(-1, 20, "Video", text_alpha | 0xff000000);

    item = Menu_Video;

    for(i = 0; i < itemlines; i++)
    {
        casepos = item->casepos;

        if (casepos == 50) // Texture filtering
        {
            switch (TextureFilter)
            {
                case 2:
                    text = "Sky";
                    break;
                case 1:
                    text = "Off";
                    break;
                case 0:
                default:
                    text = "On";
                    break;
            }
        }
		else if (casepos == 67) // Bright Boost
        {
            text = BrightBoost ? "On" : "Off";
        }
        else
        {
            text = NULL;
        }

        if (text)
            ST_DrawString(item->x + 140, item->y, text, text_alpha | 0xff000000);
		
		if (casepos == 59) { // draw motion bob number
			ST_DrawNumber(item->x + 147, item->y, MotionBob/0x24925, 0, text_alpha | 0xff000000);
		}
		
		if (casepos == 66) { // draw flash level number
			ST_DrawNumber(item->x + 147, item->y, 7 - FlashLevel, 0, text_alpha | 0xff000000);
		}

        ST_DrawString(item->x, item->y, MenuText[casepos], text_alpha | 0xff000000);

        item++;
    }

	// Brightness slider
    ST_DrawSymbol(102, 80, 68, text_alpha | 0xffffff00);
    ST_DrawSymbol(((101*brightness)>>7) + 103, 80, 69, text_alpha | 0xffffff00);

    ST_DrawSymbol(Menu_Video[0].x - 37, Menu_Video[cursorpos].y - 9, MenuAnimationTic + 70, text_alpha | 0xffffff00);
}

void M_DisplayDrawer(void) // 80009884
{
    char *text;
    const menuitem_t *item;
    unsigned char i, casepos;

    ST_DrawString(-1, 20, "Display", text_alpha | 0xff000000);

    item = Menu_Display;

    for(i = 0; i < 8; i++)
    {
        casepos = item->casepos;
		
		if (casepos == 70) { // HUD Margin
            ST_DrawNumber(item->x + 147, item->y, HUDMargin/5, 0, text_alpha | 0xff000000);
        }

        if (casepos == 33) // Messages:
        {
            text = enable_messages ? "On" : "Off";
        }
        else if (casepos == 34) // Status Bar:
        {
            text = enable_statusbar ? "On" : "Off";
        }
		else if (casepos == 60) // Show automap stats
        {
            text = ShowStats ? "On" : "Off";
        }
        else if (casepos == 56) // BloodStyle
        {
			switch (BloodStyle)
            {
                case 3:
                    text = "Combo";
                    break;
                case 2:
                    text = "Dust";
                    break;
                case 1:
                    text = "Green";
                    break;
                case 0:
                default:
                    text = "Red";
                    break;
            }
        }
        else if (casepos == 57) // Colored HUD
        {
            text = ColoredHUD ? "On" : "Off";
        }
        else
        {
            text = NULL;
        }

        if (text)
            ST_DrawString(item->x + 140, item->y, text, text_alpha | 0xff000000);

        ST_DrawString(item->x, item->y, MenuText[casepos], text_alpha | 0xff000000);

        item++;
    }

    ST_DrawSymbol(Menu_Display[0].x - 37, Menu_Display[cursorpos].y - 9, MenuAnimationTic + 70, text_alpha | 0xffffff00);
}

void M_DrawBackground(int x, int y, int color, char *name) // 80009A68
{
    int width, height;
    int yh, xh, t;
    int offset;
    gfxN64_t *data;

    data = W_CacheLumpName(name, PU_CACHE);

    gDPPipeSync(GFX1++);
    gDPSetCycleType(GFX1++, G_CYC_1CYCLE);

    gDPSetTextureLUT(GFX1++, G_TT_RGBA16);
    gDPSetTexturePersp(GFX1++, G_TP_NONE);

    gDPSetAlphaCompare(GFX1++, G_AC_THRESHOLD);

    gDPSetBlendColor(GFX1++, 0, 0, 0, 0);
    gDPSetCombineMode(GFX1++, G_CC_D64COMB03, G_CC_D64COMB03);

    if (color == 0xff)
    {
        gDPSetRenderMode(GFX1++, G_RM_TEX_EDGE, G_RM_TEX_EDGE2);
    }
    else
    {
        gDPSetRenderMode(GFX1++, G_RM_XLU_SURF, G_RM_XLU_SURF2);
    }

    gDPSetPrimColorD64(GFX1++, 0, 0, color);

    width = data->width;
    height = data->height;

    // Load Palette Data
    offset = ALIGN(width * height, 8);
    gDPSetTextureImage(GFX1++, G_IM_FMT_RGBA, G_IM_SIZ_16b ,
                        1, data->texels + offset);

    gDPTileSync(GFX1++);
    gDPSetTile(GFX1++, G_IM_FMT_RGBA, G_IM_SIZ_4b, 0, 256, G_TX_LOADTILE, 0, 0, 0, 0, 0, 0, 0);

    gDPLoadSync(GFX1++);
    gDPLoadTLUTCmd(GFX1++, G_TX_LOADTILE, 255);

    gDPPipeSync(GFX1++);

    xh = ALIGN(width, 8);

    t = 0;
    while (height != 0)
    {
        if ((2048 / xh) < height)
            yh = (2048 / xh);
        else
            yh = height;

        // Load Image Data
        gDPSetTextureImage(GFX1++, G_IM_FMT_CI, G_IM_SIZ_8b ,
                        width, data->texels);

         // Clip Rectangle From Image
        gDPSetTile(GFX1++, G_IM_FMT_CI, G_IM_SIZ_8b,
                        (width + 7) / 8, 0, G_TX_LOADTILE, 0, 0, 0, 0, 0, 0, 0);

        gDPLoadSync(GFX1++);
        gDPLoadTile(GFX1++, G_TX_LOADTILE,
                    (0 << 2), (t << 2),
                    ((width - 1) << 2), (((t + yh) - 1) << 2));

        gDPPipeSync(GFX1++);
        gDPSetTile(GFX1++, G_IM_FMT_CI, G_IM_SIZ_8b,
                    (width + 7) / 8, 0, G_TX_RENDERTILE, 0, 0, 0, 0, 0, 0, 0);

        gDPSetTileSize(GFX1++, G_TX_RENDERTILE,
                       (0 << 2), (t << 2),
                       ((width - 1) << 2), (((t + yh) - 1) << 2));

        gSPTextureRectangle(GFX1++,
            (x << 2), (y << 2),
            ((width + x) << 2), ((yh + y) << 2),
            G_TX_RENDERTILE,
            (0 << 5), (t << 5),
            (1 << 10), (1 << 10));

        height -= yh;
        t += yh;
        y += yh;
    }
	
    gDPPipeSync(GFX1++);
    gDPSetCycleType(GFX1++, G_CYC_2CYCLE);
	
    globallump = -1;
}

void M_DrawOverlay(int x, int y, int w, int h, int color) // 80009F58
{
    I_CheckGFX();

    gDPPipeSync(GFX1++);

    gDPSetCycleType(GFX1++, G_CYC_1CYCLE);

    gDPSetTextureLUT(GFX1++, G_TT_RGBA16);
    gDPSetTexturePersp(GFX1++, G_TP_NONE);

    gDPSetAlphaCompare(GFX1++, G_AC_THRESHOLD);

    gDPSetBlendColor(GFX1++, 0, 0, 0, 0);
    gDPSetCombineMode(GFX1++, G_CC_D64COMB05, G_CC_D64COMB05);
    gDPSetRenderMode(GFX1++, G_RM_XLU_SURF, G_RM_XLU_SURF2);

    gDPSetPrimColorD64(GFX1++, 0, 0, color);

    gDPFillRectangle(GFX1++, x, y, w, h);
    globallump = -1;
}

int M_ScreenTicker(void) // 8000A0F8
{
    int exit;
    unsigned int buttons;
    unsigned int oldbuttons;
    OSPfsState *fState;

    if ((FilesUsed == -1) && (I_CheckControllerPak() == 0))
    {
        cursorpos = 0;
        linepos = 0;
    }

    if ((gamevbls < gametic) && ((gametic & 3U) == 0))
        MenuAnimationTic = (MenuAnimationTic + 1) & 7;

    buttons = M_ButtonResponder(ticbuttons[0]);
    oldbuttons = oldticbuttons[0] & 0xffff0000;

    if (!(buttons & ALL_JPAD))
    {
        m_vframe1 = 0;
    }
    else
    {
        m_vframe1 -= vblsinframe[0];

        if (m_vframe1 <= 0)
        {
            m_vframe1 = 0xf; // TICRATE/2

            if (buttons & PAD_DOWN)
            {
                cursorpos += 1;

                if (cursorpos < 16)
                    S_StartSound(NULL, sfx_switch1);
                else
                    cursorpos = 15;

            }
            else if (buttons & PAD_UP)
            {
                cursorpos -= 1;

                if (cursorpos < 0)
                    cursorpos = 0;
                else
                    S_StartSound(NULL, sfx_switch1);

            }
        }
    }

    if (!(buttons ^ oldbuttons) || !(buttons & PAD_START))
    {
        if (buttons ^ oldbuttons)
        {
            if(buttons == PAD_A)
            {
                fState = &FileState[cursorpos];

                if(fState->file_size != 0)
                {
                    S_StartSound(NULL, sfx_pistol);
                    M_SaveMenuData();

                    MenuItem = Menu_DeleteNote;
                    itemlines = 2;
                    MenuCall = M_MenuTitleDrawer;
                    cursorpos = 1;
                    MiniLoop(M_FadeInStart, NULL, M_MenuTicker, M_MenuGameDrawer);

                    M_FadeOutStart(8);
                    if (cursorpos == 0)
                    {
                        if (I_DeletePakFile(cursorpos) == 0)
                        {
                            fState->file_size = 0;
                        }
                        else
                        {
                            FilesUsed = -1;
                        }
                    }
                    M_RestoreMenuData(true);
                }
            }
        }
        exit = 0;
    }
    else
    {
        S_StartSound(NULL, sfx_pistol);
        exit = 8;
    }
    return exit;
}

void M_ControllerPakDrawer(void) // 8000A3E4
{
    byte idx;
    unsigned char i,j;
    OSPfsState *fState;
    char buffer [32];
    char *tmpbuf;

    ST_DrawString(-1, 20, "Manage Pak", text_alpha | 0xff000000);

    if (FilesUsed == -1)
    {
        if ((MenuAnimationTic & 2) != 0)
            ST_DrawString(-1, 114, "Memory Pak removed!", text_alpha | 0xff000000);

        ST_DrawString(-1, 210, "press \x8d to exit", text_alpha | 0xffffff00);
    }
    else
    {
        fState = &FileState[linepos];

        for(i = 0; i < 16; i++)
        {
            if (fState->file_size == 0)
            {
                D_memmove(buffer, "no save");
            }
            else
            {
                tmpbuf = buffer;

                for(j = 0; j < 16; j++)
                {
                    idx = (byte) fState->game_name[j];
                    if(idx == 0)
                        break;

                    tmpbuf[0] = Pak_Table[idx];
                    tmpbuf++;
                }

                idx = (byte) fState->ext_name[0];
                if (idx != 0)
                {
                    tmpbuf[0] = '.';
                    tmpbuf[1] = Pak_Table[idx];
                    tmpbuf += 2;
                }

                *tmpbuf = '\0';
            }

			ST_Message(48, i * 9 + 42, buffer, text_alpha | 0xff000000);

            fState++;
        }

        sprintf(buffer, "Pages Used:%d  Pages Free:%d", FileState[cursorpos].file_size >> 8, Pak_Memory);

        ST_Message(48, 188, buffer, text_alpha | 0xffffff00);
		ST_DrawSymbol(37, cursorpos * 9 + 40, 78, text_alpha | 0xffffff00);

        ST_DrawString(-1, 200, "press \x8d to exit", text_alpha | 0xffffff00);
        ST_DrawString(-1, 215, "press \x8a to delete", text_alpha | 0xffffff00);
    }
}

void M_SavePakStart(void) // 8000A6E8
{
    unsigned char i;
    int ret;
    int size;

    cursorpos = 0;
    linepos = 0;
    last_ticon = 0;

    ret = I_CheckControllerPak();
    if (ret == 0)
    {
        if (I_ReadPakFile() == 0)
        {
            size = Pak_Size / 32;

            i = 0;
            if (size != 0)
            {
                do
                {
                    if (Pak_Data[i * 32] == 0)
                        break;

                    i++;
                } while (i != size);
            }

            if (i < size)
            {
                cursorpos = i;
            }

            if (SettingsMode)
            {
                // saving settings: start on the entry that holds the settings
                for (i = 0; i < size; i++)
                {
                    if (Pak_Data[i * 32] == SETTINGS_MARK)
                    {
                        cursorpos = i;
                        break;
                    }
                }
            }
        }
    }
    else
    {
        FilesUsed = -1;
    }
	if (SettingsMode) // If settings mode, fade in from menu
		M_FadeInStart();
}

void M_SavePakStop(int exit) // 8000A7B4
{
    S_StartSound(NULL, sfx_pistol);

    if (Pak_Data)
    {
        Z_Free(Pak_Data);
        Pak_Data = NULL;
    }
}

int M_SavePakTicker(void) // 8000A804
{
    unsigned int buttons;
    unsigned int oldbuttons;
    int size;

    if ((gamevbls < gametic) && ((gametic & 3U) == 0)) {
        MenuAnimationTic = (MenuAnimationTic + 1) & 7;
    }

    buttons = M_ButtonResponder(ticbuttons[0]);
    oldbuttons = oldticbuttons[0] & 0xffff0000;

    if ((buttons != oldbuttons) && (buttons & PAD_START)) {
        return ga_exit;
    }

    if (FilesUsed == -1)
    {
        if (I_CheckControllerPak()) {
            return ga_nothing;
        }

        if (I_ReadPakFile()) {
            FilesUsed = -1;
            return ga_nothing;
        }

        cursorpos = 0;
    }

    if (!(buttons & ALL_JPAD)) {
        m_vframe1 = 0;
    }
    else
    {
        m_vframe1 -= vblsinframe[0];

        if (m_vframe1 <= 0)
        {
            m_vframe1 = 0xf; // TICRATE/2

            if (buttons & PAD_DOWN)
            {
                cursorpos += 1;

                size = (Pak_Size / 32) - 1;

                if (size < cursorpos)
                    cursorpos = size;
                else
                    S_StartSound(NULL, sfx_switch1);

            }
            else if (buttons & PAD_UP)
            {
                cursorpos -= 1;

                if (cursorpos < 0)
                    cursorpos = 0;
                else
                    S_StartSound(NULL, sfx_switch1);

            }
        }
    }

    if (last_ticon == 0)
    {
        if ((buttons != oldbuttons) && (buttons == PAD_A))
        {

            // save configuration
            M_EncodeConfig();

			if (!SettingsMode) // not in settings mode save as normal
			{
				// a game save does not hold the controller setup, that is in the settings
				SavedConfig[0] = SavedConfig[1] = SavedConfig[2] = 0;
				SavedConfig[8] = SavedConfig[9] = SavedConfig[10] = SavedConfig[11] = SavedConfig[12] = SavedConfig[13] = 0;
				SavedConfig[14] &= 0xF0;
				D_memcpy(&Pak_Data[cursorpos * 32], &SavedConfig, 16);

				// save the next password data in text format
				D_memcpy(&Pak_Data[(cursorpos * 32) + 16], &Passwordbuff, 16);
			}
			else // settings: the input bindings instead of a password
			{
				I_EncodeBindings(SavedConfig, SavedBinds);
				SavedConfig[0] = SETTINGS_MARK;
				D_memcpy(&Pak_Data[cursorpos * 32], &SavedConfig, 16);
				D_memcpy(&Pak_Data[(cursorpos * 32) + 16], &SavedBinds, 16);
			}

            if (I_SavePakFile(File_Num, PFS_WRITE, Pak_Data, Pak_Size) == 0) {
                last_ticon = ticon;
            }
            else
            {
                FilesUsed = -1;
                if (Pak_Data)
                {
                    Z_Free(Pak_Data);
                    Pak_Data = NULL;
                }
            }
        }
    }
    else if ((ticon - last_ticon) >= 60) // 2 * TICRATE
    {
        return ga_exit;
    }

    return ga_nothing;
}

void M_SavePakDrawer(void) // 8000AB44
{
    unsigned char i;
    char buffer[36];
    byte savedata[16];
    unsigned char leveltxt, skilltxt;
	boolean mercilesstxt;
	
	if (!SettingsMode) // Check if its game or settings being saved
	{
		I_ClearFrame();

		gDPPipeSync(GFX1++);
		gDPSetCycleType(GFX1++, G_CYC_FILL);
		gDPSetRenderMode(GFX1++,G_RM_NOOP,G_RM_NOOP2);
		gDPSetColorImage(GFX1++, G_IM_FMT_RGBA, G_IM_SIZ_32b, SCREEN_WD, OS_K0_TO_PHYSICAL(cfb[vid_side]));
		// Fill borders with black
		gDPSetFillColor(GFX1++, GPACK_RGBA5551(0,0,0,0) << 16 | GPACK_RGBA5551(0,0,0,0)) ;
		gDPFillRectangle(GFX1++, 0, 0, SCREEN_WD-1, SCREEN_HT-1);

		M_DrawBackground(63, 25, 128, EpisodeGraphic());

		ST_DrawString(-1, 20, "Save Game", text_alpha | 0xff000000);
	}
	else
	{
		ST_DrawString(-1, 20, "Save Settings", text_alpha | 0xff000000);
	}

    if (FilesUsed == -1)
    {
        if (MenuAnimationTic & 2)
        {
            ST_DrawString(-1, 100, "Memory Pak removed!", 0xc00000ff);
            ST_DrawString(-1, 120, "Game cannot be saved.", 0xc00000ff);
        }

        ST_DrawString(-1, 210, "press \x8d to exit", text_alpha | 0xffffff00);
    }
    else
    {
		for(i = 0; i < Pak_Size/32; i++)
        {
			leveltxt = skilltxt = 0;
			mercilesstxt = 0;
			D_memcpy(savedata, &Pak_Data[(i * 32) + 16], 16);
			if (Pak_Data[i * 32] == SETTINGS_MARK) { // settings with input bindings
				sprintf(buffer, "%02d) Settings", i+1);
			}
			else if (M_DecodePassword((byte*)&savedata, &leveltxt, &skilltxt, &mercilesstxt, 0) == 0)  {
                sprintf(buffer, "%02d) no save", i+1);
            }
			else if (leveltxt == 0) { // Level 0 used to save settings
				sprintf(buffer, "%02d) Settings", i+1);
			}
			else
			{
				switch (skilltxt)
				{
					case 3: // Watch me die
						sprintf(buffer, "%02d) Map:%02d Skill:%s", i+1, leveltxt, "WMD");
						break;
					case 2: 
						sprintf(buffer, "%02d) Map:%02d Skill:%s", i+1, leveltxt, "IOD");
						break;
					case 1:
						sprintf(buffer, "%02d) Map:%02d Skill:%s", i+1, leveltxt, "BIO");
						break;
					case 0: // Be gentle
						sprintf(buffer, "%02d) Map:%02d Skill:%s", i+1, leveltxt, "BG");
						break;
					default:
						sprintf(buffer, "%02d) Map:%02d Skill:%d", i+1, leveltxt, skilltxt);
						break;
				}
				
				if (mercilesstxt)
				{
					sprintf(buffer, "%s %s", buffer, "Merciless");
				}
			}
				

            ST_Message(45, i * 9 + 42, buffer, text_alpha | 0xff000000);
        }


        ST_DrawSymbol(34, cursorpos * 9 + 40, 78, text_alpha | 0xffffff00);

        ST_DrawString(-1, 195, "press \x8d to exit", text_alpha | 0xffffff00);
        ST_DrawString(-1, 210, "press \x8a to save", text_alpha | 0xffffff00);
    }
	
	if (!SettingsMode) // Check if its game or settings being saved
		I_DrawFrame();
}

void M_LoadPakStart(void) // 8000AEEC
{
    unsigned char i;
    int size;

    cursorpos = 0;

    size = Pak_Size / 32;

    i = 0;
    if (size != 0)
    {
        do
        {
            if (Pak_Data[i * 32])
                break;

            i++;
        } while (i != size);
    }

    if (i < size)
    {
        cursorpos = i;
    }

    M_FadeInStart();
}

void M_LoadPakStop(int exit) // 8000AF8C
{
    S_StartSound(NULL, sfx_pistol);
    M_FadeOutStart(exit);

    if (Pak_Data)
    {
        Z_Free(Pak_Data);
        Pak_Data = NULL;
    }
}

int M_LoadPakTicker(void) // 8000AFE4
{
    unsigned int buttons;
    unsigned int oldbuttons;
    int size;
    unsigned char skill, levelnum;
	boolean skmerciless;
    int exit;

    if ((gamevbls < gametic) && ((gametic & 3U) == 0)) {
        MenuAnimationTic = (MenuAnimationTic + 1) & 7;
    }

    buttons = M_ButtonResponder(ticbuttons[0]);
    oldbuttons = oldticbuttons[0] & 0xffff0000;

    if (!(buttons & ALL_JPAD))
    {
        m_vframe1 = 0;
    }
    else
    {
        m_vframe1 -= vblsinframe[0];

        if (m_vframe1 <= 0)
        {
            m_vframe1 = 0xf; // TICRATE/2

            if (buttons & PAD_DOWN)
            {
                cursorpos += 1;

                size = (Pak_Size / 32) - 1;

                if (size < cursorpos)
                    cursorpos = size;
                else
                    S_StartSound(NULL, sfx_switch1);

            }
            else if (buttons & PAD_UP)
            {
                cursorpos -= 1;

                if (cursorpos < 0)
                    cursorpos = 0;
                else
                    S_StartSound(NULL, sfx_switch1);

            }
        }
    }

    if (!(buttons ^ oldbuttons) || !(buttons & PAD_START))
    {
        if (!(buttons ^ oldbuttons) || buttons != PAD_A)
        {
            exit = ga_nothing;
        }
        else
        {
            if (Pak_Data[cursorpos * 32] == SETTINGS_MARK)
            {
                // settings with input bindings: only the settings menu loads these
                if (SettingsMode)
                {
                    D_memcpy(&SavedConfig, &Pak_Data[cursorpos * 32], 16);
                    D_memcpy(&SavedBinds, &Pak_Data[(cursorpos * 32) + 16], 16);
                    M_DecodeConfig(true);
                    I_DecodeBindings(SavedConfig, SavedBinds);
                    CurPasswordSlot = 0;
                    return ga_exit;
                }
                return ga_nothing;
            }

            // load the password data in text format
            D_memcpy(&Passwordbuff, &Pak_Data[((cursorpos * 32) + 16)], 16);

            if (M_DecodePassword(Passwordbuff, &levelnum, &skill, &skmerciless, 0) == 0)
            {
                CurPasswordSlot = 0;
                exit = ga_exit;
            }
			else if (levelnum == 0 || SettingsMode) // If level number is 0 or settings mode active only load settings
			{
				// load configuration (an older settings entry holds the controller setup too)
				D_memcpy(&SavedConfig, &Pak_Data[cursorpos * 32], 16);
				M_DecodeConfig(true);
                CurPasswordSlot = 0;
                exit = ga_exit;
			}
            else
            {
				// load configuration, but not the controller setup: that is in the settings
				D_memcpy(&SavedConfig, &Pak_Data[cursorpos * 32], 16);
				M_DecodeConfig(false);
			
                doPassword = true;
                CurPasswordSlot = 16;

                startmap = gamemap = levelnum;
                startskill = gameskill = skill;
				MercilessMode = MercilessMenu = skmerciless; // set merciless mode and menu indicator

                exit = ga_warped;
            }
        }
    }
    else
    {
        exit = ga_exit;
    }

    return exit;
}

void M_LoadPakDrawer(void) // 8000B270
{
    unsigned char i;
    char buffer[32];
    byte savedata[16];
    unsigned char leveltxt, skilltxt;
	boolean mercilesstxt;

	if (!SettingsMode) // check if settings mode is active
		ST_DrawString(-1, 20, "Load Game", text_alpha | 0xff000000);
	else
		ST_DrawString(-1, 20, "Load Settings", text_alpha | 0xff000000);

    for(i = 0; i < Pak_Size/32; i++)
    {
        if (FilesUsed == -1) {
            D_memmove(buffer, "-");
        }
        else {
			leveltxt = skilltxt = 0;
			mercilesstxt = 0;
			D_memcpy(savedata, &Pak_Data[(i * 32) + 16], 16);
			if (Pak_Data[i * 32] == SETTINGS_MARK) { // settings with input bindings
				sprintf(buffer, "%02d) Settings", i+1);
			}
			else if (M_DecodePassword((byte*)&savedata, &leveltxt, &skilltxt, &mercilesstxt, 0) == 0)  {
                sprintf(buffer, "%02d) no save", i+1);
            }
			else if (leveltxt == 0) { // Level 0 used to save settings
				sprintf(buffer, "%02d) Settings", i+1);
			}
			else
			{
				switch (skilltxt)
				{
					case 3: // Watch me die
						sprintf(buffer, "%02d) Map:%02d Skill:%s", i+1, leveltxt, "WMD");
						break;
					case 2: 
						sprintf(buffer, "%02d) Map:%02d Skill:%s", i+1, leveltxt, "IOD");
						break;
					case 1:
						sprintf(buffer, "%02d) Map:%02d Skill:%s", i+1, leveltxt, "BIO");
						break;
					case 0: // Be gentle
						sprintf(buffer, "%02d) Map:%02d Skill:%s", i+1, leveltxt, "BG");
						break;
					default:
						sprintf(buffer, "%02d) Map:%02d Skill:%d", i+1, leveltxt, skilltxt);
						break;
				}
				
				if (mercilesstxt) // if merciless mode used add it here
				{
					sprintf(buffer, "%s %s", buffer, "Merciless");
				}
			}
        }

        ST_Message(45, i * 9 + 42, buffer, text_alpha | 0xff000000);
    }

    ST_DrawSymbol(34, cursorpos * 9 + 40, 78, text_alpha | 0xffffff00);

    ST_DrawString(-1, 195, "press \x8D to exit", text_alpha | 0xffffff00);
    ST_DrawString(-1, 210, "press \x8a to load", text_alpha | 0xffffff00);
}

int M_CenterDisplayTicker(void) // 8000B4C4
{
    unsigned int buttons, oldbuttons;
    int exit;

    buttons = M_ButtonResponder(ticbuttons[0]);
    oldbuttons = oldticbuttons[0] & 0xffff0000;

    if ((buttons == oldbuttons) || !(buttons & PAD_START))
    {
        if (buttons & PAD_LEFT)
        {
            Display_X -= 1;
            if (Display_X < -16)
                Display_X = -16;
        }
        else if (buttons & PAD_RIGHT)
        {
            Display_X += 1;
            if (Display_X > 24)
                Display_X = 24;
        }

        if (buttons & PAD_UP)
        {
            Display_Y -= 1;
            if (Display_Y < -20)
                Display_Y = -20;
        }
        else if (buttons & PAD_DOWN)
        {
            Display_Y += 1;
            if (Display_Y > 12)
                Display_Y = 12;
        }

        if (buttons & ALL_JPAD)
            I_MoveDisplay(Display_X, Display_Y);

        exit = 0;
    }
    else
    {
        S_StartSound(NULL, sfx_pistol);
        exit = 8;
    }

    return exit;
}

void M_CenterDisplayDrawer(void) // 8000B604
{
    ST_DrawString(-1, 20, "Center Display", text_alpha | 0xff000000);
    ST_DrawString(-1, 114, "use control pad to adjust", text_alpha | 0xffffff00);
    ST_DrawString(-1, 210, "press \x8d to exit", text_alpha | 0xffffff00);
}

/*
 * The binding menu: one line per action, the inputs bound to it after its name. A or B on a line
 * waits for an input of either controller, which then does that action (and no longer what it did
 * before). C left clears a line. Start leaves.
 */
static boolean bind_waiting;    /* a line was picked and waits for an input */
static byte bind_prev[2 * NUMINPUTS];  /* the inputs that were held at the last tic */

void M_BindingsStart(void)
{
    bind_waiting = false;
    I_PollInputs(bind_prev);
}

int M_BindingsTicker(void)
{
    unsigned int buttons;
    unsigned int oldbuttons;
    byte down[2 * NUMINPUTS];
    int n;
    int exit = 0;

    if ((gamevbls < gametic) && ((gametic & 3U) == 0)) {
        MenuAnimationTic = (MenuAnimationTic + 1) & 7;
    }

    I_PollInputs(down);

    if (bind_waiting)
    {
        for (n = 0; n < 2 * NUMINPUTS; n++)
        {
            if (down[n] && !bind_prev[n])
            {
                I_SetBinding(n, cursorpos + 1);
                S_StartSound(NULL, sfx_switch2);
                bind_waiting = false;
                break;
            }
        }

        D_memcpy(bind_prev, down, sizeof(down));
        return 0;
    }

    buttons = M_ButtonResponder(ticbuttons[0]);

    if (!(buttons & ALL_JPAD))
    {
        m_vframe1 = 0;
    }
    else
    {
        m_vframe1 = m_vframe1 - vblsinframe[0];
        if (m_vframe1 <= 0)
        {
            m_vframe1 = 0xf; // TICRATE / 2

            if (buttons & PAD_DOWN)
            {
                if (cursorpos < NUMACTIONS - 2)
                {
                    cursorpos += 1;
                    S_StartSound(NULL, sfx_switch1);
                }
            }
            else if (buttons & PAD_UP)
            {
                if (cursorpos > 0)
                {
                    cursorpos -= 1;
                    S_StartSound(NULL, sfx_switch1);
                }
            }
        }
    }

    buttons = ticbuttons[0] & 0xffff0000;
    oldbuttons = oldticbuttons[0] & 0xffff0000;

    if (buttons & PAD_START)
    {
        I_EnsureMenuBound();
        S_StartSound(NULL, sfx_pistol);
        exit = 8;
    }
    else if ((buttons & ~oldbuttons) & (PAD_A | PAD_B))
    {
        /* wait for the input: what is held now does not count */
        bind_waiting = true;
        S_StartSound(NULL, sfx_pistol);
    }
    else if ((down[IN_CLEFT] && !bind_prev[IN_CLEFT]) || (down[NUMINPUTS + IN_CLEFT] && !bind_prev[NUMINPUTS + IN_CLEFT]))
    {
        I_ClearAction(cursorpos + 1);
        S_StartSound(NULL, sfx_switch2);
    }

    D_memcpy(bind_prev, down, sizeof(down));
    return exit;
}

void M_BindingsDrawer(void)
{
    int i, n, x;
    int y;
    int color;

    ST_DrawString(-1, 20, "Bindings", text_alpha | 0xff000000);

    for (i = 0; i < NUMACTIONS - 1; i++)
    {
        y = i * 9 + 42;

        /* the picked line blinks while it waits for an input */
        if (bind_waiting && i == cursorpos && (ticon & 8U))
            continue;

        ST_Message(44, y, ActionText[i], text_alpha | 0xff000000);

        x = 146;
        for (n = 0; n < 2 * NUMINPUTS; n++)
        {
            if (I_GetBinding(n) == i + 1 && x < 290)
                x += ST_DrawButton(x, y, n / NUMINPUTS, n % NUMINPUTS, text_alpha | 0xffffff00) + 3;
        }
    }

    ST_DrawSymbol(30, cursorpos * 9 + 40, 78, text_alpha | 0xffffff00);

    if (bind_waiting)
    {
        ST_DrawString(-1, 195, "press a button", text_alpha | 0xffffff00);
    }
    else
    {
        ST_DrawString(-1, 195, "\x8a bind   \x84 clear", text_alpha | 0xffffff00);
    }
    ST_DrawString(-1, 210, "press \x8d to exit", text_alpha | 0xffffff00);
}
