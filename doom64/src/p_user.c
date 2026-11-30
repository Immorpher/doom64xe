/* P_user.c */

#include "doomdef.h"
#include "p_local.h"
#include "st_main.h"
#include "texts.h"

#define MAXMOCKTIME     900
#define MOCKMSGTICS     (MSGTICS*2)     /* how long a mock text stays on screen: twice a normal message */
int deathmocktics; // 800A56A0

fixed_t 		forwardmove[2] = {0xE000, 0x16000}; // 8005B060
fixed_t 		sidemove[2] = {0xE000, 0x16000};    // 8005B068

#define SLOWTURNTICS    10
fixed_t			angleturn[] =       // 8005B070
	{50,50,83,83,100,116,133,150,150,166,
	133,133,150,166,166,200,200,216,216,233}; // fastangleturn

/*============================================================================= */

mobj_t          *slidething;    //80077D04, pmGp000008f4
extern	fixed_t	slidex, slidey; //80077dbc || 80077dc0
extern	line_t	*specialline;   //80077dc8

void P_SlideMove (mobj_t *mo);

#if 0
void P_PlayerMove (mobj_t *mo)//L80029CB8()
{
	fixed_t		momx, momy;
	line_t		*latchedline;
	fixed_t		latchedx, latchedy;

	//momx = vblsinframe[playernum] * (mo->momx>>2);
	//momy = vblsinframe[playernum] * (mo->momy>>2);

	// Change on Final Doom
	momx = mo->momx;
	momy = mo->momy;

	slidething = mo;

	P_SlideMove ();

	latchedline = (line_t *)specialline;
	latchedx = slidex;
	latchedy = slidey;

	if ((latchedx == mo->x) && (latchedy == mo->y))
		goto stairstep;

	if (P_TryMove (mo, latchedx, latchedy))
		goto dospecial;

stairstep:

	if (momx > MAXMOVE)
		momx = MAXMOVE;
	else if (momx < -MAXMOVE)
		momx = -MAXMOVE;

	if (momy > MAXMOVE)
		momy = MAXMOVE;
	else if (momy < -MAXMOVE)
		momy = -MAXMOVE;

	/* something fucked up in slidemove, so stairstep */

	if (P_TryMove (mo, mo->x, mo->y + momy))
	{
		mo->momx = 0;
		mo->momy = momy;
		goto dospecial;
	}

	if (P_TryMove (mo, mo->x + momx, mo->y))
	{
		mo->momx = momx;
		mo->momy = 0;
		goto dospecial;
	}

	mo->momx = mo->momy = 0;

dospecial:
	if (latchedline)
		P_CrossSpecialLine (latchedline, mo);
}
#endif // 0

/*
===================
=
= P_PlayerXYMovement
=
===================
*/

#define	STOPSPEED		0x1000
#define	FRICTION		0xd200  //Jag 0xd240

#ifdef FPS60
/*
   60 Hz mode: the player's movement runs every frame (outside demos). Momentum is
   kept in "units per 30 Hz tick", so a frame of v VIs (2 VIs = 1 tick) moves
   momentum*v/2, and the per frame amounts below are scaled so the player behaves
   like the 30 Hz game at any frame rate. v is clamped to 1..8; v == 2 is the
   original calculation exactly.

   friction8[v]: FRICTION^(v/2) as an 8 bit fraction (210 = 0xd2 is the original)
   thrust8[v]  : thrust multiplier in 1/256ths, 2*(1 - FRICTION^(v/2))/(1 - FRICTION)
                 (512 = 2.0 is the original). This keeps the top speed the same.
*/
static const unsigned char hf_friction8[9] = { 0, 232, 210, 190, 172, 156, 141, 128, 116 };
static const short hf_thrust8[9] = { 0, 269, 512, 732, 932, 1113, 1277, 1425, 1559 };
static int hf_framevbls = 2; /* VIs of the frame being moved (2 = original tick) */
static int hf_vclamp (int v) { return (v < 1) ? 1 : ((v > 8) ? 8 : v); }
#endif

