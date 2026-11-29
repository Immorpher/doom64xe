/* st_main.c -- status bar */

#include "doomdef.h"
#include "st_main.h"
#include "r_local.h"

extern void P_RefreshBrightness(void);

static sbflash_t flashCards[6];    // 800A8180
boolean tryopen[6]; // 800A81E0

spriteN64_t *sfontlump;     // 800A81F8
spriteN64_t *statuslump;   // 800A81FC
int symbolslump;    // 800A8204
int sbuttonlump;    // the small button glyphs

int err_text_x;     // 800A8208
int err_text_y;     // 800A820C

typedef struct
{
    int      x;
    int      y;
    int      w;
    int      h;
} symboldata_t;

static const symboldata_t symboldata[] = // Data for all of the symbol locations and sizes
{
    {120, 14,  13, 13}, // 0 - 0
    {134, 14,   9, 13}, // 1
    {144, 14,  14, 13}, // 2
    {159, 14,  14, 13}, // 3
    {174, 14,  16, 13}, // 4
    {191, 14,  13, 13}, // 5
    {205, 14,  13, 13}, // 6
    {219, 14,  14, 13}, // 7
    {234, 14,  14, 13}, // 8
    {  0, 29,  13, 13}, // 9
    { 67, 28,  14, 13}, // - - 10
    { 36, 28,  15, 14}, // %
    { 28, 28,   7, 14}, // !
    { 14, 29,   6, 13}, // .
    { 52, 28,  13, 13}, // ?
    { 21, 29,   6, 13}, // :
    {  0,  0,  13, 13}, // A
    { 14,  0,  13, 13}, // B
    { 28,  0,  13, 13}, // C
    { 42,  0,  14, 13}, // D
    { 57,  0,  14, 13}, // E - 20
    { 72,  0,  14, 13}, // F
    { 87,  0,  15, 13}, // G
    {103,  0,  15, 13}, // H
    {119,  0,   6, 13}, // I
    {126,  0,  13, 13}, // J
    {140,  0,  14, 13}, // K
    {155,  0,  11, 13}, // L
    {167,  0,  15, 13}, // M
    {183,  0,  16, 13}, // N
    {200,  0,  15, 13}, // O - 30
    {216,  0,  13, 13}, // P
    {230,  0,  15, 13}, // Q
    {246,  0,  13, 13}, // R
    {  0, 14,  14, 13}, // S
    { 15, 14,  14, 13}, // T
    { 30, 14,  13, 13}, // U
    { 44, 14,  15, 13}, // V
    { 60, 14,  15, 13}, // W
    { 76, 14,  15, 13}, // X
    { 92, 14,  13, 13}, // Y - 40
    {106, 14,  13, 13}, // Z
    { 83, 31,  10, 11}, // a
    { 93, 31,  10, 11}, // b
    {103, 31,  11, 11}, // c
    {114, 31,  11, 11}, // d
    {125, 31,  11, 11}, // e
    {136, 31,  11, 11}, // f
    {147, 31,  12, 11}, // g
    {159, 31,  12, 11}, // h
    {171, 31,   4, 11}, // i - 50
    {175, 31,  10, 11}, // j
    {185, 31,  11, 11}, // k
    {196, 31,   9, 11}, // l
    {205, 31,  12, 11}, // m
    {217, 31,  13, 11}, // n
    {230, 31,  12, 11}, // o
    {242, 31,  11, 11}, // p
    {  0, 43,  12, 11}, // q
    { 12, 43,  11, 11}, // r
    { 23, 43,  11, 11}, // s - 60
    { 34, 43,  10, 11}, // t
    { 44, 43,  11, 11}, // u
    { 55, 43,  12, 11}, // v
    { 67, 43,  13, 11}, // w
    { 80, 43,  13, 11}, // x
    { 93, 43,  10, 11}, // y
    {103, 43,  11, 11}, // z
    {  0, 95, 108, 11}, // Slider bar
    {108, 95,   6, 11}, // Slider gem
    {  0, 54,  32, 26}, // Skull 1 - 70
    { 32, 54,  32, 26}, // Skull 2
    { 64, 54,  32, 26}, // Skull 3
    { 96, 54,  32, 26}, // Skull 4
    {128, 54,  32, 26}, // Skull 5
    {160, 54,  32, 26}, // Skull 6
    {192, 54,  32, 26}, // Skull 7
    {224, 54,  32, 26}, // Skull 8
    {134, 97,   7, 11}, // Right arrow
    {114, 95,  20, 18}, // Select box
    {105, 80,  15, 15}, // Dpad left
    {120, 80,  15, 15}, // Dpad right
    {135, 80,  15, 15}, // Dpad up
    {150, 80,  15, 15}, // Dpad down
    { 45, 80,  15, 15}, // C left button
    { 60, 80,  15, 15}, // C right button
    { 75, 80,  15, 15}, // C up button
    { 90, 80,  15, 15}, // C down button
    {165, 80,  15, 15}, // L button
    {180, 80,  15, 15}, // R button
    {  0, 80,  15, 15}, // A button
    { 15, 80,  15, 15}, // B btton
    {195, 80,  15, 15}, // Z button
    { 30, 80,  15, 15}, // Start button
    {156, 96,  13, 13}, // Down arrow
    {143, 96,  13, 13}, // Up arrow
    {169, 96,   7, 13}, // Left arrow
    //{134, 96,   7, 13}, // Right arrow Missing On Doom 64
};

