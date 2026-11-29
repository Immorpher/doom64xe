#include "doomdef.h"

/*
 * Input actions.
 *
 * The game does not read buttons, it reads actions: the 15 things the player can do (shoot, use,
 * move ...). Each input of each controller (18 per controller: the buttons, the pad and the analog
 * stick, which is the movement of the N64 mouse) has a binding (InputBind), so an action can be on
 * several inputs and an input does one action. The binding menu edits them.
 *
 * ticactions is what the game reads. Its top 16 bits have one bit per action (VB_*). Demos only
 * have a controller 1 word, so they are played the old way: the low 16 bits of ticactions are the
 * stick as it was and the buttons are mapped with ActualConfiguration (the layout the demo was
 * recorded with). Out of demos the low 16 bits are 0 and the sticks of both controllers are in
 * pa_fwd, pa_strafe and pa_look, each -127 to 127, and in pa_turn and pa_lookrate, which are
 * scaled by the sensitivity of the controller each came from (all 0 in demos).
 */

extern OSContPad    *gamepad_data;
extern int          ActualConfiguration[13];

int ticactions[MAXPLAYERS];
int oldticactions[MAXPLAYERS];

int pa_fwd, pa_strafe, pa_turn, pa_look, pa_lookrate;

boolean pad2_active;    /* something answers on port 2 */

static const unsigned int input_mask[14] =
{
    PAD_A, PAD_B, PAD_START, PAD_L_TRIG, PAD_R_TRIG, PAD_Z_TRIG,
    PAD_UP_C, PAD_DOWN_C, PAD_LEFT_C, PAD_RIGHT_C,
    PAD_UP, PAD_DOWN, PAD_LEFT, PAD_RIGHT
};

/* which action virtual bit the 13 buttons of the controller menu do (the order of buttons_t) */
static const unsigned int legacy_bit[13] =
{
    VB_TURNR, VB_TURNL, VB_FORWARD, VB_BACK, VB_SHOOT, VB_USE, VB_MAP, VB_SPEED,
    VB_STRAFEMOD, VB_STRAFEL, VB_STRAFER, VB_WEAPDN, VB_WEAPUP
};

/*
 * The bindings: an action (ACT_*, 0 for none) for each input of each controller. They are saved
 * in the settings.
 *
 * Controller 1 defaults match the old default controller layout. Controller 2 defaults: the stick
 * turns and looks (the other half of a two stick setup), the mouse does the same by moving,
 * A / B (the mouse buttons) shoot and use.
 */
#define DEFAULT_BINDS \
{ \
    { \
        ACT_WEAPDOWN,   /* A */ \
        ACT_WEAPUP,     /* B */ \
        ACT_MENU,       /* Start */ \
        ACT_STRAFEL,    /* L */ \
        ACT_STRAFER,    /* R */ \
        ACT_SHOOT,      /* Z */ \
        ACT_AUTOMAP,    /* C up */ \
        ACT_NONE,       /* C down */ \
        ACT_SPEED,      /* C left */ \
        ACT_USE,        /* C right */ \
        ACT_FORWARD,    /* D up */ \
        ACT_BACKWARD,   /* D down */ \
        ACT_TURNL,      /* D left */ \
        ACT_TURNR,      /* D right */ \
        ACT_FORWARD,    /* analog up */ \
        ACT_BACKWARD,   /* analog down */ \
        ACT_TURNL,      /* analog left */ \
        ACT_TURNR       /* analog right */ \
    }, \
    { \
        ACT_SHOOT,      /* A */ \
        ACT_USE,        /* B */ \
        ACT_MENU,       /* Start */ \
        ACT_WEAPDOWN,   /* L */ \
        ACT_WEAPUP,     /* R */ \
        ACT_SHOOT,      /* Z */ \
        ACT_FORWARD,    /* C up */ \
        ACT_BACKWARD,   /* C down */ \
        ACT_STRAFEL,    /* C left */ \
        ACT_STRAFER,    /* C right */ \
        ACT_LOOKUP,     /* D up */ \
        ACT_LOOKDOWN,   /* D down */ \
        ACT_TURNL,      /* D left */ \
        ACT_TURNR,      /* D right */ \
        ACT_LOOKUP,     /* analog up */ \
        ACT_LOOKDOWN,   /* analog down */ \
        ACT_TURNL,      /* analog left */ \
        ACT_TURNR       /* analog right */ \
    } \
}