void P_PlayerXYMovement (mobj_t *mo) // 80021E20
{
    /* */
	/* try to slide along a blocked move */
	/* */
#ifdef FPS60
	if (hf_framevbls != 2)
	{
		/* move the part of the tick this frame covers; a slide works on the momentum, so scale it for that */
		fixed_t mx = mo->momx, my = mo->momy;
		fixed_t sx = (mx * hf_framevbls) >> 1;
		fixed_t sy = (my * hf_framevbls) >> 1;

		mo->momx = sx;
		mo->momy = sy;

		if (P_TryMove(mo, mo->x + sx, mo->y + sy))
		{
			/* a special line crossed by the move (a teleporter) may have cleared the
			   momentum; only put the full tick momentum back if it was left alone */
			if (mo->momx == sx && mo->momy == sy)
			{
				mo->momx = mx;
				mo->momy = my;
			}
		}
		else
		{
			P_SlideMove(mo);
			mo->momx = (mo->momx * 2) / hf_framevbls;
			mo->momy = (mo->momy * 2) / hf_framevbls;
		}
	}
	else
#endif
	if (!P_TryMove(mo, mo->x + mo->momx, mo->y + mo->momy))
		P_SlideMove(mo);

	/* */
	/* slow down */
	/* */
	if (mo->z > mo->floorz)
		return;		/* no friction when airborne */

	if (mo->flags & MF_CORPSE)
		if (mo->floorz != mo->subsector->sector->floorheight)
			return;			/* don't stop halfway off a step */

	if (mo->momx > -STOPSPEED && mo->momx < STOPSPEED &&
        mo->momy > -STOPSPEED && mo->momy < STOPSPEED)
	{
		mo->momx = 0;
		mo->momy = 0;
	}
	else
	{
#ifdef FPS60
		if (hf_framevbls != 2)
		{
			mo->momx = (mo->momx>>8)*hf_friction8[hf_framevbls];
			mo->momy = (mo->momy>>8)*hf_friction8[hf_framevbls];
		}
		else
#endif
		{
			mo->momx = (mo->momx>>8)*(FRICTION>>8);
			mo->momy = (mo->momy>>8)*(FRICTION>>8);
		}
	}
}


/*
===============
=
= P_PlayerZMovement
=
===============
*/

void P_PlayerZMovement (mobj_t *mo) // 80021f38
{
	/* */
	/* check for smooth step up */
	/* */
	if (mo->z < mo->floorz)
	{
		mo->player->viewheight -= (mo->floorz - mo->z);
		mo->player->deltaviewheight = (VIEWHEIGHT - mo->player->viewheight) >> 2;
	}

	/* */
	/* adjust height */
	/* */
#ifdef FPS60
	if (hf_framevbls != 2)
		mo->z += (mo->momz * hf_framevbls) >> 1;
	else
#endif
	mo->z += mo->momz;

	/* */
	/* clip movement */
	/* */
	if (mo->z <= mo->floorz)
	{	/* hit the floor */
		if (mo->momz < 0)
		{
			if (mo->momz < -(GRAVITY*2))	/* squat down */
			{
				mo->player->deltaviewheight = mo->momz>>3;
				S_StartSound (mo, sfx_oof);
			}
			mo->momz = 0;
		}
		mo->z = mo->floorz;
	}
	else
	{
#ifdef FPS60
		if (hf_framevbls != 2)
		{
			/* gravity per frame, with the first step chosen so a fall matches the 30 Hz one at tick times */
			if (mo->momz == 0)
				mo->momz = -((GRAVITY * (2 + 3*hf_framevbls)) >> 4);
			else
				mo->momz -= (GRAVITY * hf_framevbls) >> 3;
		}
		else
#endif
		if (mo->momz == 0)
			mo->momz = -(GRAVITY/2);
		else
			mo->momz -= (GRAVITY/4);
	}

	if (mo->z + mo->height > mo->ceilingz)
	{	/* hit the ceiling */
		if (mo->momz > 0)
			mo->momz = 0;
		mo->z = mo->ceilingz - mo->height;
	}
}


/*
================
=
= P_PlayerMobjThink
=
================
*/

void P_PlayerMobjThink (mobj_t *mobj) // 80022060
{
	state_t	*st;
	int		state;

	/* */
	/* momentum movement */
	/* */
#ifdef FPS60
	if (demoplayback) /* otherwise it's done every frame by P_HighFpsPlayerThink */
#endif
	{
	if (mobj->momx || mobj->momy)
		P_PlayerXYMovement (mobj);

    mobj->player->onground = (mobj->z <= mobj->floorz);

	if ( (mobj->z != mobj->floorz) || mobj->momz)
		P_PlayerZMovement (mobj);
	}

	/* */
	/* cycle through states, calling action functions at transitions */
	/* */
	if (mobj->tics == -1)
		return;				/* never cycle */

	mobj->tics--;

	if (mobj->tics > 0)
		return;				/* not time to cycle yet */

	state = mobj->state->nextstate;
	st = &states[state];

	mobj->state = st;
	mobj->tics = st->tics;
	mobj->sprite = st->sprite;
	mobj->frame = st->frame;
}