/* SBUTTON: 22 cells of 8 x 8, 7 x 7 glyphs (the digits are narrower): A, B, C left, C up, C right,
   C down, D left, D up, D right, D down, L, R, Z, Start, analog left, up, right, down, then 1 to 4 */
#define SB_DIGIT0 18
static const symboldata_t sbuttondata[22] =
{
    {  0, 0, 7, 7}, {  8, 0, 7, 7}, { 16, 0, 7, 7}, { 24, 0, 7, 7}, { 32, 0, 7, 7}, { 40, 0, 7, 7},
    { 48, 0, 7, 7}, { 56, 0, 7, 7}, { 64, 0, 7, 7}, { 72, 0, 7, 7}, { 80, 0, 7, 7}, { 88, 0, 7, 7},
    { 96, 0, 7, 7}, {104, 0, 7, 7}, {112, 0, 7, 7}, {120, 0, 7, 7}, {128, 0, 7, 7}, {136, 0, 7, 7},
    {144, 0, 4, 7}, {152, 0, 6, 7}, {160, 0, 6, 7}, {168, 0, 6, 7}
};

const int card_x[6] = {(49 << 2), (60 << 2), (71 << 2), (49 << 2), (60 << 2), (71 << 2)};      // 8005b870

void ST_Init(void) // 80029BA0
{
  sfontlump = W_CacheLumpName("SFONT",PU_STATIC);
  statuslump = W_CacheLumpName("STATUS",PU_STATIC);
  symbolslump = W_GetNumForName("SYMBOLS");
  sbuttonlump = W_GetNumForName("SBUTTON");
}

void ST_InitEveryLevel(void) // 80029C00
{
    infraredFactor = 0;
    quakeviewy = 0;
    quakeviewx = 0;
    camviewpitch = 0;
    flashCards[0].active = false;
    flashCards[1].active = false;
    flashCards[2].active = false;
    flashCards[3].active = false;
    flashCards[4].active = false;
    flashCards[5].active = false;
    tryopen[0] = false;
    tryopen[1] = false;
    tryopen[2] = false;
    tryopen[3] = false;
    tryopen[4] = false;
    tryopen[5] = false;

}

/*
====================
=
= ST_Ticker
=
====================
*/

void ST_Ticker (void) // 80029C88
{
	player_t    *player;
	int		    ind;
    int         i;

	player = &players[0];

    /* */
	/* Countdown time for the message */
	/* */
	if (player->messagetic[MSG_NEW] > -1) { // Prevent tics from going too far negative, theoretically the first one is always the highest
		for (i = 0; i < NUMMESSAGES; i++) player->messagetic[i]--;
	}

	/* */
	/* Tried to open a CARD or SKULL door? */
	/* */
	for (ind = 0; ind < NUMCARDS; ind++)
	{
		/* CHECK FOR INITIALIZATION */
		if (tryopen[ind])
		{
			tryopen[ind] = false;
			flashCards[ind].active = true;
			flashCards[ind].delay = FLASHDELAY-1;
			flashCards[ind].times = FLASHTIMES+1;
			flashCards[ind].doDraw = false;
		}
		/* MIGHT AS WELL DO TICKING IN THE SAME LOOP! */
		else if (flashCards[ind].active && !--flashCards[ind].delay)
		{
			flashCards[ind].delay = FLASHDELAY-1;
			flashCards[ind].doDraw ^= 1;
			if (!--flashCards[ind].times)
				flashCards[ind].active = false;
			if (flashCards[ind].doDraw && flashCards[ind].active)
				S_StartSound(NULL,sfx_itemup);
		}
	}

	/* */
	/* Do flashes from damage/items */
	/* */
	if (cameratarget == player->mo)
    {
        ST_UpdateFlash(); // ST_doPaletteStuff();
	}
}