byte InputBind[2][NUMINPUTS] = DEFAULT_BINDS;
static const byte DefaultBind[2][NUMINPUTS] = DEFAULT_BINDS;

#define PAD_THRESH  40      /* stick units from which an analog input counts as a pressed button */

static int I_ClampAxis(int v)
{
    if (v > 127)
        return 127;
    if (v < -127)
        return -127;
    return v;
}

/* Port 2 is used when something answers on it (a second pad or the mouse), whenever it is plugged in. */
static void I_UpdatePad2(void)
{
    pad2_active = (((OSContPad *)gamepad_data)[1].errno == 0);
}

/*
 * What one controller does: its buttons (PAD_* in the top 16 bits) and sticks go through its
 * bindings. The digital actions are added to the word in v, the analog ones to pa_*.
 */
static void I_ApplyBindings(int c, unsigned int b, int sx, int sy, unsigned int *v)
{
    const byte *bind = InputBind[c];
    int mag[4];     /* up, down, left, right of the stick or the mouse movement */
    int dz = c ? Pad2Deadzone : PlayDeadzone;
    int sens = (((c ? Pad2Sensitivity : M_SENSITIVITY) << 3) + 17); /* the turning speed of the stick */
    int i;

    for (i = 0; i < 14; i++)
    {
        if ((b & input_mask[i]) && bind[i])
            *v |= 1u << (32 - bind[i]);
    }

    /* a mouse reports how far it moved in the stick fields, so it works as a stick */
    if (sx < dz && sx > -dz)
        sx = 0;
    if (sy < dz && sy > -dz)
        sy = 0;

    mag[0] = (sy > 0) ? sy : 0;
    mag[1] = (sy < 0) ? -sy : 0;
    mag[2] = (sx < 0) ? -sx : 0;
    mag[3] = (sx > 0) ? sx : 0;

    for (i = 0; i < 4; i++)
    {
        int m = mag[i];

        if (!m)
            continue;

        if (m > 127)
            m = 127;

        switch (bind[IN_AUP + i])
        {
        case ACT_FORWARD:   pa_fwd += m;    break;
        case ACT_BACKWARD:  pa_fwd -= m;    break;
        case ACT_STRAFEL:   pa_strafe -= m; break;
        case ACT_STRAFER:   pa_strafe += m; break;
        case ACT_LOOKUP:    pa_look += m;   pa_lookrate += m * sens;    break;
        case ACT_LOOKDOWN:  pa_look -= m;   pa_lookrate -= m * sens;    break;
        case ACT_TURNL:     pa_turn -= m * sens;    break;
        case ACT_TURNR:     pa_turn += m * sens;    break;
        case ACT_NONE:      break;
        default:
            /* a button action on an analog input: pressed past a threshold */
            if (m >= PAD_THRESH)
                *v |= 1u << (32 - bind[IN_AUP + i]);
            break;
        }
    }
}

/*
 * Turns the raw controller 1 word into the word of actions, and reads the second controller.
 * Demos only have the controller 1 word, and are played with the layout they were recorded with.
 */
int I_BuildActions(int raw)
{
    unsigned int v;
    int i;

    pa_fwd = pa_strafe = pa_turn = pa_look = pa_lookrate = 0;

    if (demoplayback)
    {
        v = raw & 0xffff;
        for (i = 0; i < 13; i++)
        {
            if (raw & ActualConfiguration[i])
                v |= legacy_bit[i];
        }
        return v;
    }

    v = 0;
    I_ApplyBindings(0, raw & 0xffff0000, (signed char)((raw >> 8) & 0xff), (signed char)(raw & 0xff), &v);

    I_UpdatePad2();

    if (pad2_active)
    {
        OSContPad *p = (OSContPad *)gamepad_data + 1;

        I_ApplyBindings(1, ((unsigned int)p->button) << 16, p->stick_x, p->stick_y, &v);
    }

    pa_fwd = I_ClampAxis(pa_fwd);
    pa_strafe = I_ClampAxis(pa_strafe);
    pa_look = I_ClampAxis(pa_look);

    return v;
}