/*============================================================================= */


/*
====================
=
= P_BuildMove
=
====================
*/


#define LOOK_MAXANGLE ((int)((ANG90 / 3) * 2)) /* largest look up or down: 60 degrees */

static int look_hold; /* spring: tilt from the look buttons, in angle units */
static int look_held; /* free: tics the look buttons were held, for the speed up */

/* sets the view tilt and the slope that goes with it */
static void P_SetLookPitch(player_t *player, int cur)
{
    player->lookpitch = (angle_t)cur;

    if (cur == 0)
        player->lookslope = 0;
    else
        player->lookslope = FixedDiv(finesine[(angle_t)cur >> ANGLETOFINESHIFT], finecosine[(angle_t)cur >> ANGLETOFINESHIFT]);
}

/* Free look turns the view with the frame, like turning: lookrate is the angle per vbl */
static void P_ApplyLookRate(player_t *player, int vbls)
{
    int cur;

    if (!player->lookrate)
        return;

    cur = (int)player->lookpitch + vbls * player->lookrate;

    if (cur > LOOK_MAXANGLE)
        cur = LOOK_MAXANGLE;
    else if (cur < -LOOK_MAXANGLE)
        cur = -LOOK_MAXANGLE;

    P_SetLookPitch(player, cur);
}

void P_BuildMove (player_t *player) // 80022154
{
	int         speed, sensitivity;
	int			buttons, oldbuttons;
	mobj_t		*mo;
	buttons = ticactions[0];
	oldbuttons = oldticactions[0];

    player->forwardmove = player->sidemove = player->angleturn = 0;

	if (!demoplayback)
	{
		switch (Autorun)
		{
			case 2:
				speed = player->speedtoggle == 1;
				break;
			case 1:
				speed = (buttons & VB_SPEED) < 1;
				break;
			case 0:
			default:
				speed = (buttons & VB_SPEED) > 0;
				break;
		}
	}
	else
	{
		speed = (buttons & VB_SPEED) > 0;
	}
	sensitivity = 0;

	/*  */
	/* forward and backward movement  */
	/*  */
	if (VB_FORWARD & buttons)
    {
        player->forwardmove = forwardmove[speed];
    }
    else if (VB_BACK & buttons)
    {
        player->forwardmove = -forwardmove[speed];
    }
    else if (demoplayback)
    {
        /* Analyze analog stick movement (up / down) */
        sensitivity = (int)((buttons) << 24) >> 24;

        if(sensitivity >= PlayDeadzone || sensitivity <= -PlayDeadzone)
        {
            player->forwardmove += (forwardmove[1] * sensitivity) / 80;
        }
    }

    /* the sticks bound to forward or backward (all 0 in demos) */
    if (pa_fwd)
    {
        if (sensitivity == 0 && !(buttons & (VB_FORWARD | VB_BACK)))
            sensitivity = pa_fwd; /* like the stick before: turning keeps the run speed while it is pushed */
        player->forwardmove += (forwardmove[1] * pa_fwd) / 80;
        if (player->forwardmove > forwardmove[1])
            player->forwardmove = forwardmove[1];
        else if (player->forwardmove < -forwardmove[1])
            player->forwardmove = -forwardmove[1];
    }

    /*
     * Vertical look. lookpitch is an angle (positive is up) used for the view in
     * R_RenderPlayerView, lookslope its tangent for aiming. Both stay 0 in demos.
     *
     * Spring (LookMode 0): the look inputs set how far the view is tilted, and it comes back
     * to level when they are released.
     * Free (LookMode 1): the look inputs turn the view up and down at half the speed of turning,
     * with the same sensitivity, and it stays where it is.
     */
    {
        int target = 0;
        int cur = (int)player->lookpitch;

        player->lookrate = 0;

        if (!demoplayback && LookMode == LOOK_FREE)
        {
            int lt = 0;

            look_hold = 0;

            /* the look buttons speed up like the turn buttons do */
            if (buttons & VB_LOOKUP)
            {
                lt = angleturn[look_held] << 17;
                if (look_held < SLOWTURNTICS - 1)
                    look_held++;
            }
            else if (buttons & VB_LOOKDN)
            {
                lt = -(angleturn[look_held] << 17);
                if (look_held < SLOWTURNTICS - 1)
                    look_held++;
            }
            else
            {
                look_held = 0;
            }

            if (pa_lookrate)
                lt += (pa_lookrate / 80) << 17;

            /* applied every frame, with the turning */
            player->lookrate = lt / 2;
        }
        else
        {
            if (!demoplayback)
            {
                int stick = pa_look;

                look_held = 0;

                /* the look buttons tilt the view at a steady rate while they are held, and let it
                   return to level when they are let go, like the stick */
                if (buttons & VB_LOOKUP)
                    look_hold += LOOK_MAXANGLE / 24;
                else if (buttons & VB_LOOKDN)
                    look_hold -= LOOK_MAXANGLE / 24;
                else
                    look_hold /= 2;

                if (look_hold > LOOK_MAXANGLE)
                    look_hold = LOOK_MAXANGLE;
                else if (look_hold < -LOOK_MAXANGLE)
                    look_hold = -LOOK_MAXANGLE;

                if (stick > 80)
                    stick = 80;
                else if (stick < -80)
                    stick = -80;

                target = ((LOOK_MAXANGLE / 80) * stick) + look_hold;
                if (target > LOOK_MAXANGLE)
                    target = LOOK_MAXANGLE;
                else if (target < -LOOK_MAXANGLE)
                    target = -LOOK_MAXANGLE;
            }
            else
            {
                look_hold = 0;
            }

            cur += (target - cur) / 2;

            if (target == 0 && cur < 0x00100000 && cur > -0x00100000) /* under 0.1 degree */
                cur = 0;
        }

        P_SetLookPitch(player, cur);
    }

	/*  */
	/* use two stage accelerative turning on the joypad  */
	/*  */
	if (((buttons & VB_TURNL) && (oldbuttons & VB_TURNL)))
		player->turnheld++;
    else if (((buttons & VB_TURNR) && (oldbuttons & VB_TURNR)))
		player->turnheld++;
	else
		player->turnheld = 0;

	if (player->turnheld >= SLOWTURNTICS)
		player->turnheld = SLOWTURNTICS-1;

    /*  */
	/* strafe movement  */
	/*  */
	if (buttons & VB_STRAFEL)
	{
	    player->sidemove -= sidemove[speed];
	}
	if (buttons & VB_STRAFER)
	{
		player->sidemove += sidemove[speed];
	}

	if (pa_strafe)
	{
		player->sidemove += (sidemove[1] * pa_strafe) / 80;
		if (player->sidemove > sidemove[1])
			player->sidemove = sidemove[1];
		else if (player->sidemove < -sidemove[1])
			player->sidemove = -sidemove[1];
	}

    if (buttons & VB_STRAFEMOD)
	{
		if (buttons & VB_TURNL)
		{
            player->sidemove = -sidemove[speed];
		}
		else if (buttons & VB_TURNR)
		{
            player->sidemove = sidemove[speed];
		}
		else
        {
            /* Analyze analog stick movement (left / right) */
            sensitivity = (int)(((buttons & 0xff00) >> 8) << 24) >> 24;

            if(sensitivity >= PlayDeadzone || sensitivity <= -PlayDeadzone)
            {
                player->sidemove += (sidemove[1] * sensitivity) / 80;
            }
        }
	}
	else
	{
        if (sensitivity == 0)
            speed = 0;

        if (VB_TURNL & buttons)
        {
            player->angleturn =  angleturn[player->turnheld + (speed * SLOWTURNTICS)] << 17;
        }
        else if (VB_TURNR & buttons)
        {
            player->angleturn = -angleturn[player->turnheld + (speed * SLOWTURNTICS)] << 17;
        }
        else
        {
            /* Analyze analog stick movement (left / right) */
            sensitivity = -(int)(((buttons & 0xff00) >> 8) << 24) >> 24;

            if(sensitivity >= PlayDeadzone || sensitivity <= -PlayDeadzone)
            {
                sensitivity = ((M_SENSITIVITY<<3) + 17) * sensitivity;
                player->angleturn += (sensitivity / 80) << 17;
            }
        }
	}

	/* the second controller's turning (a stick or the mouse), the same rate scale as the stick */
	if (pa_turn)
	{
		player->angleturn -= (pa_turn / 80) << 17;
	}

	/* */
	/* if slowed down to a stop, change to a standing frame */
	/* */
	mo = player->mo;

	if (!mo->momx && !mo->momy && player->forwardmove == 0 && player->sidemove == 0 )
	{	/* if in a walking frame, stop moving */
		if (mo->state == &states[S_002] //S_PLAY_RUN1
		|| mo->state == &states[S_003]  //S_PLAY_RUN2
		|| mo->state == &states[S_004]  //S_PLAY_RUN3
		|| mo->state == &states[S_005]) //S_PLAY_RUN4
			P_SetMobjState (mo, S_001); //S_PLAY
	}
}