/*
====================
=
= ST_Drawer
=
====================
*/
#if SHOWFPS == 1
//extern int fps;
#endif // _SHOWFPS

static char buffer[16][256];
static int debugX, debugY;//80077E5C|uGp00000a4c, 80077E68|uGp00000a58
static int debugcnt = 0;
static int debug = 0;

/* Frame rate counter (Features menu: Show FPS). Counts the frames drawn over
   about half a second and shows them as a whole number in the upper right corner, inside the HUD margin. */
static void ST_DrawFPS (void)
{
    static u32 fps_last = 0;
    static int fps_frames = 0;
    static int fps_tenths = 0;
    u32 now, ms;
    char buf[16];
    int len;

    now = osGetCount();
    fps_frames++;

    ms = (now - fps_last) / 46875; /* osGetCount runs at 46.875 MHz */
    if (ms >= 500)
    {
        if (ms < 2000) /* ignore a window that was stretched by a pause or a level load */
            fps_tenths = (fps_frames * 10000) / ms;

        fps_last = now;
        fps_frames = 0;
    }

    sprintf(buf, "%d", (fps_tenths + 5) / 10); /* whole frames per second, rounded */
    for (len = 0; buf[len]; len++);

    /* right aligned to the same margin the HUD uses, on the row of the first message */
    ST_Message(320 - HUDMargin - len*8, HUDMargin-5, buf, 0xffffff80);

}