/*
 * For the binding menu: which of the 36 inputs (controller 1's 18, then controller 2's) are held
 * down now, whatever they are bound to. Sticks count past the same threshold as a bound button.
 */
void I_PollInputs(byte *down)
{
    unsigned int b[2];
    int sx[2], sy[2];
    int c, i;
    int raw = ticbuttons[0];

    b[0] = raw & 0xffff0000;
    sx[0] = (signed char)((raw >> 8) & 0xff);
    sy[0] = (signed char)(raw & 0xff);

    I_UpdatePad2();
    b[1] = sx[1] = sy[1] = 0;
    if (pad2_active)
    {
        OSContPad *p = (OSContPad *)gamepad_data + 1;

        b[1] = ((unsigned int)p->button) << 16;
        sx[1] = p->stick_x;
        sy[1] = p->stick_y;
    }

    for (c = 0; c < 2; c++)
    {
        for (i = 0; i < 14; i++)
            down[c * NUMINPUTS + i] = (b[c] & input_mask[i]) != 0;

        down[c * NUMINPUTS + IN_AUP] = (sy[c] >= PAD_THRESH);
        down[c * NUMINPUTS + IN_ADOWN] = (sy[c] <= -PAD_THRESH);
        down[c * NUMINPUTS + IN_ALEFT] = (sx[c] <= -PAD_THRESH);
        down[c * NUMINPUTS + IN_ARIGHT] = (sx[c] >= PAD_THRESH);
    }
}

/* the binding of input n (0 to 35) */
int I_GetBinding(int n)
{
    return InputBind[n / NUMINPUTS][n % NUMINPUTS];
}

/* binds input n to an action; an input does one action, so it leaves the one it had */
void I_SetBinding(int n, int action)
{
    InputBind[n / NUMINPUTS][n % NUMINPUTS] = action;
}

void I_ClearAction(int action)
{
    int n;

    for (n = 0; n < 2 * NUMINPUTS; n++)
    {
        if (I_GetBinding(n) == action)
            I_SetBinding(n, ACT_NONE);
    }
}

void I_DefaultBindings(void)
{
    D_memcpy(InputBind, DefaultBind, sizeof(InputBind));
}

/*
 * The game can only be paused with the menu action. If the player took it off every input, put
 * it back on the start button of controller 1.
 */
void I_EnsureMenuBound(void)
{
    int n;

    for (n = 0; n < 2 * NUMINPUTS; n++)
    {
        if (I_GetBinding(n) == ACT_MENU)
            return;
    }

    I_SetBinding(IN_START, ACT_MENU);
}

/*
 * The bindings in a settings entry: 36 values of 4 bits (an action is 0 to 15), controller 1's 18
 * inputs and then controller 2's. The first 32 go in the 16 bytes that are at the end of the entry
 * (ext), the last 4 in bytes 1 and 2 of its start (head). Byte 0 of head is for the entry's marker.
 */
void I_EncodeBindings(byte *head, byte *ext)
{
    int n, v;

    head[1] = head[2] = 0;
    D_memset(ext, 0, 16);

    for (n = 0; n < 2 * NUMINPUTS; n++)
    {
        v = InputBind[n / NUMINPUTS][n % NUMINPUTS] & 0xF;

        if (n < 32)
            ext[n >> 1] |= (n & 1) ? (v << 4) : v;
        else
            head[1 + ((n - 32) >> 1)] |= (n & 1) ? (v << 4) : v;
    }
}

void I_DecodeBindings(byte *head, byte *ext)
{
    int n, v;

    for (n = 0; n < 2 * NUMINPUTS; n++)
    {
        if (n < 32)
            v = (ext[n >> 1] >> ((n & 1) ? 4 : 0)) & 0xF;
        else
            v = (head[1 + ((n - 32) >> 1)] >> ((n & 1) ? 4 : 0)) & 0xF;

        InputBind[n / NUMINPUTS][n % NUMINPUTS] = v;
    }

    I_EnsureMenuBound();
}