/*
===============================================================================

						movement

===============================================================================
*/

/*
==================
=
= P_Thrust
=
= moves the given origin along a given angle
=
==================
*/

void P_Thrust (player_t *player, angle_t angle, fixed_t move) // 800225BC
{
    angle >>= ANGLETOFINESHIFT;
#ifdef FPS60
	if (!demoplayback)
	{
		int v = vblsinframe[0];
		fixed_t amount;

		if (v < 1) v = 1;
		if (v > 8) v = 8;
		amount = (hf_thrust8[v] * move) >> 8;
		player->mo->momx += FixedMul(amount, finecosine[angle]);
		player->mo->momy += FixedMul(amount, finesine[angle]);
		return;
	}
#endif
	player->mo->momx += FixedMul(vblsinframe[0] * move, finecosine[angle]);
	player->mo->momy += FixedMul(vblsinframe[0] * move, finesine[angle]);
}



/*
==================
=
= P_CalcHeight
=
= Calculate the walking / running height adjustment
=
==================
*/

void P_CalcHeight (player_t *player) // 80022670
{
	int			angle;
	fixed_t		bob;
	fixed_t		val;

	/* */
	/* regular movement bobbing (needs to be calculated for gun swing even */
	/* if not on ground) */
	/* OPTIMIZE: tablify angle  */
	/* */
	val = player->mo->momx;
	player->bob = FixedMul(val, val);
	val = player->mo->momy;
	player->bob += FixedMul(val, val);

	player->bob >>= 2;
	if (player->bob > MotionBob)
	{
		player->bob = MotionBob;
	}

	if (!player->onground)
	{
		player->viewz = player->mo->z + VIEWHEIGHT;
		if (player->viewz > player->mo->ceilingz-4*FRACUNIT)
			player->viewz = player->mo->ceilingz-4*FRACUNIT;
		return;
	}

	angle = (FINEANGLES/40*ticon)&(FINEANGLES-1);
	bob = FixedMul((player->bob / 2), finesine[angle]);

	//ST_DebugPrint("bob %x",FixedMul((player->bob / 2), finesine[angle]));
	//ST_DebugPrint("bob2 %x",FixedMul2((player->bob / 2), finesine[angle]));

	//ST_DebugPrint("bobdiv %x",FixedDiv2(0x49003, 0x2));
	//ST_DebugPrint("bobdiv2 %x",FixedMul3(0x49003, 0x2));

	/* */
	/* move viewheight */
	/* */
	if (player->playerstate == PST_LIVE)
	{
#ifdef FPS60
		if (!demoplayback && vblsinframe[0] != 2)
			player->viewheight += (player->deltaviewheight * hf_vclamp(vblsinframe[0])) >> 1;
		else
#endif
		player->viewheight += player->deltaviewheight;
		if (player->viewheight > VIEWHEIGHT)
		{
			player->viewheight = VIEWHEIGHT;
			player->deltaviewheight = 0;
		}
		if (player->viewheight < VIEWHEIGHT/2)
		{
			player->viewheight = VIEWHEIGHT/2;
			if (player->deltaviewheight <= 0)
				player->deltaviewheight = 1;
		}

		if (player->deltaviewheight)
		{
#ifdef FPS60
			if (!demoplayback && vblsinframe[0] != 2)
				player->deltaviewheight += (FRACUNIT * hf_vclamp(vblsinframe[0])) >> 2;
			else
#endif
			player->deltaviewheight += FRACUNIT/2;
			if (!player->deltaviewheight)
				player->deltaviewheight = 1;
		}
	}
	player->viewz = player->mo->z + player->viewheight + bob;
	if (player->viewz > player->mo->ceilingz-4*FRACUNIT)
		player->viewz = player->mo->ceilingz-4*FRACUNIT;
}