void ST_Drawer (void) // 80029DC0
{
    byte        *src;
    player_t    *player;
    weapontype_t weapon;
	int ammo, ind;
	short ms_alpha;
    short i, j;
    unsigned char pos;

    player = &players[0];

    /* */
	/* Draw Text Message */
	/* */
    if (enable_messages)
    {
        pos = HUDMargin-5;

		if (players[0].messagetic[MSG_NEW] != players[0].messagetic[MSG_HIGH]) // [Immorpher] new global tic indicates new message to add
		{
			if (ColoredHUD == 0) // if colored hud is off make messages white
				players[0].messagecolor[MSG_NEW] = 0xFFFFFF00; // white
			
			// Sequentially shift messages to lower states
			for (i = MSG_LOW; i > 0; i--)
			{
				players[0].message[i] = players[0].message[i-1];
				players[0].messagetic[i] = players[0].messagetic[i-1];
				players[0].messagecolor[i] = players[0].messagecolor[i-1];
			}
		
		}
		
        for (i = MSG_HIGH; i < NUMMESSAGES; i++) // only draw active messages
        {
            ms_alpha = players[0].messagetic[i] << 3;
            if (ms_alpha > 0)
            {
                if (ms_alpha >= 128)
                    ms_alpha = 128;
                
                ST_Message(HUDMargin, pos, players[0].message[i], ms_alpha | players[0].messagecolor[i]); // select color bits in message style
                pos += 10; // select line number in message style
                for (j = 0; players[0].message[i][j] != '\0'; ++j)
                {
                    if (players[0].message[i][j] == '\n') pos += 10;
                }
            }
        }
    }

    if (enable_statusbar)
    {
        I_CheckGFX();

        debug = 1;//

        if (globallump != (int)sfontlump)
        {
            gDPPipeSync(GFX1++);
            gDPSetCycleType(GFX1++, G_CYC_1CYCLE);
            gDPSetTextureLUT(GFX1++, G_TT_RGBA16);
            gDPSetTexturePersp(GFX1++, G_TP_NONE);
            gDPSetAlphaCompare(GFX1++, G_AC_THRESHOLD);
            gDPSetBlendColor(GFX1++, 0, 0, 0, 0);
            gDPSetCombineMode(GFX1++, G_CC_D64COMB04, G_CC_D64COMB04);
            gDPSetRenderMode(GFX1++, G_RM_XLU_SURF_CLAMP, G_RM_XLU_SURF2_CLAMP);
        }

        src = statuslump->texels;

        gDPSetTextureImage(GFX1++, G_IM_FMT_CI, G_IM_SIZ_16b , 1, src);
        gDPSetTile(GFX1++, G_IM_FMT_CI, G_IM_SIZ_16b, 0, 0, G_TX_LOADTILE, 0, 0, 0, 0, 0, 0, 0);

        gDPLoadSync(GFX1++);
        gDPLoadBlock(GFX1++, G_TX_LOADTILE, 0, 0, 639, 0);

        gDPPipeSync(GFX1++);
        gDPSetTile(GFX1++, G_IM_FMT_CI, G_IM_SIZ_8b, 10, 0, G_TX_RENDERTILE, 0, 0, 0, 0, 0, 0, 0);
        gDPSetTileSize(GFX1++, G_TX_RENDERTILE, 0, 0, (79 << 2), (15 << 2));

        gDPSetTextureImage(GFX1++, G_IM_FMT_RGBA, G_IM_SIZ_16b , 1, src + statuslump->cmpsize);

        gDPTileSync(GFX1++);
        gDPSetTile(GFX1++, G_IM_FMT_RGBA, G_IM_SIZ_4b, 0, 256, G_TX_LOADTILE, 0, 0, 0, 0, 0, 0, 0);

        gDPLoadSync(GFX1++);
        gDPLoadTLUTCmd(GFX1++, G_TX_LOADTILE, 255);

        gDPPipeSync(GFX1++);

        /* */
        /* Gray color with alpha 144 */
        /* */
        gDPSetPrimColor(GFX1++, 0, 0, 127, 127, 127, 144);

        /* */
        /* Health */
        /* */
        gSPTextureRectangle(GFX1++, ((HUDMargin) << 2), ((220-HUDMargin) << 2),
                                    ((40+HUDMargin) << 2), ((226-HUDMargin) << 2),
                                    G_TX_RENDERTILE,
                                    (0 << 5), (0 << 5),
                                    (1 << 10), (1 << 10));

        /* */
        /* Armor */
        /* */
        gSPTextureRectangle(GFX1++, ((282-HUDMargin) << 2), ((220-HUDMargin) << 2),
                                    ((318-HUDMargin) << 2), ((226-HUDMargin) << 2),
                                    G_TX_RENDERTILE,
                                    (40 << 5), (0 << 5),
                                    (1 << 10), (1 << 10));

        /* */
        /* White color with alpha 128 */
        /* */
        gDPSetPrimColor(GFX1++, 0, 0, 255, 255, 255, 128);

        /* */
        /* Cards & skulls */
        /* */
        for (ind = 0; ind < NUMCARDS; ind++)
        {
            if (player->cards[ind] || (flashCards[ind].active && flashCards[ind].doDraw))
            {
                /* */
                /* Draw Keys Graphics */
                /* */
                gSPTextureRectangle(GFX1++, card_x[ind]+(HUDMargin<<2), ((231-HUDMargin) << 2),
                                            card_x[ind]+((9+HUDMargin) << 2), ((241-HUDMargin) << 2),
                                            G_TX_RENDERTILE,
                                            ((ind * 9) << 5), (6 << 5),
                                            (1 << 10), (1 << 10));
            }
        }

        /* */
        /* Ammo */
        /* */
        weapon = player->pendingweapon;

        if (weapon == wp_nochange)
            weapon = player->readyweapon;

        if (weaponinfo[weapon].ammo != am_noammo)
        {
            ammo = player->ammo[weaponinfo[weapon].ammo];
            if (ammo < 0)
                ammo = 0;

			 // [Immorpher] colored hud
			if (!ColoredHUD) { // skip the hud coloring
				ST_DrawNumber(160, 230-HUDMargin, ammo, 0, 0xff000080); // PACKRGBA(255,0,0,128)
			} else if (weaponinfo[weapon].ammo == am_clip) { // [Immorpher] clip ammo
				ST_DrawNumber(160, 230-HUDMargin, ammo, 0, 0x8080ab80);  // PACKRGBA(128,128,171,128)
			} else if (weaponinfo[weapon].ammo == am_shell) { // [Immorpher] shell ammo
				ST_DrawNumber(160, 230-HUDMargin, ammo, 0, 0xc4204080); // PACKRGBA(196,32,64,128)
			} else if (weaponinfo[weapon].ammo == am_cell) { // [Immorpher] cell ammo
				ST_DrawNumber(160, 230-HUDMargin, ammo, 0, 0x00c44080); // PACKRGBA(0,196,64,128)
			} else { // [Immorpher] it must be rockets
				ST_DrawNumber(160, 230-HUDMargin, ammo, 0, 0xc4800080); // PACKRGBA(196,128,0,128)
			}
        }

        /* */
        /* Health */
        /* */
		
		if (!ColoredHUD) { // skip the hud coloring
        ST_DrawNumber(20+HUDMargin, 230-HUDMargin, player->health, 0, 0xff000080); // PACKRGBA(255,0,0,128)
		} else if (player->health <= 64) { // [Immorpher] colored hud
			ST_DrawNumber(20+HUDMargin, 230-HUDMargin, player->health, 0, PACKRGBA(255-2*player->health,2*player->health,0,128)); // PACKRGBA(255 to 127,0 to 127,0,128)
		} else if (player->health <= 127) { // [Immorpher] colored hud
			ST_DrawNumber(20+HUDMargin, 230-HUDMargin, player->health, 0, PACKRGBA(255-2*player->health,((3*player->health)>>1)+32,(player->health>>1)-32,128)); // PACKRGBA(127 to 1,128 to 222,0 to 63,128)
		} else { // [Immorpher] colored hud
			ST_DrawNumber(20+HUDMargin, 230-HUDMargin, player->health, 0, PACKRGBA(0,478-2*player->health,(5*player->health-512)>>1,128)); // PACKRGBA(0, 128,64 to 244,222 to 78)
		}

        /* */
        /* Armor */
        /* */
		
		if (!ColoredHUD || player->armorpoints == 0) { // [Immorpher] No armor
			ST_DrawNumber(300-HUDMargin, 230-HUDMargin, player->armorpoints, 0, 0xff000080); // PACKRGBA(255,0,0,128)
		} else if (player->armortype == 1) { // [Immorpher] Green armor
			ST_DrawNumber(300-HUDMargin, 230-HUDMargin, player->armorpoints, 0, 0x00c44080); // PACKRGBA(0,196,64,128)
		} else { // [Immorpher] Blue armor
			ST_DrawNumber(300-HUDMargin, 230-HUDMargin, player->armorpoints, 0, 0x0040ff80); // PACKRGBA(0,64,255,128)
		}
    }

    if(debug)
    {
        for(ammo = 0; ammo < debugcnt; ammo++)
        {
            ST_Message(8, (ammo*8)+8, buffer[ammo],0x00ff00ff);
        }
    }

    if (ShowFPS)
        ST_DrawFPS();
}