/*
=================
=
= P_MovePlayer
=
=================
*/

void P_MovePlayer (player_t *player) // 8002282C
{
#ifndef FPS60
	P_ApplyLookRate(player, vblsinframe[0]);
#endif
#ifdef FPS60
	if (demoplayback) /* outside demos, turning and thrust are applied every frame (P_HighFpsPlayerThink) */
#endif
	{
	player->mo->angle += vblsinframe[0] * player->angleturn;

	if(player->onground)
    {
        if (player->forwardmove)
            P_Thrust (player, player->mo->angle, player->forwardmove);
        if (player->sidemove)
            P_Thrust (player, player->mo->angle-ANG90, player->sidemove);
    }
	}

	if ((player->forwardmove || player->sidemove) && player->mo->state == &states[S_001])//S_PLAY
		P_SetMobjState (player->mo, S_002);//S_PLAY_RUN1
}


#ifdef FPS60
/*
=================
=
= P_HighFpsPlayerThink
=
= 60 Hz mode (outside demos). The game, weapons and everything about the player
= that isn't movement still run on the 30 Hz tick, exactly like the 30 Hz game.
= The player's own movement (momentum, friction, gravity, thrust, turning and
= the view height) runs every frame, scaled by the frame time, so it's as
= responsive as the frame rate allows (see the tables above P_PlayerXYMovement).
=
=================
*/

static int hf_edge;      /* buttons pressed since the last tick (so short taps aren't lost) */
static int hf_edgea;     /* the same for the actions */
static int hf_lastticon; /* ticon at the last tick */

void P_HighFpsStart (void)
{
	hf_minvbls = 1;
	hf_edge = 0;
	hf_edgea = 0;
	hf_lastticon = ticon;
}

void P_HighFpsPlayerThink (player_t *player)
{
	int      savedvbls, savedbuttons, savedold, savedact, savedoldact, tickvbls, v;
	mobj_t   *mo = player->mo;

	hf_edge |= ticbuttons[0] & ~oldticbuttons[0];
	hf_edgea |= ticactions[0] & ~oldticactions[0];

	/* movement, every frame */
	if (!gamepaused)
	{
		hf_framevbls = hf_vclamp(vblsinframe[0]);

		if (mo->momx || mo->momy)
			P_PlayerXYMovement(mo);

		player->onground = (mo->z <= mo->floorz);

		if (mo->z != mo->floorz || mo->momz)
			P_PlayerZMovement(mo);

		hf_framevbls = 2;

		if (player->playerstate == PST_LIVE)
		{
			/* the move inputs were built on the last tick; reactiontime is held off after a teleport */
			if (!mo->reactiontime)
			{
				mo->angle += vblsinframe[0] * player->angleturn;
				P_ApplyLookRate(player, vblsinframe[0]);

				if (player->onground)
				{
					if (player->forwardmove)
						P_Thrust(player, mo->angle, player->forwardmove);
					if (player->sidemove)
						P_Thrust(player, mo->angle-ANG90, player->sidemove);
				}
			}

			P_CalcHeight(player);
		}
	}

	if (gamevbls < gametic) /* a game tick */
	{
		tickvbls = ticon - hf_lastticon;
		if (tickvbls < 1 || tickvbls > 8)
			tickvbls = 2;
		hf_lastticon = ticon;

		savedvbls = vblsinframe[0];
		savedbuttons = ticbuttons[0];
		savedold = oldticbuttons[0];
		savedact = ticactions[0];
		savedoldact = oldticactions[0];

		/* think like the 30 Hz game: the time since the last tick and the buttons seen since then */
		vblsinframe[0] = tickvbls;
		ticbuttons[0] |= hf_edge;
		oldticbuttons[0] &= ~hf_edge;
		ticactions[0] |= hf_edgea;
		oldticactions[0] &= ~hf_edgea;

		P_PlayerThink(player);

		vblsinframe[0] = savedvbls;
		ticbuttons[0] = savedbuttons;
		oldticbuttons[0] = savedold;
		ticactions[0] = savedact;
		oldticactions[0] = savedoldact;
		hf_edge = 0;
		hf_edgea = 0;
	}
}
#endif // FPS60

/*
=================
=
= P_DeathThink
=
=================
*/