#define ST_FONTWHSIZE 8

void ST_Message(int x,int y,const char *text,int color) // 8002A36C
{
    byte *src;
    byte c;
    int s,t;
    int xpos, ypos;

    if (globallump != (int)sfontlump)
    {
        gDPPipeSync(GFX1++);

        gDPSetCycleType(GFX1++, G_CYC_1CYCLE);
        gDPSetTextureLUT(GFX1++, G_TT_RGBA16);
        gDPSetTexturePersp(GFX1++, G_TP_NONE);

        gDPSetAlphaCompare(GFX1++, G_AC_THRESHOLD);
        gDPSetBlendColor(GFX1++, 0, 0, 0, 0);

        gDPSetCombineMode(GFX1++, G_CC_D64COMB04, G_CC_D64COMB04);
        gDPSetRenderMode(GFX1++, G_RM_XLU_SURF_CLAMP, G_RM_XLU_SURF2_CLAMP);

        src = sfontlump->texels;

        gDPSetTextureImage(GFX1++, G_IM_FMT_CI, G_IM_SIZ_16b , 1, src);

        gDPSetTile(GFX1++, G_IM_FMT_CI, G_IM_SIZ_16b, 0, 0, G_TX_LOADTILE, 0, 0, 0, 0, 0, 0, 0);

        gDPLoadSync(GFX1++);
        gDPLoadBlock(GFX1++, G_TX_LOADTILE, 0, 0, 1023, 0);

        gDPPipeSync(GFX1++);
        gDPSetTile(GFX1++, G_IM_FMT_CI, G_IM_SIZ_4b, 16, 0, G_TX_RENDERTILE, 0, 0, 0, 0, 0, 0, 0);
        gDPSetTileSize(GFX1++, G_TX_RENDERTILE, 0, 0, (255 << 2), (15 << 2));

        gDPSetTextureImage(GFX1++, G_IM_FMT_RGBA, G_IM_SIZ_16b , 1, (src+0x800));

        gDPTileSync(GFX1++);
        gDPSetTile(GFX1++, G_IM_FMT_RGBA, G_IM_SIZ_4b, 0, 256, G_TX_LOADTILE, 0, 0, 0, 0, 0, 0, 0);

        gDPLoadSync(GFX1++);
        gDPLoadTLUTCmd(GFX1++, G_TX_LOADTILE, 15);

        gDPPipeSync(GFX1++);

        globallump = (int)sfontlump;
    }

    gDPSetPrimColorD64(GFX1++, 0, 0, color);

    ypos = y;
    xpos = x;
    while (*text)
    {
        c = *text;

        if (c == '\n')
        {
            ypos += (ST_FONTWHSIZE+1);
            xpos = x;
        }
        else
        {
            if(c >= 'a' && c <= 'z')
                c -= (26 + 6);

            if (c >= '!' && c <= '`') /* the last glyph, a small left arrow, is '`' */
            {
                if ((c - '!') < 32)
                    t = 0;
                else
                    t = ST_FONTWHSIZE;

                s = ((c - '!') & ~32) * ST_FONTWHSIZE;

                gSPTextureRectangle(GFX1++,
                                    (xpos << 2), (ypos << 2),
                                    ((xpos + ST_FONTWHSIZE) << 2), ((ypos + ST_FONTWHSIZE) << 2),
                                    G_TX_RENDERTILE,
                                    (s << 5), (t << 5),
                                    (1 << 10), (1 << 10));
            }
            xpos += ST_FONTWHSIZE;
        }
        text++;
    }
}