void P_DeathThink (player_t *player) // 80022914
{
	angle_t		angle, delta;

	player->lookpitch = 0;
	player->lookslope = 0;
	player->lookrate = 0;
	P_MovePsprites (player);

	/* fall to the ground */
	if (player->viewheight > 8*FRACUNIT)
		player->viewheight -= FRACUNIT;

	player->onground = (player->mo->z <= player->mo->floorz);

	P_CalcHeight (player);

	if (player->attacker && player->attacker != player->mo)
	{
		angle = R_PointToAngle2 (player->mo->x, player->mo->y, player->attacker->x, player->attacker->y);
		delta = angle - player->mo->angle;
		if (delta < ANG5 || delta > (unsigned)-ANG5)
		{	/* looking at killer, so fade damage flash down */
			player->mo->angle = angle;
			if (player->damagecount)
				player->damagecount--;
		}
		else if (delta < ANG180)
			player->mo->angle += ANG5;
		else
			player->mo->angle -= ANG5;
	}
	else if (player->damagecount)
		player->damagecount--;

	/* mocking text */
    if ((ticon - deathmocktics) > MAXMOCKTIME)
    {
        /* the random number is always drawn so demos stay in sync however many texts there are */
        int mock = P_Random();
        int nmock = TX_MockCount();

        if (nmock > 0)
        {
            player->messagetic[MSG_NEW] = MOCKMSGTICS;
            player->message[MSG_NEW] = (char *)TX_Mock(mock % nmock);
            player->messagecolor[MSG_NEW] = 0xFF000000;
        }
        deathmocktics = ticon;
    }

	if (((ticbuttons[0] & (PAD_A|PAD_B|ALL_TRIG|ALL_CBUTTONS)) != 0) &&
        (player->viewheight <= 8*FRACUNIT))
    {
		player->playerstate = PST_RELOAD;
    }

    if (player->bonuscount)
        player->bonuscount -= 1;

    // [d64] - recoil pitch from weapons
    if (player->recoilpitch)
        player->recoilpitch = (((player->recoilpitch << 2) - player->recoilpitch) >> 2);

    if(player->bfgcount)
    {
        player->bfgcount -= 6;

        if(player->bfgcount < 0)
            player->bfgcount = 0;
    }
}

/*
===============================================================================
=
= P_PlayerInSpecialSector
=
= Called every tic frame that the player origin is in a special sector
=
===============================================================================
*/

void P_PlayerInSpecialSector (player_t *player, sector_t *sec) // 80022B1C
{
    fixed_t speed;

	if (player->mo->z != sec->floorheight)
		return;		/* not all the way down yet */

    if(sec->flags & MS_SECRET)
    {
        player->secretcount++;
		if (player->messagetic[MSG_NEW] != MSGTICS) { // Don't overwrite existing messages if on the same frame
			player->message[MSG_NEW] = "You found a secret area!";
			player->messagetic[MSG_NEW] = MSGTICS;
		}
		player->messagecolor[MSG_NEW] = 0x00FF4000; // Indicate that a secret was found with color
        sec->flags &= ~MS_SECRET;
    }

    if(sec->flags & MS_DAMAGEX5)    /* NUKAGE DAMAGE */
    {
        if(!player->powers[pw_ironfeet])
        {
            if ((gamevbls < (int)gametic) && !(gametic & 31))
                  P_DamageMobj(player->mo, NULL, NULL, 5);
        }
    }

    if(sec->flags & MS_DAMAGEX10)    /* HELLSLIME DAMAGE */
    {
        if(!player->powers[pw_ironfeet])
        {
            if ((gamevbls < (int)gametic) && !(gametic & 31))
                  P_DamageMobj(player->mo, NULL, NULL, 10);
        }
    }

    if(sec->flags & MS_DAMAGEX20)    /* SUPER HELLSLIME DAMAGE */
    {
        if(!player->powers[pw_ironfeet] || (P_Random() < 5))
        {
            if ((gamevbls < (int)gametic) && !(gametic & 31))
                  P_DamageMobj(player->mo, NULL, NULL, 20);
        }
    }

    if(sec->flags & MS_SCROLLFLOOR)
    {
        if(sec->flags & MS_SCROLLFAST)
            speed = 0x3000;
        else
            speed = 0x1000;

        if(sec->flags & MS_SCROLLLEFT)
        {
            P_Thrust(player, ANG180, speed);
        }
        else if(sec->flags & MS_SCROLLRIGHT)
        {
            P_Thrust(player, 0, speed);
        }

        if(sec->flags & MS_SCROLLUP)
        {
            P_Thrust(player, ANG90, speed);
        }
        else if(sec->flags & MS_SCROLLDOWN)
        {
            P_Thrust(player, ANG270, speed);
        }
    }
}

/*
=================
=
= P_PlayerThink
=
=================
*/