void ST_DrawNumber(int x, int y, int value, int mode, int color) // 8002A79C
{
    int index, width, i;
    int number [16];

    width = 0;
    for (index = 0; index < 16; index++)
    {
        number[index] = value % 10;
        width += symboldata[number[index]].w;

        value /= 10;
		if (!value) break;
    }

    switch(mode)
	{
	    case 0:			/* Center */
	        x -= (width / 2);
        case 1:			/* Right */
            while (index >= 0)
            {
                ST_DrawSymbol(x, y, number[index], color);
                x += symboldata[number[index]].w;
                index--;
            }
            break;
        case 2:			/* Left */
            i = 0;
            while (index >= 0)
            {
                x -= symboldata[number[i]].w;
                ST_DrawSymbol(x, y, number[i], color);
                i++;
                index--;
            }
            break;
        default:
            break;
	}
}

void ST_DrawString(int x, int y, const char *text, int color) // 8002A930
{
    byte c;
    int xpos, ypos, index;
    int liney = y; /* top of the current line */

    I_CheckGFX();

    xpos = x;
    if(xpos <= -1) /* Get Center Text Position */
        xpos = ST_GetCenterTextX((byte*)text);

    while (*text)
    {
        c = *text;
        ypos = liney;

        if(c == '\n') /* line break: next line, re-center if centered */
        {
            liney += 16;
            text++;
            xpos = (x <= -1) ? ST_GetCenterTextX((byte*)text) : x;
            continue;
        }

        if(c >= 'A' && c <= 'Z')
        {
            index = (c - 'A') + 16;
        }
        else if(c >= 'a' && c <= 'z')
        {
            index = (c - 'a') + 42;
            ypos = liney + 2;
        }
        else if(c >= '0' && c <= '9')
        {
            index = (c - '0') + 0;
        }
        else if (c == '!')
        {
            index = 12;
            ypos = liney - 1;
        }
        else if (c == '-')
        {
            index = 10;
        }
        else if (c == '.')
        {
            index = 13;
        }
        else if (c == ':')
        {
            index = 15;
        }
        else if (c == '?')
        {
            index = 14;
        }
        else if (c == '%')
        {
            index = 11;
        }
        else if(c >= FIRST_SYMBOL && c <= LAST_SYMBOL)
        {
            index = (c - '0');
        }
        else
        {
            xpos += 6; /* space */
            text++;
            continue;
        }

        ST_DrawSymbol(xpos, ypos, index, color);
        xpos += symboldata[index].w;

        text++;
    }
}