void P_PlayerThink (player_t *player) // 80022D60
{
	int		     buttons, oldbuttons;
	weapontype_t weapon;
	sector_t     *sec;

	buttons = ticactions[0];
	oldbuttons = oldticactions[0];

	/* */
	/* check for weapon change */
	/* */
	if (player->playerstate == PST_LIVE)
	{
		weapon = player->pendingweapon;
		if (weapon == wp_nochange)
			weapon = player->readyweapon;

		if ((buttons & VB_WEAPDN) && !(oldbuttons & VB_WEAPDN)) // [Immorpher] Change weapon decriment for easier chainsaw access
		{
			if((int)(weapon) >= wp_chainsaw)
			{
				while(--weapon >= wp_chainsaw && !player->weaponowned[weapon]);
			}
			
			if((int)weapon >= wp_chainsaw)
				player->pendingweapon = weapon;
		}
		else if ((buttons & VB_WEAPUP) && !(oldbuttons & VB_WEAPUP))
		{
		    if((int)(weapon) < NUMWEAPONS)
            {
                while(++weapon < NUMWEAPONS && !player->weaponowned[weapon]);
            }

            if((int)(weapon) < NUMWEAPONS)
                player->pendingweapon = weapon;
		}
	}

	if (!gamepaused)
	{
		P_PlayerMobjThink(player->mo);
		P_BuildMove(player);

        sec = player->mo->subsector->sector;
        if (sec->flags & (MS_SECRET | MS_DAMAGEX5 | MS_DAMAGEX10 | MS_DAMAGEX20 | MS_SCROLLFLOOR))
            P_PlayerInSpecialSector(player, sec);

		if (player->playerstate == PST_DEAD)
		{
			P_DeathThink(player);
			return;
		}

		/* */
		/* chain saw run forward */
		/* */
		if (player->mo->flags & MF_JUSTATTACKED)
		{
			player->angleturn = 0;
			player->forwardmove = 0xc800;
			player->sidemove = 0;
			player->mo->flags &= ~MF_JUSTATTACKED;
		}

		/* */
		/* move around */
		/* reactiontime is used to prevent movement for a bit after a teleport */
		/* */

		if (player->mo->reactiontime)
			player->mo->reactiontime--;
		else
			P_MovePlayer(player);

#ifdef FPS60
		if (demoplayback) /* otherwise it's done every frame by P_HighFpsPlayerThink */
#endif
		P_CalcHeight(player);

		/* */
		/* check for use */
		/* */

		if ((buttons & VB_USE))
		{
			if (player->usedown == false)
			{
				P_UseLines(player);
				player->usedown = true;
			}
		}
		else
        {
			player->usedown = false;
        }

		if (buttons & VB_SHOOT)
		{
			P_SetMobjState(player->mo, S_006);//S_PLAY_ATK1
			player->attackdown++;
		}
		else
        {
			player->attackdown = 0;
        }

		if (buttons & VB_SPEED)
		{
			if (!demoplayback && Autorun == 2 && player->speeddown == false)
			{
				player->speedtoggle = !player->speedtoggle;
				player->message[MSG_NEW] = player->speedtoggle ? "Autorun: ON" : "Autorun: OFF";
				player->messagetic[MSG_NEW] = MSGTICS;
				player->messagecolor[MSG_NEW] = 0xFFFFFF00;
				player->speeddown = true;
			}
		}
		else
		{
			player->speeddown = false;
		}

		/* */
		/* cycle psprites */
		/* */

		P_MovePsprites(player);

		/* */
		/* counters */
		/* */

		if (gamevbls < gametic)
		{
			if (player->powers[pw_strength] > 1)
				player->powers[pw_strength]--;	/* strength counts down to diminish fade */

			if (player->powers[pw_invulnerability])
				player->powers[pw_invulnerability]--;

			if (player->powers[pw_invisibility])
			{
				player->powers[pw_invisibility]--;
				if (!player->powers[pw_invisibility])
				{
					player->mo->flags &= ~MF_SHADOW;
				}
				else if ((player->powers[pw_invisibility] < 61) && !(player->powers[pw_invisibility] & 7))
                {
                    player->mo->flags ^= MF_SHADOW;
                }
			}

            if (player->powers[pw_infrared])
                player->powers[pw_infrared]--;

            if (player->powers[pw_ironfeet])
                player->powers[pw_ironfeet]--;

            if (player->damagecount)
                player->damagecount--;

            if (player->bonuscount)
                player->bonuscount--;

            // [d64] - recoil pitch from weapons
            if (player->recoilpitch)
                player->recoilpitch = (((player->recoilpitch << 2) - player->recoilpitch) >> 2);

            if(player->bfgcount)
            {
                player->bfgcount -= 6;

                if(player->bfgcount < 0)
                    player->bfgcount = 0;
            }
		}
	}
}