int ST_GetCenterTextX(byte *text) // 8002AAF4
{
    byte c;
    int xpos, index;

    xpos = 0;
    while (*text && *text != '\n') /* centre one line at a time */
    {
        c = *text;

        if(c >= 'A' && c <= 'Z')
        {
            index = (c - 'A') + 16;
        }
        else if(c >= 'a' && c <= 'z')
        {
            index = (c - 'a') + 42;
        }
        else if(c >= '0' && c <= '9')
        {
            index = (c - '0') + 0;
        }
        else if (c == '!')
        {
            index = 12;
        }
        else if (c == '-')
        {
            index = 10;
        }
        else if (c == '.')
        {
            index = 13;
        }
        else if (c == ':')
        {
            index = 15;
        }
        else if (c == '?')
        {
            index = 14;
        }
        else if (c == '%')
        {
            index = 11;
        }
        else if(c >= FIRST_SYMBOL && c <= LAST_SYMBOL)
        {
            index = (c - '0');
        }
        else
        {
            xpos += 6; /* space */
            text++;
            continue;
        }

        xpos += symboldata[index].w;

        text++;
    }

    return (320 - xpos) / 2;
}

#define ST_MAXDMGCOUNT  144
#define ST_MAXSTRCOUNT  32
#define ST_MAXBONCOUNT  100

void ST_UpdateFlash(void) // 8002AC30
{
    player_t *plyr;
	int		cnt;
	int		bzc;
	int		bnc;


	plyr = &players[0];

	if ((plyr->powers[pw_infrared] < 120) && infraredFactor)
    {
        infraredFactor -= 4;
        if (infraredFactor < 0) {
            infraredFactor = 0;
        }

        P_RefreshBrightness();
    }

    /* invulnerability flash (white) */
	if (plyr->powers[pw_invulnerability] > 61>>FlashLevel || plyr->powers[pw_invulnerability] & 8)
	{
		FlashEnvColor = 0x203040ff; // Old PACKRGBA(128, 128, 128, 255)
	}
	/* bfg flash (green)*/
	else if(plyr->bfgcount)
    {
        FlashEnvColor = PACKRGBA(0, plyr->bfgcount, 0, 255);
    }
	else
	{
	    /* damage and strength flash (red) */
	    cnt = plyr->damagecount;

	    if (cnt)
        {
            if((cnt + 16) > ST_MAXDMGCOUNT)
                cnt = ST_MAXDMGCOUNT;
        }

        if (plyr->powers[pw_strength] <= ST_MAXSTRCOUNT)
        {
            /* slowly fade the berzerk out */
            bzc = plyr->powers[pw_strength];

            if (bzc == 1)
                bzc = 0;
        }
        else
        {
            bzc = ST_MAXSTRCOUNT;
        }

        if ((cnt != 0) || (bzc != 0))
        {
            if (bzc < cnt)
            {
                FlashEnvColor = PACKRGBA(cnt, 0, 0, 255);
            }
            else
            {
                FlashEnvColor = PACKRGBA(bzc, 0, 0, 255);
            }
        }
        /* suit flash (green) */
        else if(plyr->powers[pw_ironfeet] > 61>>FlashLevel || plyr->powers[pw_ironfeet] & 8)
        {
            FlashEnvColor = 0x002004ff;  // PACKRGBA(0, 32, 4, 255)
        }
        /* bonus flash (yellow) */
        else if (plyr->bonuscount)
        {
            cnt = (plyr->bonuscount + 7) >> 3;

            if (cnt > ST_MAXBONCOUNT)
                cnt = ST_MAXBONCOUNT;

            bnc = ((cnt << 2) + cnt) << 1;

            FlashEnvColor = PACKRGBA(bnc>>FlashLevel, bnc>>FlashLevel, cnt>>FlashLevel, 255);
        }
        else
        {
            FlashEnvColor = 0xff; // Default Flash - PACKRGBA(0, 0, 0, 255)
        }
	}
}

static void ST_DrawSheet(int lump, const symboldata_t *symbol, int xpos, int ypos, int color)
{
    gfxN64_t *data;
    int offset;

    data = W_CacheLumpNum(lump, PU_CACHE);

    if (lump != globallump)
    {
        gDPPipeSync(GFX1++);
        gDPSetCycleType(GFX1++, G_CYC_1CYCLE);

        gDPSetTextureLUT(GFX1++, G_TT_RGBA16);
        gDPSetTexturePersp(GFX1++, G_TP_NONE);

        gDPSetAlphaCompare(GFX1++, G_AC_THRESHOLD);
        gDPSetBlendColor(GFX1++, 0, 0, 0, 0);

        gDPSetCombineMode(GFX1++, G_CC_D64COMB04, G_CC_D64COMB04);
        gDPSetRenderMode(GFX1++, G_RM_XLU_SURF_CLAMP, G_RM_XLU_SURF2_CLAMP);

        // Load Palette Data
        offset = ALIGN(data->width * data->height, 8);
        gDPSetTextureImage(GFX1++, G_IM_FMT_RGBA, G_IM_SIZ_16b ,
                           1, data->texels + offset);

        gDPTileSync(GFX1++);
        gDPSetTile(GFX1++, G_IM_FMT_RGBA, G_IM_SIZ_4b, 0, 256, G_TX_LOADTILE, 0, 0, 0, 0, 0, 0, 0);

        gDPLoadSync(GFX1++);
        gDPLoadTLUTCmd(GFX1++, G_TX_LOADTILE, 255);

        gDPPipeSync(GFX1++);

        globallump = lump;
    }

    gDPSetPrimColorD64(GFX1++, 0, 0, color)

    // Load Image Data
    gDPSetTextureImage(GFX1++, G_IM_FMT_CI, G_IM_SIZ_8b ,
                       data->width, data->texels);

    // Clip Rectangle From Image
    gDPSetTile(GFX1++, G_IM_FMT_CI, G_IM_SIZ_8b,
                (symbol->w + 8) / 8, 0, G_TX_LOADTILE, 0, 0, 0, 0, 0, 0, 0);

    gDPLoadSync(GFX1++);
    gDPLoadTile(GFX1++, G_TX_LOADTILE,
                (symbol->x << 2), (symbol->y << 2),
                ((symbol->x + symbol->w) << 2), ((symbol->y + symbol->h) << 2));

    gDPPipeSync(GFX1++);
    gDPSetTile(GFX1++, G_IM_FMT_CI, G_IM_SIZ_8b,
                (symbol->w + 8) / 8, 0, G_TX_RENDERTILE, 0, 0, 0, 0, 0, 0, 0);

    gDPSetTileSize(GFX1++, G_TX_RENDERTILE,
                 (symbol->x << 2), (symbol->y << 2),
                 ((symbol->x + symbol->w) << 2), ((symbol->y + symbol->h) << 2));

    gSPTextureRectangle(GFX1++,
                (xpos << 2), (ypos << 2),
                ((xpos + symbol->w) << 2), ((ypos + symbol->h) << 2),
                G_TX_RENDERTILE,
                (symbol->x << 5), (symbol->y << 5),
                (1 << 10), (1 << 10));
}

void ST_DrawSymbol(int xpos, int ypos, int index, int color) // 8002ADEC
{
    ST_DrawSheet(symbolslump, &symboldata[index], xpos, ypos, color);
}

/*
 * A binding of the binding menu: the number of the controller (1 or 2) and the button glyph after
 * it. input is 0 to 17 (the order of the inputs: A, B, Start, L, R, Z, C up, C down, C left, C right,
 * D up, D down, D left, D right, analog up, down, left, right). Returns the width drawn.
 */
static const byte sbutton_glyph[18] =
{
    0, 1, 13, 10, 11, 12, 3, 5, 2, 4, 7, 9, 6, 8, 15, 17, 14, 16
};

int ST_DrawButton(int xpos, int ypos, int controller, int input, int color)
{
    const symboldata_t *d = &sbuttondata[SB_DIGIT0 + controller];

    ST_DrawSheet(sbuttonlump, d, xpos, ypos, color);
    xpos += d->w + 1;
    ST_DrawSheet(sbuttonlump, &sbuttondata[sbutton_glyph[input]], xpos, ypos, color);

    return d->w + 1 + 7;
}

#include "stdarg.h"


void ST_DebugSetPrintPos(int x, int y)
{
	debugX = x;
	debugY = y;
}

void ST_DebugPrint(const char *text, ...)
{
    if(debug)
    {
        va_list args;
        va_start (args, text);
        D_vsprintf (buffer[debugcnt], text, args);
        va_end (args);

        debugcnt += 1;
        debugcnt &= 15;
    }

	//debugY += 8;
}
