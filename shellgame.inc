/*
*     /$$$$$$  /$$   /$$ /$$$$$$$$ /$$       /$$              /$$$$$$   /$$$$$$  /$$      /$$ /$$$$$$$$
*    /$$__  $$| $$  | $$| $$_____/| $$      | $$             /$$__  $$ /$$__  $$| $$$    /$$$| $$_____/
*   | $$  \__/| $$  | $$| $$      | $$      | $$            | $$  \__/| $$  \ $$| $$$$  /$$$$| $$
*   |  $$$$$$ | $$$$$$$$| $$$$$   | $$      | $$            | $$ /$$$$| $$$$$$$$| $$ $$/$$ $$| $$$$$
*    \____  $$| $$__  $$| $$__/   | $$      | $$            | $$|_  $$| $$__  $$| $$  $$$| $$| $$__/
*    /$$  \ $$| $$  | $$| $$      | $$      | $$            | $$  \ $$| $$  | $$| $$\  $ | $$| $$
*   |  $$$$$$/| $$  | $$| $$$$$$$$| $$$$$$$$| $$$$$$$$      |  $$$$$$/| $$  | $$| $$ \/  | $$| $$$$$$$$
*    \______/ |__/  |__/|________/|________/|________/       \______/ |__/  |__/|__/     |__/|________/
*
*/
//==============================================================================================================================================================
//
//      A classic shell game where players bet on which shell contains the ball
//      Features infinite levels with progressive difficulty and speed scaling
//      niCe, if you can read this: avPr, wfv ohmrenag.
//
//==============================================================================================================================================================

#if defined _INC_shellgame
    #endinput
#endif
#define _INC_shellgame

#if !defined _INC_open_mp
    #tryinclude <open.mp>
#endif
#if !defined _INC_open_mp
    #error shellgame.inc requires <open.mp>
#endif

#if !defined _streamer_included
    #tryinclude <streamer>
#endif
#if !defined _streamer_included
    #error shellgame.inc requires <streamer>
#endif

// -------------------------------------------------------------------------
// Compile-time limits and defaults
// -------------------------------------------------------------------------

#if !defined SHELLGAME_MAX_TABLES
    #define SHELLGAME_MAX_TABLES (50)
#endif
#if SHELLGAME_MAX_TABLES < 1
    #error SHELLGAME_MAX_TABLES must be at least 1
#endif

#if !defined SHELLGAME_MAX_SHUFFLES
    #define SHELLGAME_MAX_SHUFFLES (128)
#endif
#if SHELLGAME_MAX_SHUFFLES < 1
    #error SHELLGAME_MAX_SHUFFLES must be at least 1
#endif

#if !defined SHELLGAME_TICK_MS
    #define SHELLGAME_TICK_MS (25)
#endif
#if SHELLGAME_TICK_MS < 1
    #error SHELLGAME_TICK_MS must be at least 1
#endif

#if !defined SHELLGAME_DEFAULT_RADIUS
    #define SHELLGAME_DEFAULT_RADIUS (3.0)
#endif

#if !defined SHELLGAME_DEFAULT_BASE_STAKE
    #define SHELLGAME_DEFAULT_BASE_STAKE (100)
#endif

#if !defined SHELLGAME_DEFAULT_PAYOUT
    #define SHELLGAME_DEFAULT_PAYOUT (2.0)
#endif

#if !defined SHELLGAME_DEFAULT_START_LEVEL
    #define SHELLGAME_DEFAULT_START_LEVEL (1)
#endif

// Zero disables the level cap.
#if !defined SHELLGAME_DEFAULT_MAX_LEVEL
    #define SHELLGAME_DEFAULT_MAX_LEVEL (0)
#endif

// Four movements at level 1, plus one per level.
#if !defined SHELLGAME_DEFAULT_BASE_SHUFFLES
    #define SHELLGAME_DEFAULT_BASE_SHUFFLES (4)
#endif

#if !defined SHELLGAME_DEFAULT_SHUFFLES_PER_LEVEL
    #define SHELLGAME_DEFAULT_SHUFFLES_PER_LEVEL (1)
#endif

// Zero uses only the compile-time shuffle safety cap.
#if !defined SHELLGAME_DEFAULT_MAX_TABLE_SHUFFLES
    #define SHELLGAME_DEFAULT_MAX_TABLE_SHUFFLES (0)
#endif

#if !defined SHELLGAME_DEFAULT_SWAP_MS
    #define SHELLGAME_DEFAULT_SWAP_MS (400)
#endif

#if !defined SHELLGAME_DEFAULT_MIN_SWAP_MS
    #define SHELLGAME_DEFAULT_MIN_SWAP_MS (SHELLGAME_TICK_MS * 2)
#endif

#if !defined SHELLGAME_DEFAULT_SPEED_PER_LEVEL
    #define SHELLGAME_DEFAULT_SPEED_PER_LEVEL (0.12)
#endif

// Per-movement chance to feint at the midpoint and return home.
#if !defined SHELLGAME_DEFAULT_FAKE_CHANCE
    #define SHELLGAME_DEFAULT_FAKE_CHANCE (5)
#endif
#if SHELLGAME_DEFAULT_FAKE_CHANCE < 0 || SHELLGAME_DEFAULT_FAKE_CHANCE > 100
    #error SHELLGAME_DEFAULT_FAKE_CHANCE must be from 0 through 100
#endif

#if !defined SHELLGAME_DEFAULT_SWAP_PAUSE_MS
    #define SHELLGAME_DEFAULT_SWAP_PAUSE_MS (SHELLGAME_TICK_MS)
#endif

#if !defined SHELLGAME_DEFAULT_PREVIEW_MS
    #define SHELLGAME_DEFAULT_PREVIEW_MS (1200)
#endif

#if !defined SHELLGAME_DEFAULT_LOWER_MS
    #define SHELLGAME_DEFAULT_LOWER_MS (200)
#endif

#if !defined SHELLGAME_DEFAULT_CHOICE_MS
    #define SHELLGAME_DEFAULT_CHOICE_MS (10000)
#endif

#if !defined SHELLGAME_DEFAULT_REVEAL_MS
    #define SHELLGAME_DEFAULT_REVEAL_MS (1200)
#endif

#if !defined SHELLGAME_DEFAULT_BETWEEN_MS
    #define SHELLGAME_DEFAULT_BETWEEN_MS (15000)
#endif

// Zero allows unlimited simultaneous sessions.
#if !defined SHELLGAME_DEFAULT_CAPACITY
    #define SHELLGAME_DEFAULT_CAPACITY (1)
#endif

#if !defined SHELLGAME_STREAM_DISTANCE
    #define SHELLGAME_STREAM_DISTANCE (200.0)
#endif

#if !defined SHELLGAME_DRAW_DISTANCE
    #define SHELLGAME_DRAW_DISTANCE (200.0)
#endif

// Prioritize shell-game objects over map decoration at object limits.
#if !defined SHELLGAME_STREAMER_PRIORITY
    #define SHELLGAME_STREAMER_PRIORITY (1000)
#endif

#if !defined SHELLGAME_COLOUR_INFO
    #define SHELLGAME_COLOUR_INFO (0xF2D16BFF)
#endif

#if !defined SHELLGAME_COLOUR_ERROR
    #define SHELLGAME_COLOUR_ERROR (0xE66A6AFF)
#endif

#if !defined SHELLGAME_COLOUR_SUCCESS
    #define SHELLGAME_COLOUR_SUCCESS (0x65D17AFF)
#endif

#if !defined SHELLGAME_SOUND_SELECTION_MOVE
    #define SHELLGAME_SOUND_SELECTION_MOVE (17006)
#endif

#if !defined SHELLGAME_SOUND_SELECTION_CONFIRM
    #define SHELLGAME_SOUND_SELECTION_CONFIRM (40405)
#endif

#if !defined SHELLGAME_SOUND_LOSS
    #define SHELLGAME_SOUND_LOSS (31202)
#endif

#if !defined SHELLGAME_SOUND_WIN
    #define SHELLGAME_SOUND_WIN (31205)
#endif

#if !defined SHELLGAME_EXIT_ANIM_LIBRARY
    #define SHELLGAME_EXIT_ANIM_LIBRARY "CASINO"
#endif

#if !defined SHELLGAME_EXIT_ANIM_NAME
    #define SHELLGAME_EXIT_ANIM_NAME "Roulette_out"
#endif

#if !defined SHELLGAME_EXIT_ANIM_DELTA
    #define SHELLGAME_EXIT_ANIM_DELTA (4.1)
#endif

#if !defined SHELLGAME_EXIT_ANIM_TIME
    #define SHELLGAME_EXIT_ANIM_TIME (0)
#endif

#if !defined SHELLGAME_SHUFFLE_ANIM_LIBRARY
    #define SHELLGAME_SHUFFLE_ANIM_LIBRARY "CASINO"
#endif

#if !defined SHELLGAME_SHUFFLE_ANIM_NAME
    #define SHELLGAME_SHUFFLE_ANIM_NAME "dealone"
#endif

#if !defined SHELLGAME_SHUFFLE_ANIM_DELTA
    #define SHELLGAME_SHUFFLE_ANIM_DELTA (4.1)
#endif

#if !defined SHELLGAME_SHUFFLE_ANIM_TIME
    #define SHELLGAME_SHUFFLE_ANIM_TIME (0)
#endif

#if !defined SHELLGAME_CURRENCY_PREFIX
    #define SHELLGAME_CURRENCY_PREFIX "$"
#endif

// Default scene assets. Define these before the include to override them.
#if !defined SHELLGAME_MODEL_TABLE
    #define SHELLGAME_MODEL_TABLE (2725)
#endif
#if !defined SHELLGAME_MODEL_SHELL
    #define SHELLGAME_MODEL_SHELL (19835)
#endif
#if !defined SHELLGAME_MODEL_BALL
    #define SHELLGAME_MODEL_BALL (3101)
#endif
#if !defined SHELLGAME_MODEL_SELECTOR
    #define SHELLGAME_MODEL_SELECTOR (2992)
#endif
#if !defined SHELLGAME_DEALER_SKIN
    #define SHELLGAME_DEALER_SKIN (7)
#endif

#if !defined SHELLGAME_DEALER_FORWARD
    #define SHELLGAME_DEALER_FORWARD (0.52)
#endif

#if !defined SHELLGAME_DEALER_LATERAL
    #define SHELLGAME_DEALER_LATERAL (0.0)
#endif

#if !defined SHELLGAME_DEALER_Z_OFFSET
    #define SHELLGAME_DEALER_Z_OFFSET (0.1628)
#endif

#define INVALID_SHELLGAME_TABLE (-1)
#define SHELLGAME_UNLIMITED (0)

#define SG_INT_MAX (2147483647)
#define SG_INVALID_OBJECT (STREAMER_TAG_OBJECT:INVALID_STREAMER_ID)
#define SG_INVALID_AREA (STREAMER_TAG_AREA:INVALID_STREAMER_ID)
#define SG_NO_AREA_FILTER (STREAMER_TAG_AREA:-1)
#define SG_INVALID_ACTOR (STREAMER_TAG_ACTOR:INVALID_STREAMER_ID)
#define SG_SHELL_Z_OFFSET (0.5295)
#define SG_BALL_Z_OFFSET (-0.0591)
#define SG_SELECTOR_Z_OFFSET (-0.0911)
#define SG_SHELL_LIFT_FORWARD (0.1019)
#define SG_SHELL_LIFT_Z (0.0560)
#define SG_SHUFFLE_ARC (0.1150)
#define SG_MOVEMENT_PAIR_MASK (3)
#define SG_MOVEMENT_FAKE_FLAG (4)
#define SG_SLOT_LEFT (0)
#define SG_SLOT_CENTRE (1)
#define SG_SLOT_RIGHT (2)

#define SG_PRESSED(%0) (((newkeys & (%0)) == (%0)) && ((oldkeys & (%0)) != (%0)))

// -------------------------------------------------------------------------
// Public enums
// -------------------------------------------------------------------------

enum E_SHELLGAME_SLOT
{
    SHELLGAME_SLOT_LEFT,
    SHELLGAME_SLOT_CENTRE,
    SHELLGAME_SLOT_RIGHT
};

#define INVALID_SHELLGAME_SLOT (E_SHELLGAME_SLOT:-1)
#define SHELLGAME_SLOT_CENTER SHELLGAME_SLOT_CENTRE

enum E_SHELLGAME_STATE
{
    SHELLGAME_STATE_NONE,
    SHELLGAME_STATE_PREVIEW,
    SHELLGAME_STATE_LOWERING,
    SHELLGAME_STATE_SHUFFLING,
    SHELLGAME_STATE_SELECTING,
    SHELLGAME_STATE_REVEAL_SELECTED,
    SHELLGAME_STATE_REVEAL_ALL,
    SHELLGAME_STATE_BETWEEN_ROUNDS
};

enum E_SHELLGAME_RESULT
{
    SHELLGAME_RESULT_WIN,
    SHELLGAME_RESULT_LOSS,
    SHELLGAME_RESULT_TIMEOUT,
    SHELLGAME_RESULT_FORFEIT,
    SHELLGAME_RESULT_VOID
};

enum E_SHELLGAME_END_REASON
{
    SHELLGAME_END_LOST,
    SHELLGAME_END_TIMEOUT,
    SHELLGAME_END_STOPPED,
    SHELLGAME_END_COMPLETED,
    SHELLGAME_END_FORFEIT,
    SHELLGAME_END_DISCONNECT,
    SHELLGAME_END_TABLE_DESTROYED,
    SHELLGAME_END_INTERNAL_ERROR,
    SHELLGAME_END_SCRIPT_EXIT,
    SHELLGAME_END_VOIDED
};

enum E_SHELLGAME_TRANSACTION
{
    SHELLGAME_TRANSACTION_PAYOUT,
    SHELLGAME_TRANSACTION_REFUND
};

// -------------------------------------------------------------------------
// Internal data
// -------------------------------------------------------------------------

enum E_SG_TABLE_DATA
{
    bool:sgTableValid,
    bool:sgTableDestroying,
    bool:sgTableInCallback,
    Float:sgTableX,
    Float:sgTableY,
    Float:sgTableZ,
    Float:sgTableAngle,
    Float:sgTableRadius,
    sgTableWorld,
    sgTableInterior,
    Float:sgTableStreamDistance,
    Float:sgTableDrawDistance,
    STREAMER_TAG_OBJECT:sgTableObject,
    STREAMER_TAG_OBJECT:sgTableIdleShell[3],
    STREAMER_TAG_ACTOR:sgTableDealer,
    STREAMER_TAG_AREA:sgTableArea,
    sgTableBaseStake,
    Float:sgTablePayout,
    sgTableStartLevel,
    sgTableMaxLevel,
    sgTableBaseShuffles,
    sgTableShufflesPerLevel,
    sgTableMaxShuffles,
    sgTableBaseSwapMs,
    sgTableMinSwapMs,
    Float:sgTableSpeedPerLevel,
    sgTableFakeChance,
    sgTableSwapPauseMs,
    sgTablePreviewMs,
    sgTableLowerMs,
    sgTableChoiceMs,
    sgTableRevealMs,
    sgTableBetweenMs,
    sgTableCapacity,
    sgTableActivePlayers,
    sgTableShufflingPlayers
};

enum E_SG_PLAYER_DATA
{
    E_SHELLGAME_STATE:sgPlayerState,
    sgPlayerTable,
    sgPlayerNearbyTable,
    sgPlayerLevel,
    sgPlayerStake,
    sgPlayerWinReturn,
    bool:sgPlayerQuoteValid,
    sgPlayerQuoteTable,
    sgPlayerReturn,
    sgPlayerTotalNet,
    bool:sgPlayerStakeLive,
    STREAMER_TAG_OBJECT:sgPlayerShellObject[3],
    STREAMER_TAG_OBJECT:sgPlayerBallObject,
    STREAMER_TAG_OBJECT:sgPlayerSelectorObject,
    sgPlayerShellAtSlot[3],
    sgPlayerBallShell,
    sgPlayerSelectedSlot,
    sgPlayerCurrentSlot,
    bool:sgPlayerWon,
    sgPlayerShuffleCount,
    sgPlayerShuffleIndex,
    sgPlayerSwapSlotA,
    sgPlayerSwapSlotB,
    sgPlayerSwapShellA,
    sgPlayerSwapShellB,
    bool:sgPlayerSwapFake,
    bool:sgPlayerSwapActive,
    sgPlayerPhaseTick,
    sgPlayerSwapTick,
    sgPlayerSwapPauseTick,
    sgPlayerSwapDuration,
    sgPlayerChoiceTick,
    sgPlayerChoiceElapsed,
    sgPlayerChoiceMoves,
    sgPlayerTimer,
    sgPlayerGeneration,
    bool:sgPlayerInCallback,
    bool:sgPlayerRequireProximity,
    bool:sgPlayerPresentationOwned,
    bool:sgPlayerSuppressAnimations,
    bool:sgPlayerShuffleAnimationActive,
    E_SHELLGAME_TRANSACTION:sgPlayerPendingTransaction,
    sgPlayerPendingTable,
    sgPlayerPendingAmount,
    sgPlayerLastLeftRight,
    bool:sgPlayerRevealClosing,
    PlayerText:sgPlayerTextDrawBackground,
    PlayerText:sgPlayerTextDrawAccent,
    PlayerText:sgPlayerTextDrawTitle,
    PlayerText:sgPlayerTextDraw
};

#if defined SHELLGAME_INTERNAL_TESTING
    #define SG_INTERNAL_STOCK stock
    new
#else
    #define SG_INTERNAL_STOCK static stock
    static
#endif
sgTables[SHELLGAME_MAX_TABLES][E_SG_TABLE_DATA], sgPlayers[MAX_PLAYERS][E_SG_PLAYER_DATA], sgShuffleMovements[MAX_PLAYERS][SHELLGAME_MAX_SHUFFLES];

forward SG_InternalTick(playerid, generation);


// -------------------------------------------------------------------------
// Optional gamemode callbacks
// -------------------------------------------------------------------------
// Pay, payout, and refund overrides must be supplied together and return
// non-zero only after completing their transaction. Failed credits remain
// pending unless the gamemode settles or durably records them. Event callbacks
// are observational. Defer lifecycle calls until after they return.

forward OnShellGameGetStake(playerid, tableid, level);
forward OnShellGameCanPay(playerid, tableid, amount);
forward OnShellGamePay(playerid, tableid, amount);
forward OnShellGamePayout(playerid, tableid, amount);
forward OnShellGameRefund(playerid, tableid, amount);
forward OnShellGameTransactionFailed(playerid, tableid, E_SHELLGAME_TRANSACTION:transaction, amount);
forward OnShellGameTableCreated(tableid);
forward OnShellGameTableDestroyed(tableid);
forward OnShellGameEnterArea(playerid, tableid);
forward OnShellGameLeaveArea(playerid, tableid);
forward OnShellGameRoundStart(playerid, tableid, level, stake);
forward OnShellGameShuffleComplete(playerid, tableid, level);
forward OnShellGameChoiceLocked(playerid, tableid, level, E_SHELLGAME_SLOT:selectedSlot, responseMs, selectorMoves);
forward OnShellGameResult(playerid, tableid, level, E_SHELLGAME_SLOT:selectedSlot, E_SHELLGAME_SLOT:ballSlot, E_SHELLGAME_RESULT:result, stake, returnAmount);
forward OnShellGameLevelUp(playerid, tableid, newLevel);
forward OnShellGameEnd(playerid, tableid, E_SHELLGAME_END_REASON:reason, level, totalNet);

// -------------------------------------------------------------------------
// Internal helpers
// -------------------------------------------------------------------------

static stock bool:SG_IsPlayerIndexValid(playerid)
{
    return 0 <= playerid < MAX_PLAYERS;
}

stock bool:ShellGame_IsValidTable(tableid)
{
    return 0 <= tableid < SHELLGAME_MAX_TABLES && sgTables[tableid][sgTableValid];
}

static stock SG_GetFreeTableID()
{
    for (new tableid; tableid < SHELLGAME_MAX_TABLES; ++tableid)
    {
        if (!sgTables[tableid][sgTableValid] && !sgTables[tableid][sgTableDestroying] && !sgTables[tableid][sgTableInCallback])
        {
            return tableid;
        }
    }
    return INVALID_SHELLGAME_TABLE;
}

static stock SG_SaturatingAdd(value, addition)
{
    if (addition > 0 && value > SG_INT_MAX - addition)
    {
        return SG_INT_MAX;
    }
    if (addition < 0 && value < (-SG_INT_MAX - 1) - addition)
    {
        return (-SG_INT_MAX - 1);
    }
    return value + addition;
}

SG_INTERNAL_STOCK SG_MultiplyClamped(a, b)
{
    if (a <= 0 || b <= 0)
    {
        return 0;
    }
    if (a > SG_INT_MAX / b)
    {
        return SG_INT_MAX;
    }
    return a * b;
}

static stock SG_LocalToWorld(tableid, Float:localForward, Float:lateral, &Float:x, &Float:y)
{
    new const Float:angle = sgTables[tableid][sgTableAngle];
    x = sgTables[tableid][sgTableX] + localForward * floatsin(angle, degrees) + lateral * floatcos(angle, degrees);
    y = sgTables[tableid][sgTableY] - localForward * floatcos(angle, degrees) + lateral * floatsin(angle, degrees);
}

static stock Float:SG_GetSlotLateral(slot)
{
    switch (slot)
    {
        case SG_SLOT_LEFT:
            return 0.15808;
        case SG_SLOT_RIGHT:
            return -0.15796;
    }
    return 0.0;
}

SG_INTERNAL_STOCK SG_GetSlotPosition(tableid, slot, &Float:x, &Float:y, &Float:z)
{
    SG_LocalToWorld(tableid, 0.0, SG_GetSlotLateral(slot), x, y);
    z = sgTables[tableid][sgTableZ] + SG_SHELL_Z_OFFSET;
}

static stock SG_GetLiftedPosition(tableid, slot, &Float:x, &Float:y, &Float:z)
{
    SG_LocalToWorld(tableid, SG_SHELL_LIFT_FORWARD, SG_GetSlotLateral(slot), x, y);
    z = sgTables[tableid][sgTableZ] + SG_SHELL_Z_OFFSET + SG_SHELL_LIFT_Z;
}

SG_INTERNAL_STOCK SG_GetBallPosition(tableid, slot, &Float:x, &Float:y, &Float:z)
{
    SG_LocalToWorld(tableid, 0.0, SG_GetSlotLateral(slot), x, y);
    z = sgTables[tableid][sgTableZ] + SG_SHELL_Z_OFFSET + SG_BALL_Z_OFFSET;
}

static stock SG_GetSelectorPosition(tableid, slot, &Float:x, &Float:y, &Float:z)
{
    SG_LocalToWorld(tableid, -0.012, SG_GetSlotLateral(slot), x, y);
    z = sgTables[tableid][sgTableZ] + SG_SHELL_Z_OFFSET + SG_SELECTOR_Z_OFFSET;
}

SG_INTERNAL_STOCK SG_FindShellSlot(playerid, shellIdentity)
{
    for (new slot; slot < 3; ++slot)
    {
        if (sgPlayers[playerid][sgPlayerShellAtSlot][slot] == shellIdentity)
        {
            return slot;
        }
    }
    return _:INVALID_SHELLGAME_SLOT;
}

SG_INTERNAL_STOCK bool:SG_IsPermutationValid(playerid)
{
    new mask;
    for (new slot; slot < 3; ++slot)
    {
        new const shell = sgPlayers[playerid][sgPlayerShellAtSlot][slot];
        if (shell < 0 || shell > 2 || (mask & (1 << shell)))
        {
            return false;
        }
        mask |= 1 << shell;
    }
    return mask == 0x7;
}

static stock bool:SG_HasElapsed(now, start, duration)
{
    new const elapsed = now - start;
    return elapsed < 0 || elapsed >= duration;
}

SG_INTERNAL_STOCK SG_GetPairSlots(pair, &slotA, &slotB)
{
    switch (pair)
    {
        case 0:
        {
            slotA = SG_SLOT_LEFT;
            slotB = SG_SLOT_CENTRE;
        }
        case 1:
        {
            slotA = SG_SLOT_CENTRE;
            slotB = SG_SLOT_RIGHT;
        }
        default:
        {
            slotA = SG_SLOT_LEFT;
            slotB = SG_SLOT_RIGHT;
        }
    }
}

SG_INTERNAL_STOCK bool:SG_SetShellPosition(playerid, shellIdentity, slot, bool:lifted = false)
{
    new const tableid = sgPlayers[playerid][sgPlayerTable];
    if (!ShellGame_IsValidTable(tableid)
        || shellIdentity < SG_SLOT_LEFT
        || shellIdentity > SG_SLOT_RIGHT
        || slot < SG_SLOT_LEFT
        || slot > SG_SLOT_RIGHT)
    {
        return false;
    }

    new const STREAMER_TAG_OBJECT:objectid =
        sgPlayers[playerid][sgPlayerShellObject][shellIdentity];
    if (objectid == SG_INVALID_OBJECT || !IsValidDynamicObject(objectid))
    {
        return false;
    }

    new Float:x, Float:y, Float:z;
    if (lifted)
    {
        SG_GetLiftedPosition(tableid, slot, x, y, z);
    }
    else
    {
        SG_GetSlotPosition(tableid, slot, x, y, z);
    }

    // Stop any active Streamer movement before snapping to a canonical pose.
    StopDynamicObject(objectid);
    return SetDynamicObjectPos(objectid, x, y, z)
        && SetDynamicObjectRot(
            objectid,
            180.0,
            lifted ? -50.0 : 0.0,
            sgTables[tableid][sgTableAngle] - 90.0
        );
}

static stock SG_GetShellMoveDuration(tableid, phaseDuration)
{
    new duration = sgTables[tableid][sgTableLowerMs];
    if (duration > phaseDuration)
    {
        duration = phaseDuration;
    }
    return duration;
}

SG_INTERNAL_STOCK bool:SG_MoveShellToPose(
    playerid,
    shellIdentity,
    slot,
    bool:lifted,
    durationMs
)
{
    new const tableid = sgPlayers[playerid][sgPlayerTable];
    if (!ShellGame_IsValidTable(tableid)
        || shellIdentity < SG_SLOT_LEFT
        || shellIdentity > SG_SLOT_RIGHT
        || slot < SG_SLOT_LEFT
        || slot > SG_SLOT_RIGHT)
    {
        return false;
    }

    new const STREAMER_TAG_OBJECT:objectid =
        sgPlayers[playerid][sgPlayerShellObject][shellIdentity];
    if (objectid == SG_INVALID_OBJECT || !IsValidDynamicObject(objectid))
    {
        return false;
    }
    // Snap sub-tick durations. Streamer may truncate 1 ms moves to zero.
    if (durationMs <= 1 || durationMs < SHELLGAME_TICK_MS)
    {
        return SG_SetShellPosition(playerid, shellIdentity, slot, lifted);
    }

    new Float:targetX, Float:targetY, Float:targetZ;
    if (lifted)
    {
        SG_GetLiftedPosition(tableid, slot, targetX, targetY, targetZ);
    }
    else
    {
        SG_GetSlotPosition(tableid, slot, targetX, targetY, targetZ);
    }

    // Capture Streamer's interpolated position before stopping the move.
    new Float:currentX, Float:currentY, Float:currentZ;
    if (!GetDynamicObjectPos(objectid, currentX, currentY, currentZ))
    {
        return false;
    }
    StopDynamicObject(objectid);

    new const Float:deltaX = targetX - currentX;
    new const Float:deltaY = targetY - currentY;
    new const Float:deltaZ = targetZ - currentZ;
    new const Float:distance = floatsqroot(
        deltaX * deltaX + deltaY * deltaY + deltaZ * deltaZ
    );
    if (distance < 0.0001)
    {
        return SG_SetShellPosition(playerid, shellIdentity, slot, lifted);
    }

    new const Float:speed = distance * 1000.0 / float(durationMs);
    return MoveDynamicObject(
        objectid,
        targetX,
        targetY,
        targetZ,
        speed,
        180.0,
        lifted ? -50.0 : 0.0,
        sgTables[tableid][sgTableAngle] - 90.0
    ) > 0;
}

static stock bool:SG_MoveAllShellsToPose(playerid, bool:lifted, durationMs)
{
    new bool:success = true;
    for (new slot; slot < 3; ++slot)
    {
        new const shell = sgPlayers[playerid][sgPlayerShellAtSlot][slot];
        if (!SG_MoveShellToPose(playerid, shell, slot, lifted, durationMs))
        {
            success = false;
        }
    }
    return success;
}

static stock SG_UpdateBallPosition(playerid)
{
    if (sgPlayers[playerid][sgPlayerBallObject] == SG_INVALID_OBJECT
        || !IsValidDynamicObject(sgPlayers[playerid][sgPlayerBallObject]))
    {
        return 0;
    }

    new const tableid = sgPlayers[playerid][sgPlayerTable];
    new const ballSlot = SG_FindShellSlot(playerid, sgPlayers[playerid][sgPlayerBallShell]);
    if (ballSlot == _:INVALID_SHELLGAME_SLOT)
    {
        return 0;
    }

    new Float:x, Float:y, Float:z;
    SG_GetBallPosition(tableid, ballSlot, x, y, z);
    SetDynamicObjectPos(sgPlayers[playerid][sgPlayerBallObject], x, y, z);
    return 1;
}

SG_INTERNAL_STOCK bool:SG_CreateBallObject(playerid)
{
    if (sgPlayers[playerid][sgPlayerBallObject] != SG_INVALID_OBJECT)
    {
        return SG_UpdateBallPosition(playerid) != 0;
    }

    new const tableid = sgPlayers[playerid][sgPlayerTable];
    new const ballSlot = SG_FindShellSlot(playerid, sgPlayers[playerid][sgPlayerBallShell]);
    if (!ShellGame_IsValidTable(tableid)
        || ballSlot == _:INVALID_SHELLGAME_SLOT)
    {
        return false;
    }

    new Float:x, Float:y, Float:z;
    SG_GetBallPosition(tableid, ballSlot, x, y, z);
    sgPlayers[playerid][sgPlayerBallObject] = CreateDynamicObject(
        SHELLGAME_MODEL_BALL,
        x,
        y,
        z,
        150.0,
        0.0,
        sgTables[tableid][sgTableAngle] - 90.0,
        sgTables[tableid][sgTableWorld],
        sgTables[tableid][sgTableInterior],
        playerid,
        sgTables[tableid][sgTableStreamDistance],
        sgTables[tableid][sgTableDrawDistance],
        SG_NO_AREA_FILTER,
        SHELLGAME_STREAMER_PRIORITY
    );
    return sgPlayers[playerid][sgPlayerBallObject] != SG_INVALID_OBJECT;
}

SG_INTERNAL_STOCK bool:SG_HideBallObject(playerid)
{
    if (sgPlayers[playerid][sgPlayerBallObject] == SG_INVALID_OBJECT)
    {
        return true;
    }

    new const STREAMER_TAG_OBJECT:objectid = sgPlayers[playerid][sgPlayerBallObject];
    if (!DestroyDynamicObject(objectid))
    {
        return false;
    }
    if (IsValidDynamicObject(objectid))
    {
        // Keep the handle so cleanup can retry.
        return false;
    }
    sgPlayers[playerid][sgPlayerBallObject] = SG_INVALID_OBJECT;

    // Remove the destroyed ball from the frozen player's stream immediately.
    if (IsPlayerConnected(playerid))
    {
        Streamer_Update(playerid, STREAMER_TYPE_OBJECT);
    }
    return true;
}

SG_INTERNAL_STOCK bool:SG_SynchroniseSessionObjects(
    playerid,
    bool:requireSelector,
    bool:requireBall
);

static stock bool:SG_HideSelector(playerid)
{
    if (sgPlayers[playerid][sgPlayerSelectorObject] == SG_INVALID_OBJECT)
    {
        return true;
    }

    new const STREAMER_TAG_OBJECT:objectid = sgPlayers[playerid][sgPlayerSelectorObject];
    if (!DestroyDynamicObject(objectid) || IsValidDynamicObject(objectid))
    {
        return false;
    }
    sgPlayers[playerid][sgPlayerSelectorObject] = SG_INVALID_OBJECT;
    return true;
}

SG_INTERNAL_STOCK bool:SG_UpdateSelector(playerid)
{
    new const tableid = sgPlayers[playerid][sgPlayerTable];
    if (!ShellGame_IsValidTable(tableid))
    {
        return false;
    }

    new Float:x, Float:y, Float:z;
    SG_GetSelectorPosition(tableid, sgPlayers[playerid][sgPlayerCurrentSlot], x, y, z);

    if (sgPlayers[playerid][sgPlayerSelectorObject] == SG_INVALID_OBJECT)
    {
        sgPlayers[playerid][sgPlayerSelectorObject] = CreateDynamicObject(
            SHELLGAME_MODEL_SELECTOR,
            x,
            y,
            z,
            0.0,
            0.0,
            sgTables[tableid][sgTableAngle] - 90.0,
            sgTables[tableid][sgTableWorld],
            sgTables[tableid][sgTableInterior],
            playerid,
            sgTables[tableid][sgTableStreamDistance],
            sgTables[tableid][sgTableDrawDistance],
            SG_NO_AREA_FILTER,
            SHELLGAME_STREAMER_PRIORITY
        );
        if (sgPlayers[playerid][sgPlayerSelectorObject] == SG_INVALID_OBJECT)
        {
            return false;
        }

        if (!SG_SynchroniseSessionObjects(playerid, true, false))
        {
            SG_HideSelector(playerid);
            return false;
        }
        return true;
    }

    if (!SetDynamicObjectPos(sgPlayers[playerid][sgPlayerSelectorObject], x, y, z))
    {
        return false;
    }
    return SG_SynchroniseSessionObjects(playerid, true, false);
}

static stock SG_DestroyTextDraw(playerid)
{
    if (sgPlayers[playerid][sgPlayerTextDraw] != INVALID_PLAYER_TEXT_DRAW)
    {
        PlayerTextDrawDestroy(playerid, sgPlayers[playerid][sgPlayerTextDraw]);
        sgPlayers[playerid][sgPlayerTextDraw] = INVALID_PLAYER_TEXT_DRAW;
    }
    if (sgPlayers[playerid][sgPlayerTextDrawTitle] != INVALID_PLAYER_TEXT_DRAW)
    {
        PlayerTextDrawDestroy(playerid, sgPlayers[playerid][sgPlayerTextDrawTitle]);
        sgPlayers[playerid][sgPlayerTextDrawTitle] = INVALID_PLAYER_TEXT_DRAW;
    }
    if (sgPlayers[playerid][sgPlayerTextDrawAccent] != INVALID_PLAYER_TEXT_DRAW)
    {
        PlayerTextDrawDestroy(playerid, sgPlayers[playerid][sgPlayerTextDrawAccent]);
        sgPlayers[playerid][sgPlayerTextDrawAccent] = INVALID_PLAYER_TEXT_DRAW;
    }
    if (sgPlayers[playerid][sgPlayerTextDrawBackground] != INVALID_PLAYER_TEXT_DRAW)
    {
        PlayerTextDrawDestroy(playerid, sgPlayers[playerid][sgPlayerTextDrawBackground]);
        sgPlayers[playerid][sgPlayerTextDrawBackground] = INVALID_PLAYER_TEXT_DRAW;
    }
}

static stock SG_ConfigureSpriteTextDraw(
    playerid,
    PlayerText:textdraw,
    Float:width,
    Float:height,
    colour
)
{
    PlayerTextDrawAlignment(playerid, textdraw, TEXT_DRAW_ALIGN_LEFT);
    PlayerTextDrawTextSize(playerid, textdraw, width, height);
    PlayerTextDrawColour(playerid, textdraw, colour);
    PlayerTextDrawBackgroundColour(playerid, textdraw, 0x00000000);
    PlayerTextDrawSetOutline(playerid, textdraw, 0);
    PlayerTextDrawSetShadow(playerid, textdraw, 0);
    PlayerTextDrawFont(playerid, textdraw, TEXT_DRAW_FONT_SPRITE_DRAW);
    PlayerTextDrawSetProportional(playerid, textdraw, true);
    PlayerTextDrawSetSelectable(playerid, textdraw, false);
}

static stock SG_CreateTextDraw(playerid)
{
    if (sgPlayers[playerid][sgPlayerTextDrawBackground] != INVALID_PLAYER_TEXT_DRAW
        && sgPlayers[playerid][sgPlayerTextDrawAccent] != INVALID_PLAYER_TEXT_DRAW
        && sgPlayers[playerid][sgPlayerTextDrawTitle] != INVALID_PLAYER_TEXT_DRAW
        && sgPlayers[playerid][sgPlayerTextDraw] != INVALID_PLAYER_TEXT_DRAW)
    {
        return 1;
    }

    // Discard any partial textdraw allocation before rebuilding.
    SG_DestroyTextDraw(playerid);

    new PlayerText:background = CreatePlayerTextDraw(
        playerid,
        218.0,
        344.0,
        "LD_SPAC:white"
    );
    if (background == INVALID_PLAYER_TEXT_DRAW)
    {
        return 0;
    }
    sgPlayers[playerid][sgPlayerTextDrawBackground] = background;
    SG_ConfigureSpriteTextDraw(playerid, background, 204.0, 62.0, 0x101820E6);

    new PlayerText:accent = CreatePlayerTextDraw(
        playerid,
        218.0,
        344.0,
        "LD_SPAC:white"
    );
    if (accent == INVALID_PLAYER_TEXT_DRAW)
    {
        SG_DestroyTextDraw(playerid);
        return 0;
    }
    sgPlayers[playerid][sgPlayerTextDrawAccent] = accent;
    SG_ConfigureSpriteTextDraw(playerid, accent, 204.0, 2.0, 0xF2D16BFF);

    new PlayerText:title = CreatePlayerTextDraw(playerid, 320.0, 349.0, "SHELL GAME");
    if (title == INVALID_PLAYER_TEXT_DRAW)
    {
        SG_DestroyTextDraw(playerid);
        return 0;
    }
    PlayerTextDrawAlignment(playerid, title, TEXT_DRAW_ALIGN_CENTRE);
    PlayerTextDrawLetterSize(playerid, title, 0.24, 0.95);
    PlayerTextDrawUseBox(playerid, title, false);
    PlayerTextDrawColour(playerid, title, 0xF2D16BFF);
    PlayerTextDrawBackgroundColour(playerid, title, 0x000000FF);
    PlayerTextDrawSetOutline(playerid, title, 1);
    PlayerTextDrawSetShadow(playerid, title, 0);
    PlayerTextDrawFont(playerid, title, TEXT_DRAW_FONT_2);
    PlayerTextDrawSetProportional(playerid, title, true);
    PlayerTextDrawSetSelectable(playerid, title, false);
    sgPlayers[playerid][sgPlayerTextDrawTitle] = title;

    new PlayerText:textdraw = CreatePlayerTextDraw(playerid, 320.0, 361.0, "_");
    if (textdraw == INVALID_PLAYER_TEXT_DRAW)
    {
        SG_DestroyTextDraw(playerid);
        return 0;
    }
    PlayerTextDrawAlignment(playerid, textdraw, TEXT_DRAW_ALIGN_CENTRE);
    PlayerTextDrawLetterSize(playerid, textdraw, 0.22, 0.95);
    PlayerTextDrawUseBox(playerid, textdraw, false);
    PlayerTextDrawColour(playerid, textdraw, 0xFFFFFFFF);
    PlayerTextDrawBackgroundColour(playerid, textdraw, 0x000000FF);
    PlayerTextDrawSetOutline(playerid, textdraw, 1);
    PlayerTextDrawSetShadow(playerid, textdraw, 0);
    PlayerTextDrawFont(playerid, textdraw, TEXT_DRAW_FONT_1);
    PlayerTextDrawSetProportional(playerid, textdraw, true);
    PlayerTextDrawSetSelectable(playerid, textdraw, false);
    sgPlayers[playerid][sgPlayerTextDraw] = textdraw;
    return 1;
}

static stock SG_ShowStatus(playerid, const text[])
{
    #if defined SHELLGAME_DISABLE_DEFAULT_UI
        #pragma unused playerid, text
        return 1;
    #else
        if (!SG_CreateTextDraw(playerid))
        {
            return 0;
        }
        PlayerTextDrawSetString(playerid, sgPlayers[playerid][sgPlayerTextDraw], text);
        PlayerTextDrawShow(playerid, sgPlayers[playerid][sgPlayerTextDrawBackground]);
        PlayerTextDrawShow(playerid, sgPlayers[playerid][sgPlayerTextDrawAccent]);
        PlayerTextDrawShow(playerid, sgPlayers[playerid][sgPlayerTextDrawTitle]);
        PlayerTextDrawShow(playerid, sgPlayers[playerid][sgPlayerTextDraw]);
        return 1;
    #endif
}

static stock SG_HideStatus(playerid)
{
    #if defined SHELLGAME_DISABLE_DEFAULT_UI
        #pragma unused playerid
        return;
    #else
        if (sgPlayers[playerid][sgPlayerTextDrawBackground] != INVALID_PLAYER_TEXT_DRAW)
        {
            PlayerTextDrawHide(playerid, sgPlayers[playerid][sgPlayerTextDrawBackground]);
        }
        if (sgPlayers[playerid][sgPlayerTextDrawAccent] != INVALID_PLAYER_TEXT_DRAW)
        {
            PlayerTextDrawHide(playerid, sgPlayers[playerid][sgPlayerTextDrawAccent]);
        }
        if (sgPlayers[playerid][sgPlayerTextDrawTitle] != INVALID_PLAYER_TEXT_DRAW)
        {
            PlayerTextDrawHide(playerid, sgPlayers[playerid][sgPlayerTextDrawTitle]);
        }
        if (sgPlayers[playerid][sgPlayerTextDraw] != INVALID_PLAYER_TEXT_DRAW)
        {
            PlayerTextDrawHide(playerid, sgPlayers[playerid][sgPlayerTextDraw]);
        }
    #endif
}

static stock SG_ShowRoundHeader(playerid, const phase[])
{
    new text[192];
    format(
        text,
        sizeof text,
        "%s~n~~w~Level %d  -  Stake %s%d",
        phase,
        sgPlayers[playerid][sgPlayerLevel],
        SHELLGAME_CURRENCY_PREFIX,
        sgPlayers[playerid][sgPlayerStake]
    );
    return SG_ShowStatus(playerid, text);
}

static stock SG_Notify(playerid, colour, const message[])
{
    #if defined SHELLGAME_DISABLE_DEFAULT_UI
        #pragma unused playerid, colour, message
        return;
    #else
        if (IsPlayerConnected(playerid))
        {
            SendClientMessage(playerid, colour, message);
        }
    #endif
}

static stock SG_PlayInterfaceSound(playerid, soundid)
{
    #if defined SHELLGAME_DISABLE_DEFAULT_SOUNDS
        #pragma unused playerid, soundid
        return 1;
    #else
        if (!IsPlayerConnected(playerid) || soundid <= 0)
        {
            return 0;
        }
        PlayerPlaySound(playerid, soundid, 0.0, 0.0, 0.0);
        return 1;
    #endif
}

static stock SG_PreloadAnimationLibraries(playerid)
{
    #if defined SHELLGAME_DISABLE_DEFAULT_EXIT_ANIMATIONS \
        && defined SHELLGAME_DISABLE_DEFAULT_SHUFFLE_ANIMATIONS
        #pragma unused playerid
    #else
        if (!IsPlayerConnected(playerid))
        {
            return;
        }

        // Dynamic actor animations require every viewer to preload the library.
        #if !defined SHELLGAME_DISABLE_DEFAULT_EXIT_ANIMATIONS
            ApplyAnimation(
                playerid,
                SHELLGAME_EXIT_ANIM_LIBRARY,
                "null",
                SHELLGAME_EXIT_ANIM_DELTA,
                false,
                false,
                false,
                false,
                0,
                SYNC_NONE
            );
        #endif

        #if !defined SHELLGAME_DISABLE_DEFAULT_SHUFFLE_ANIMATIONS
            #if !defined SHELLGAME_DISABLE_DEFAULT_EXIT_ANIMATIONS
                if (strcmp(
                    SHELLGAME_SHUFFLE_ANIM_LIBRARY,
                    SHELLGAME_EXIT_ANIM_LIBRARY,
                    true
                ))
                {
            #endif
                    ApplyAnimation(
                        playerid,
                        SHELLGAME_SHUFFLE_ANIM_LIBRARY,
                        "null",
                        SHELLGAME_SHUFFLE_ANIM_DELTA,
                        false,
                        false,
                        false,
                        false,
                        0,
                        SYNC_NONE
                    );
            #if !defined SHELLGAME_DISABLE_DEFAULT_EXIT_ANIMATIONS
                }
            #endif
        #endif
    #endif
}

static stock SG_ApplyExitAnimations(
    playerid,
    tableid,
    bool:animatePlayer,
    bool:animateDealer
)
{
    #if defined SHELLGAME_DISABLE_DEFAULT_EXIT_ANIMATIONS
        #pragma unused playerid, tableid, animatePlayer, animateDealer
        return;
    #else
        if (animatePlayer
            && IsPlayerConnected(playerid)
            && IsPlayerSpawned(playerid)
            && GetPlayerState(playerid) == PLAYER_STATE_ONFOOT)
        {
            ApplyAnimation(
                playerid,
                SHELLGAME_EXIT_ANIM_LIBRARY,
                SHELLGAME_EXIT_ANIM_NAME,
                SHELLGAME_EXIT_ANIM_DELTA,
                false,
                false,
                false,
                false,
                SHELLGAME_EXIT_ANIM_TIME,
                SYNC_ALL
            );
        }

        if (animateDealer
            && ShellGame_IsValidTable(tableid)
            && sgTables[tableid][sgTableDealer] != SG_INVALID_ACTOR
            && IsValidDynamicActor(sgTables[tableid][sgTableDealer]))
        {
            ApplyDynamicActorAnimation(
                sgTables[tableid][sgTableDealer],
                SHELLGAME_EXIT_ANIM_LIBRARY,
                SHELLGAME_EXIT_ANIM_NAME,
                SHELLGAME_EXIT_ANIM_DELTA,
                false,
                false,
                false,
                false,
                SHELLGAME_EXIT_ANIM_TIME
            );
        }
    #endif
}

static stock SG_ApplyShuffleAnimations(playerid, tableid)
{
    #if defined SHELLGAME_DISABLE_DEFAULT_SHUFFLE_ANIMATIONS
        #pragma unused tableid
        sgPlayers[playerid][sgPlayerShuffleAnimationActive] = false;
        return;
    #else
        if (sgPlayers[playerid][sgPlayerShuffleAnimationActive])
        {
            return;
        }
        sgPlayers[playerid][sgPlayerShuffleAnimationActive] = true;
        new bool:startDealerAnimation;
        if (ShellGame_IsValidTable(tableid))
        {
            startDealerAnimation =
                sgTables[tableid][sgTableShufflingPlayers] == 0;
            ++sgTables[tableid][sgTableShufflingPlayers];
        }
        if (sgPlayers[playerid][sgPlayerPresentationOwned]
            && IsPlayerConnected(playerid)
            && IsPlayerSpawned(playerid)
            && GetPlayerState(playerid) == PLAYER_STATE_ONFOOT)
        {
            ApplyAnimation(
                playerid,
                SHELLGAME_SHUFFLE_ANIM_LIBRARY,
                SHELLGAME_SHUFFLE_ANIM_NAME,
                SHELLGAME_SHUFFLE_ANIM_DELTA,
                true,
                false,
                false,
                false,
                SHELLGAME_SHUFFLE_ANIM_TIME,
                SYNC_ALL
            );
        }

        if (startDealerAnimation
            && ShellGame_IsValidTable(tableid)
            && !sgTables[tableid][sgTableDestroying]
            && sgTables[tableid][sgTableDealer] != SG_INVALID_ACTOR
            && IsValidDynamicActor(sgTables[tableid][sgTableDealer]))
        {
            ApplyDynamicActorAnimation(
                sgTables[tableid][sgTableDealer],
                SHELLGAME_SHUFFLE_ANIM_LIBRARY,
                SHELLGAME_SHUFFLE_ANIM_NAME,
                SHELLGAME_SHUFFLE_ANIM_DELTA,
                true,
                false,
                false,
                false,
                SHELLGAME_SHUFFLE_ANIM_TIME
            );
        }
    #endif
}

static stock SG_StopShuffleAnimations(playerid, tableid)
{
    #if defined SHELLGAME_DISABLE_DEFAULT_SHUFFLE_ANIMATIONS
        #pragma unused tableid
        sgPlayers[playerid][sgPlayerShuffleAnimationActive] = false;
        return;
    #else
        if (!sgPlayers[playerid][sgPlayerShuffleAnimationActive])
        {
            return;
        }
        sgPlayers[playerid][sgPlayerShuffleAnimationActive] = false;

        if (sgPlayers[playerid][sgPlayerPresentationOwned]
            && IsPlayerConnected(playerid)
            && IsPlayerSpawned(playerid)
            && GetPlayerState(playerid) == PLAYER_STATE_ONFOOT)
        {
            ClearAnimations(playerid, SYNC_ALL);
        }

        new bool:stopDealerAnimation;
        if (ShellGame_IsValidTable(tableid))
        {
            if (sgTables[tableid][sgTableShufflingPlayers] > 0)
            {
                --sgTables[tableid][sgTableShufflingPlayers];
            }
            stopDealerAnimation =
                sgTables[tableid][sgTableShufflingPlayers] == 0;
        }
        if (stopDealerAnimation
            && sgTables[tableid][sgTableDealer] != SG_INVALID_ACTOR
            && IsValidDynamicActor(sgTables[tableid][sgTableDealer]))
        {
            ClearDynamicActorAnimations(sgTables[tableid][sgTableDealer]);
        }
    #endif
}

// -------------------------------------------------------------------------
// Economy helpers
// -------------------------------------------------------------------------

static stock bool:SG_IsEconomyAdapterValid()
{
    new const customPay = funcidx("OnShellGamePay") != -1;
    new const customPayout = funcidx("OnShellGamePayout") != -1;
    new const customRefund = funcidx("OnShellGameRefund") != -1;
    return (!customPay && !customPayout && !customRefund)
        || (customPay && customPayout && customRefund);
}

static stock bool:SG_RecordFailedCredit(
    playerid,
    tableid,
    E_SHELLGAME_TRANSACTION:transaction,
    amount
)
{
    sgPlayers[playerid][sgPlayerPendingTransaction] = transaction;
    sgPlayers[playerid][sgPlayerPendingTable] = tableid;
    sgPlayers[playerid][sgPlayerPendingAmount] = amount;

    if (funcidx("OnShellGameTransactionFailed") != -1)
    {
        sgPlayers[playerid][sgPlayerInCallback] = true;
        new const accepted = CallLocalFunction(
            "OnShellGameTransactionFailed",
            "iiii",
            playerid,
            tableid,
            _:transaction,
            amount
        );
        sgPlayers[playerid][sgPlayerInCallback] = false;
        if (accepted)
        {
            sgPlayers[playerid][sgPlayerPendingTable] = INVALID_SHELLGAME_TABLE;
            sgPlayers[playerid][sgPlayerPendingAmount] = 0;
        }
    }
    if (sgPlayers[playerid][sgPlayerPendingAmount] > 0)
    {
        printf(
            "[shellgame] WARNING: player %d has an unsettled transaction (%d, amount %d, table %d).",
            playerid,
            _:transaction,
            amount,
            tableid
        );
    }
    return sgPlayers[playerid][sgPlayerPendingAmount] > 0;
}

static stock SG_GetStake(playerid, tableid, level)
{
    if (funcidx("OnShellGameGetStake") != -1)
    {
        sgPlayers[playerid][sgPlayerInCallback] = true;
        new const amount = CallLocalFunction("OnShellGameGetStake", "iii", playerid, tableid, level);
        sgPlayers[playerid][sgPlayerInCallback] = false;
        return amount < 0 ? 0 : amount;
    }
    return SG_MultiplyClamped(sgTables[tableid][sgTableBaseStake], level);
}

static stock bool:SG_CanPay(playerid, tableid, amount)
{
    if (amount <= 0)
    {
        return true;
    }
    if (funcidx("OnShellGameCanPay") != -1)
    {
        sgPlayers[playerid][sgPlayerInCallback] = true;
        new const result = CallLocalFunction("OnShellGameCanPay", "iii", playerid, tableid, amount);
        sgPlayers[playerid][sgPlayerInCallback] = false;
        return result != 0;
    }
    if (funcidx("OnShellGamePay") != -1)
    {
        // Without CanPay, custom economies validate inside their Pay callback.
        return true;
    }
    return GetPlayerMoney(playerid) >= amount;
}

static stock bool:SG_Pay(playerid, tableid, amount)
{
    if (amount <= 0)
    {
        return true;
    }
    if (funcidx("OnShellGamePay") != -1)
    {
        sgPlayers[playerid][sgPlayerInCallback] = true;
        new const result = CallLocalFunction("OnShellGamePay", "iii", playerid, tableid, amount);
        sgPlayers[playerid][sgPlayerInCallback] = false;
        return result != 0;
    }
    return bool:(GivePlayerMoney(playerid, -amount));
}

static stock bool:SG_Payout(playerid, tableid, amount)
{
    if (amount <= 0)
    {
        return true;
    }
    if (funcidx("OnShellGamePayout") != -1)
    {
        sgPlayers[playerid][sgPlayerInCallback] = true;
        new const result = CallLocalFunction("OnShellGamePayout", "iii", playerid, tableid, amount);
        sgPlayers[playerid][sgPlayerInCallback] = false;
        return result != 0;
    }
    return bool:(GivePlayerMoney(playerid, amount));
}

static stock bool:SG_Refund(playerid, tableid, amount)
{
    if (amount <= 0)
    {
        return true;
    }
    if (funcidx("OnShellGameRefund") != -1)
    {
        sgPlayers[playerid][sgPlayerInCallback] = true;
        new const result = CallLocalFunction("OnShellGameRefund", "iii", playerid, tableid, amount);
        sgPlayers[playerid][sgPlayerInCallback] = false;
        return result != 0;
    }
    return bool:(GivePlayerMoney(playerid, amount));
}

static stock SG_CalculateReturn(tableid, stake)
{
    new const Float:value = float(stake) * sgTables[tableid][sgTablePayout];
    if (value >= float(SG_INT_MAX))
    {
        return SG_INT_MAX;
    }
    return floatround(value, floatround_floor);
}

static stock bool:SG_IsPlayerEligible(playerid)
{
    if (!IsPlayerConnected(playerid)
        || IsPlayerNPC(playerid)
        || !IsPlayerSpawned(playerid)
        || GetPlayerState(playerid) != PLAYER_STATE_ONFOOT)
    {
        return false;
    }

    #if !defined SHELLGAME_DISABLE_DEFAULT_PRESENTATION
        if (!IsPlayerControllable(playerid)
            || GetPlayerCameraMode(playerid) != CAM_MODE_FOLLOWPED)
        {
            return false;
        }
    #endif
    return true;
}

SG_INTERNAL_STOCK SG_ShowTablePrompt(playerid, tableid)
{
    if (!SG_IsPlayerIndexValid(playerid)
        || !ShellGame_IsValidTable(tableid)
        || sgPlayers[playerid][sgPlayerState] != SHELLGAME_STATE_NONE
        || sgPlayers[playerid][sgPlayerInCallback]
        || !SG_IsPlayerEligible(playerid))
    {
        return 0;
    }

    new const level = sgTables[tableid][sgTableStartLevel];
    sgTables[tableid][sgTableInCallback] = true;
    new const stake = SG_GetStake(playerid, tableid, level);
    sgTables[tableid][sgTableInCallback] = false;
    new const winReturn = SG_CalculateReturn(tableid, stake);
    sgPlayers[playerid][sgPlayerLevel] = level;
    sgPlayers[playerid][sgPlayerStake] = stake;
    sgPlayers[playerid][sgPlayerWinReturn] = winReturn;
    sgPlayers[playerid][sgPlayerQuoteValid] = true;
    sgPlayers[playerid][sgPlayerQuoteTable] = tableid;
    new message[160];
    #if defined SHELLGAME_DISABLE_DEFAULT_CONTROLS
        format(
            message,
            sizeof message,
            "Shell Game: level %d costs %s%d and returns %s%d on a win.",
            level,
            SHELLGAME_CURRENCY_PREFIX,
            stake,
            SHELLGAME_CURRENCY_PREFIX,
            winReturn
        );
    #else
    format(
        message,
        sizeof message,
        "Shell Game: level %d costs %s%d and returns %s%d on a win. Press ENTER to play.",
        level,
        SHELLGAME_CURRENCY_PREFIX,
        stake,
        SHELLGAME_CURRENCY_PREFIX,
        winReturn
    );
    #endif
    SG_Notify(playerid, SHELLGAME_COLOUR_INFO, message);
    return 1;
}

SG_INTERNAL_STOCK SG_InvalidateQuote(playerid)
{
    sgPlayers[playerid][sgPlayerQuoteValid] = false;
    sgPlayers[playerid][sgPlayerQuoteTable] = INVALID_SHELLGAME_TABLE;
    if (sgPlayers[playerid][sgPlayerState] == SHELLGAME_STATE_NONE)
    {
        sgPlayers[playerid][sgPlayerLevel] = 0;
        sgPlayers[playerid][sgPlayerStake] = 0;
        sgPlayers[playerid][sgPlayerWinReturn] = 0;
    }
}

// -------------------------------------------------------------------------
// Player/session lifecycle
// -------------------------------------------------------------------------

static stock SG_InitPlayer(playerid)
{
    if (!SG_IsPlayerIndexValid(playerid))
    {
        return 0;
    }

    if (sgPlayers[playerid][sgPlayerPendingAmount] > 0)
    {
        printf(
            "[shellgame] WARNING: clearing player slot %d with an unsettled transaction; persist failures in OnShellGameTransactionFailed.",
            playerid
        );
    }

    sgPlayers[playerid][sgPlayerState] = SHELLGAME_STATE_NONE;
    sgPlayers[playerid][sgPlayerTable] = INVALID_SHELLGAME_TABLE;
    sgPlayers[playerid][sgPlayerNearbyTable] = INVALID_SHELLGAME_TABLE;
    sgPlayers[playerid][sgPlayerLevel] = 0;
    sgPlayers[playerid][sgPlayerStake] = 0;
    sgPlayers[playerid][sgPlayerWinReturn] = 0;
    sgPlayers[playerid][sgPlayerQuoteValid] = false;
    sgPlayers[playerid][sgPlayerQuoteTable] = INVALID_SHELLGAME_TABLE;
    sgPlayers[playerid][sgPlayerReturn] = 0;
    sgPlayers[playerid][sgPlayerTotalNet] = 0;
    sgPlayers[playerid][sgPlayerStakeLive] = false;
    sgPlayers[playerid][sgPlayerBallObject] = SG_INVALID_OBJECT;
    sgPlayers[playerid][sgPlayerSelectorObject] = SG_INVALID_OBJECT;
    sgPlayers[playerid][sgPlayerBallShell] = _:INVALID_SHELLGAME_SLOT;
    sgPlayers[playerid][sgPlayerSelectedSlot] = _:INVALID_SHELLGAME_SLOT;
    sgPlayers[playerid][sgPlayerCurrentSlot] = SG_SLOT_CENTRE;
    sgPlayers[playerid][sgPlayerChoiceElapsed] = 0;
    sgPlayers[playerid][sgPlayerChoiceMoves] = 0;
    sgPlayers[playerid][sgPlayerTimer] = INVALID_TIMER;
    sgPlayers[playerid][sgPlayerInCallback] = false;
    sgPlayers[playerid][sgPlayerRequireProximity] = true;
    sgPlayers[playerid][sgPlayerPresentationOwned] = false;
    sgPlayers[playerid][sgPlayerSuppressAnimations] = false;
    sgPlayers[playerid][sgPlayerShuffleAnimationActive] = false;
    sgPlayers[playerid][sgPlayerSwapFake] = false;
    sgPlayers[playerid][sgPlayerPendingTransaction] = SHELLGAME_TRANSACTION_REFUND;
    sgPlayers[playerid][sgPlayerPendingTable] = INVALID_SHELLGAME_TABLE;
    sgPlayers[playerid][sgPlayerPendingAmount] = 0;
    sgPlayers[playerid][sgPlayerLastLeftRight] = 0;
    sgPlayers[playerid][sgPlayerRevealClosing] = false;
    sgPlayers[playerid][sgPlayerTextDrawBackground] = INVALID_PLAYER_TEXT_DRAW;
    sgPlayers[playerid][sgPlayerTextDrawAccent] = INVALID_PLAYER_TEXT_DRAW;
    sgPlayers[playerid][sgPlayerTextDrawTitle] = INVALID_PLAYER_TEXT_DRAW;
    sgPlayers[playerid][sgPlayerTextDraw] = INVALID_PLAYER_TEXT_DRAW;
    for (new shell; shell < 3; ++shell)
    {
        sgPlayers[playerid][sgPlayerShellObject][shell] = SG_INVALID_OBJECT;
        sgPlayers[playerid][sgPlayerShellAtSlot][shell] = shell;
    }
    return 1;
}

static stock SG_DestroySessionObjects(playerid)
{
    for (new shell; shell < 3; ++shell)
    {
        new const STREAMER_TAG_OBJECT:objectid = sgPlayers[playerid][sgPlayerShellObject][shell];
        if (objectid != SG_INVALID_OBJECT)
        {
            StopDynamicObject(objectid);
            DestroyDynamicObject(objectid);
            sgPlayers[playerid][sgPlayerShellObject][shell] = SG_INVALID_OBJECT;
        }
    }

    if (sgPlayers[playerid][sgPlayerBallObject] != SG_INVALID_OBJECT)
    {
        DestroyDynamicObject(sgPlayers[playerid][sgPlayerBallObject]);
        sgPlayers[playerid][sgPlayerBallObject] = SG_INVALID_OBJECT;
    }
    if (sgPlayers[playerid][sgPlayerSelectorObject] != SG_INVALID_OBJECT)
    {
        DestroyDynamicObject(sgPlayers[playerid][sgPlayerSelectorObject]);
        sgPlayers[playerid][sgPlayerSelectorObject] = SG_INVALID_OBJECT;
    }
}

static stock SG_ToggleIdleShellsForPlayer(playerid, tableid, bool:show)
{
    if (!ShellGame_IsValidTable(tableid))
    {
        return 0;
    }
    for (new shell; shell < 3; ++shell)
    {
        Streamer_ToggleItem(
            playerid,
            STREAMER_TYPE_OBJECT,
            sgTables[tableid][sgTableIdleShell][shell],
            show
        );
    }
    return 1;
}

static stock bool:SG_CreateSessionObjects(playerid)
{
    new const tableid = sgPlayers[playerid][sgPlayerTable];
    new Float:x, Float:y, Float:z;

    for (new shell; shell < 3; ++shell)
    {
        SG_GetSlotPosition(tableid, shell, x, y, z);
        sgPlayers[playerid][sgPlayerShellObject][shell] = CreateDynamicObject(
            SHELLGAME_MODEL_SHELL,
            x,
            y,
            z,
            180.0,
            0.0,
            sgTables[tableid][sgTableAngle] - 90.0,
            sgTables[tableid][sgTableWorld],
            sgTables[tableid][sgTableInterior],
            playerid,
            sgTables[tableid][sgTableStreamDistance],
            sgTables[tableid][sgTableDrawDistance],
            SG_NO_AREA_FILTER,
            SHELLGAME_STREAMER_PRIORITY
        );
        if (sgPlayers[playerid][sgPlayerShellObject][shell] == SG_INVALID_OBJECT)
        {
            SG_DestroySessionObjects(playerid);
            return false;
        }
    }
    return true;
}

SG_INTERNAL_STOCK bool:SG_SynchroniseSessionObjects(
    playerid,
    bool:requireSelector,
    bool:requireBall
)
{
    new const tableid = sgPlayers[playerid][sgPlayerTable];
    if (!ShellGame_IsValidTable(tableid))
    {
        return false;
    }

    // Apply the visibility transition immediately for stationary players.
    Streamer_Update(playerid, STREAMER_TYPE_OBJECT);
    if (!Streamer_IsItemVisible(
        playerid,
        STREAMER_TYPE_OBJECT,
        sgTables[tableid][sgTableObject]
    ))
    {
        return false;
    }

    if (requireBall)
    {
        if (sgPlayers[playerid][sgPlayerBallObject] == SG_INVALID_OBJECT
            || !Streamer_IsItemVisible(
                playerid,
                STREAMER_TYPE_OBJECT,
                sgPlayers[playerid][sgPlayerBallObject]
            ))
        {
            return false;
        }
    }
    else if (sgPlayers[playerid][sgPlayerBallObject] != SG_INVALID_OBJECT)
    {
        // Hidden phases must never retain a ball entity.
        return false;
    }

    for (new shell; shell < 3; ++shell)
    {
        if (!Streamer_IsItemVisible(
            playerid,
            STREAMER_TYPE_OBJECT,
            sgPlayers[playerid][sgPlayerShellObject][shell]
        ) || Streamer_IsItemVisible(
            playerid,
            STREAMER_TYPE_OBJECT,
            sgTables[tableid][sgTableIdleShell][shell]
        ))
        {
            return false;
        }
    }
    if (requireSelector
        && (sgPlayers[playerid][sgPlayerSelectorObject] == SG_INVALID_OBJECT
            || !Streamer_IsItemVisible(
                playerid,
                STREAMER_TYPE_OBJECT,
                sgPlayers[playerid][sgPlayerSelectorObject]
            )))
    {
        return false;
    }
    if (!requireSelector
        && sgPlayers[playerid][sgPlayerSelectorObject] != SG_INVALID_OBJECT)
    {
        return false;
    }
    return true;
}

static stock SG_RestorePlayer(playerid)
{
    if (!sgPlayers[playerid][sgPlayerPresentationOwned])
    {
        return;
    }
    sgPlayers[playerid][sgPlayerPresentationOwned] = false;
    if (IsPlayerConnected(playerid))
    {
        TogglePlayerControllable(playerid, true);
        SetCameraBehindPlayer(playerid);
    }
}

static stock bool:SG_SetGameCamera(playerid)
{
    #if defined SHELLGAME_DISABLE_DEFAULT_PRESENTATION
        #pragma unused playerid
        return true;
    #else
        sgPlayers[playerid][sgPlayerPresentationOwned] = true;

        new const tableid = sgPlayers[playerid][sgPlayerTable];
        new Float:cameraX, Float:cameraY, Float:lookX, Float:lookY;
        SG_LocalToWorld(tableid, -0.7412, 0.0, cameraX, cameraY);
        SG_LocalToWorld(tableid, 0.2540, 0.0, lookX, lookY);
        new bool:success = SetPlayerCameraPos(
            playerid,
            cameraX,
            cameraY,
            sgTables[tableid][sgTableZ] + SG_SHELL_Z_OFFSET + 0.6339
        );
        if (!SetPlayerCameraLookAt(
            playerid,
            lookX,
            lookY,
            sgTables[tableid][sgTableZ] + SG_SHELL_Z_OFFSET - 0.2506,
            CAMERA_CUT
        ))
        {
            success = false;
        }
        if (!TogglePlayerControllable(playerid, false))
        {
            success = false;
        }
        if (!success)
        {
            SG_RestorePlayer(playerid);
        }
        return success;
    #endif
}

static stock SG_EndSession(playerid, E_SHELLGAME_END_REASON:reason, bool:refundStake)
{
    if (!SG_IsPlayerIndexValid(playerid))
    {
        return 0;
    }

    new const tableid = sgPlayers[playerid][sgPlayerTable];
    new const level = sgPlayers[playerid][sgPlayerLevel];
    new const bool:showExitAnimation =
        sgPlayers[playerid][sgPlayerState] != SHELLGAME_STATE_NONE
        && !sgPlayers[playerid][sgPlayerSuppressAnimations]
        && reason != SHELLGAME_END_DISCONNECT
        && reason != SHELLGAME_END_TABLE_DESTROYED
        && reason != SHELLGAME_END_SCRIPT_EXIT;
    new const bool:animatePlayer = showExitAnimation
        && sgPlayers[playerid][sgPlayerPresentationOwned];
    new bool:animateDealer;

    if (sgPlayers[playerid][sgPlayerTimer] != INVALID_TIMER)
    {
        KillTimer(sgPlayers[playerid][sgPlayerTimer]);
        sgPlayers[playerid][sgPlayerTimer] = INVALID_TIMER;
    }
    SG_StopShuffleAnimations(playerid, tableid);

    if (refundStake
        && sgPlayers[playerid][sgPlayerStakeLive]
        && tableid != INVALID_SHELLGAME_TABLE)
    {
        // Record the refund entitlement even if settlement is deferred.
        sgPlayers[playerid][sgPlayerTotalNet] = SG_SaturatingAdd(
            sgPlayers[playerid][sgPlayerTotalNet],
            sgPlayers[playerid][sgPlayerStake]
        );
        if (!SG_Refund(playerid, tableid, sgPlayers[playerid][sgPlayerStake]))
        {
            SG_RecordFailedCredit(
                playerid,
                tableid,
                SHELLGAME_TRANSACTION_REFUND,
                sgPlayers[playerid][sgPlayerStake]
            );
        }
        sgPlayers[playerid][sgPlayerStakeLive] = false;
    }

    SG_DestroySessionObjects(playerid);
    if (ShellGame_IsValidTable(tableid))
    {
        SG_ToggleIdleShellsForPlayer(playerid, tableid, true);
        if (IsPlayerConnected(playerid))
        {
            // Force idle scenery restoration for stationary players.
            Streamer_Update(playerid, STREAMER_TYPE_OBJECT);
        }
        if (sgTables[tableid][sgTableActivePlayers] > 0)
        {
            --sgTables[tableid][sgTableActivePlayers];
        }
        animateDealer = showExitAnimation
            && !sgTables[tableid][sgTableDestroying]
            && sgTables[tableid][sgTableActivePlayers] == 0;
    }
    SG_HideStatus(playerid);
    SG_RestorePlayer(playerid);
    SG_ApplyExitAnimations(playerid, tableid, animatePlayer, animateDealer);

    sgPlayers[playerid][sgPlayerState] = SHELLGAME_STATE_NONE;
    sgPlayers[playerid][sgPlayerTable] = INVALID_SHELLGAME_TABLE;
    sgPlayers[playerid][sgPlayerStake] = 0;
    sgPlayers[playerid][sgPlayerWinReturn] = 0;
    sgPlayers[playerid][sgPlayerQuoteValid] = false;
    sgPlayers[playerid][sgPlayerQuoteTable] = INVALID_SHELLGAME_TABLE;
    sgPlayers[playerid][sgPlayerReturn] = 0;
    sgPlayers[playerid][sgPlayerStakeLive] = false;
    sgPlayers[playerid][sgPlayerBallShell] = _:INVALID_SHELLGAME_SLOT;
    sgPlayers[playerid][sgPlayerSelectedSlot] = _:INVALID_SHELLGAME_SLOT;
    sgPlayers[playerid][sgPlayerLastLeftRight] = 0;
    sgPlayers[playerid][sgPlayerRevealClosing] = false;
    sgPlayers[playerid][sgPlayerSwapFake] = false;
    sgPlayers[playerid][sgPlayerSuppressAnimations] = false;
    ++sgPlayers[playerid][sgPlayerGeneration];

    if (tableid != INVALID_SHELLGAME_TABLE && funcidx("OnShellGameEnd") != -1)
    {
        new const bool:guardTable = ShellGame_IsValidTable(tableid);
        new bool:previousTableCallback;
        if (guardTable)
        {
            previousTableCallback = sgTables[tableid][sgTableInCallback];
            sgTables[tableid][sgTableInCallback] = true;
        }
        sgPlayers[playerid][sgPlayerInCallback] = true;
        CallLocalFunction(
            "OnShellGameEnd",
            "iiiii",
            playerid,
            tableid,
            _:reason,
            level,
            sgPlayers[playerid][sgPlayerTotalNet]
        );
        sgPlayers[playerid][sgPlayerInCallback] = false;
        if (guardTable)
        {
            sgTables[tableid][sgTableInCallback] = previousTableCallback;
        }
    }
    return 1;
}

// -------------------------------------------------------------------------
// Round flow and resolution
// -------------------------------------------------------------------------

SG_INTERNAL_STOCK SG_CalculateShuffleCount(tableid, level)
{
    new const base = sgTables[tableid][sgTableBaseShuffles];
    new const increase = sgTables[tableid][sgTableShufflesPerLevel];
    new count = base;

    if (level > 1 && increase > 0)
    {
        new const levelsAfterFirst = level - 1;
        if (levelsAfterFirst > (SG_INT_MAX - base) / increase)
        {
            count = SG_INT_MAX;
        }
        else
        {
            count = base + levelsAfterFirst * increase;
        }
    }

    new const tableCap = sgTables[tableid][sgTableMaxShuffles];
    if (tableCap > 0 && count > tableCap)
    {
        count = tableCap;
    }
    if (count > SHELLGAME_MAX_SHUFFLES)
    {
        count = SHELLGAME_MAX_SHUFFLES;
    }
    if (count < 1)
    {
        count = 1;
    }
    return count;
}

SG_INTERNAL_STOCK SG_CalculateSwapDuration(tableid, level)
{
    new Float:speed = 1.0;
    if (level > 1)
    {
        speed += float(level - 1) * sgTables[tableid][sgTableSpeedPerLevel];
    }
    if (speed < 0.05)
    {
        speed = 0.05;
    }

    new duration = floatround(float(sgTables[tableid][sgTableBaseSwapMs]) / speed);
    if (duration < sgTables[tableid][sgTableMinSwapMs])
    {
        duration = sgTables[tableid][sgTableMinSwapMs];
    }
    return duration;
}

SG_INTERNAL_STOCK bool:SG_ShouldFakeMovement(chance, roll)
{
    return chance >= 100
        || (chance > 0 && roll >= 0 && roll < chance);
}

SG_INTERNAL_STOCK SG_GenerateShuffle(playerid)
{
    new const tableid = sgPlayers[playerid][sgPlayerTable];
    new const count = sgPlayers[playerid][sgPlayerShuffleCount];
    new const fakeChance = sgTables[tableid][sgTableFakeChance];
    new previousPair = -1;
    for (new index; index < count; ++index)
    {
        new pair;
        if (previousPair == -1)
        {
            pair = random(3);
        }
        else
        {
            pair = (previousPair + 1 + random(2)) % 3;
        }
        new fakeRoll;
        if (fakeChance > 0 && fakeChance < 100)
        {
            fakeRoll = random(100);
        }
        new movement = pair;
        if (SG_ShouldFakeMovement(fakeChance, fakeRoll))
        {
            movement |= SG_MOVEMENT_FAKE_FLAG;
        }
        sgShuffleMovements[playerid][index] = movement;
        previousPair = pair;
    }
}

static stock SG_EmitChoiceLocked(
    playerid,
    E_SHELLGAME_SLOT:selectedSlot,
    now
)
{
    new responseMs = now - sgPlayers[playerid][sgPlayerChoiceTick];
    if (responseMs < 0)
    {
        // Treat a clock discontinuity as the maximum response time.
        responseMs = SG_INT_MAX;
    }
    sgPlayers[playerid][sgPlayerChoiceElapsed] = responseMs;

    if (funcidx("OnShellGameChoiceLocked") != -1)
    {
        sgPlayers[playerid][sgPlayerInCallback] = true;
        CallLocalFunction(
            "OnShellGameChoiceLocked",
            "iiiiii",
            playerid,
            sgPlayers[playerid][sgPlayerTable],
            sgPlayers[playerid][sgPlayerLevel],
            _:selectedSlot,
            responseMs,
            sgPlayers[playerid][sgPlayerChoiceMoves]
        );
        sgPlayers[playerid][sgPlayerInCallback] = false;
    }
    return 1;
}

SG_INTERNAL_STOCK bool:SG_ResetRoundObjects(playerid)
{
    if (!SG_HideBallObject(playerid))
    {
        return false;
    }

    for (new slot; slot < 3; ++slot)
    {
        sgPlayers[playerid][sgPlayerShellAtSlot][slot] = slot;
        if (!SG_SetShellPosition(playerid, slot, slot, false))
        {
            return false;
        }
    }
    sgPlayers[playerid][sgPlayerBallShell] = random(3);
    sgPlayers[playerid][sgPlayerSelectedSlot] = _:INVALID_SHELLGAME_SLOT;
    sgPlayers[playerid][sgPlayerCurrentSlot] = SG_SLOT_CENTRE;
    sgPlayers[playerid][sgPlayerReturn] = 0;
    sgPlayers[playerid][sgPlayerWon] = false;
    sgPlayers[playerid][sgPlayerSwapActive] = false;
    sgPlayers[playerid][sgPlayerSwapFake] = false;
    sgPlayers[playerid][sgPlayerRevealClosing] = false;
    sgPlayers[playerid][sgPlayerShuffleIndex] = 0;
    sgPlayers[playerid][sgPlayerLastLeftRight] = 0;
    sgPlayers[playerid][sgPlayerChoiceElapsed] = 0;
    sgPlayers[playerid][sgPlayerChoiceMoves] = 0;
    return SG_HideSelector(playerid);
}

static stock bool:SG_BeginPreview(playerid)
{
    new const tableid = sgPlayers[playerid][sgPlayerTable];
    if (!SG_ResetRoundObjects(playerid))
    {
        return false;
    }
    sgPlayers[playerid][sgPlayerShuffleCount] = SG_CalculateShuffleCount(
        tableid,
        sgPlayers[playerid][sgPlayerLevel]
    );
    sgPlayers[playerid][sgPlayerSwapDuration] = SG_CalculateSwapDuration(
        tableid,
        sgPlayers[playerid][sgPlayerLevel]
    );
    SG_GenerateShuffle(playerid);

    new const ballSlot = SG_FindShellSlot(playerid, sgPlayers[playerid][sgPlayerBallShell]);
    if (!SG_CreateBallObject(playerid)
        || !SG_SynchroniseSessionObjects(playerid, false, true))
    {
        return false;
    }
    if (!SG_MoveShellToPose(
        playerid,
        sgPlayers[playerid][sgPlayerBallShell],
        ballSlot,
        true,
        SG_GetShellMoveDuration(tableid, sgTables[tableid][sgTablePreviewMs])
    ))
    {
        return false;
    }

    sgPlayers[playerid][sgPlayerState] = SHELLGAME_STATE_PREVIEW;
    sgPlayers[playerid][sgPlayerPhaseTick] = GetTickCount();
    SG_ShowRoundHeader(playerid, "~g~WATCH THE BALL");

    if (funcidx("OnShellGameRoundStart") != -1)
    {
        sgPlayers[playerid][sgPlayerInCallback] = true;
        CallLocalFunction(
            "OnShellGameRoundStart",
            "iiii",
            playerid,
            tableid,
            sgPlayers[playerid][sgPlayerLevel],
            sgPlayers[playerid][sgPlayerStake]
        );
        sgPlayers[playerid][sgPlayerInCallback] = false;
    }
    return true;
}

static stock bool:SG_ChargeRound(playerid, bool:useQuotedValues = false)
{
    new const tableid = sgPlayers[playerid][sgPlayerTable];
    new const level = sgPlayers[playerid][sgPlayerLevel];
    new stake;
    new winReturn;
    if (useQuotedValues)
    {
        stake = sgPlayers[playerid][sgPlayerStake];
        winReturn = sgPlayers[playerid][sgPlayerWinReturn];
    }
    else
    {
        stake = SG_GetStake(playerid, tableid, level);
        winReturn = SG_CalculateReturn(tableid, stake);
    }

    if (!SG_CanPay(playerid, tableid, stake))
    {
        new message[128];
        format(
            message,
            sizeof message,
            "You need %s%d to play shell game level %d.",
            SHELLGAME_CURRENCY_PREFIX,
            stake,
            level
        );
        SG_Notify(playerid, SHELLGAME_COLOUR_ERROR, message);
        return false;
    }
    if (!SG_Pay(playerid, tableid, stake))
    {
        SG_Notify(playerid, SHELLGAME_COLOUR_ERROR, "The shell game payment could not be completed.");
        return false;
    }

    sgPlayers[playerid][sgPlayerStake] = stake;
    sgPlayers[playerid][sgPlayerWinReturn] = winReturn;
    sgPlayers[playerid][sgPlayerStakeLive] = true;
    sgPlayers[playerid][sgPlayerTotalNet] = SG_SaturatingAdd(
        sgPlayers[playerid][sgPlayerTotalNet],
        -stake
    );
    return true;
}

SG_INTERNAL_STOCK SG_BeginSwap(playerid)
{
    new const index = sgPlayers[playerid][sgPlayerShuffleIndex];
    if (index >= sgPlayers[playerid][sgPlayerShuffleCount])
    {
        if (!SG_IsPermutationValid(playerid))
        {
            SG_Notify(playerid, SHELLGAME_COLOUR_ERROR, "Shell game round voided: invalid shell state.");
            SG_EmitResult(playerid, SHELLGAME_RESULT_VOID);
            SG_EndSession(playerid, SHELLGAME_END_INTERNAL_ERROR, true);
            return 0;
        }

        new const tableid = sgPlayers[playerid][sgPlayerTable];
        sgPlayers[playerid][sgPlayerState] = SHELLGAME_STATE_SELECTING;
        sgPlayers[playerid][sgPlayerSwapFake] = false;
        SG_StopShuffleAnimations(playerid, tableid);
        sgPlayers[playerid][sgPlayerCurrentSlot] = SG_SLOT_CENTRE;
        sgPlayers[playerid][sgPlayerChoiceTick] = GetTickCount();
        sgPlayers[playerid][sgPlayerChoiceElapsed] = 0;
        sgPlayers[playerid][sgPlayerChoiceMoves] = 0;
        sgPlayers[playerid][sgPlayerLastLeftRight] = 0;
        if (!SG_UpdateSelector(playerid))
        {
            SG_Notify(playerid, SHELLGAME_COLOUR_ERROR, "The shell game selector could not be shown.");
            SG_EmitResult(playerid, SHELLGAME_RESULT_VOID);
            SG_EndSession(playerid, SHELLGAME_END_INTERNAL_ERROR, true);
            return 0;
        }
        #if defined SHELLGAME_DISABLE_DEFAULT_CONTROLS
            SG_ShowRoundHeader(playerid, "~g~CHOOSE:  LEFT / CENTRE / RIGHT");
        #else
            SG_ShowRoundHeader(playerid, "~g~CHOOSE:  LEFT / CENTRE / RIGHT~n~~w~Press ENTER to confirm");
        #endif

        if (funcidx("OnShellGameShuffleComplete") != -1)
        {
            sgPlayers[playerid][sgPlayerInCallback] = true;
            CallLocalFunction(
                "OnShellGameShuffleComplete",
                "iii",
                playerid,
                tableid,
                sgPlayers[playerid][sgPlayerLevel]
            );
            sgPlayers[playerid][sgPlayerInCallback] = false;
        }
        return 1;
    }

    new const movement = sgShuffleMovements[playerid][index];
    new const pair = movement & SG_MOVEMENT_PAIR_MASK;
    if (pair < 0 || pair > 2)
    {
        SG_Notify(playerid, SHELLGAME_COLOUR_ERROR, "Shell game round voided: invalid shuffle movement.");
        SG_EmitResult(playerid, SHELLGAME_RESULT_VOID);
        SG_EndSession(playerid, SHELLGAME_END_INTERNAL_ERROR, true);
        return 0;
    }
    sgPlayers[playerid][sgPlayerSwapFake] =
        (movement & SG_MOVEMENT_FAKE_FLAG) != 0;
    SG_GetPairSlots(
        pair,
        sgPlayers[playerid][sgPlayerSwapSlotA],
        sgPlayers[playerid][sgPlayerSwapSlotB]
    );
    sgPlayers[playerid][sgPlayerSwapShellA] = sgPlayers[playerid][sgPlayerShellAtSlot][sgPlayers[playerid][sgPlayerSwapSlotA]];
    sgPlayers[playerid][sgPlayerSwapShellB] = sgPlayers[playerid][sgPlayerShellAtSlot][sgPlayers[playerid][sgPlayerSwapSlotB]];
    sgPlayers[playerid][sgPlayerSwapTick] = GetTickCount();
    sgPlayers[playerid][sgPlayerSwapActive] = true;
    return 1;
}

SG_INTERNAL_STOCK SG_UpdateSwap(playerid, now)
{
    new const tableid = sgPlayers[playerid][sgPlayerTable];
    new const slotA = sgPlayers[playerid][sgPlayerSwapSlotA];
    new const slotB = sgPlayers[playerid][sgPlayerSwapSlotB];
    new const shellA = sgPlayers[playerid][sgPlayerSwapShellA];
    new const shellB = sgPlayers[playerid][sgPlayerSwapShellB];
    new const duration = sgPlayers[playerid][sgPlayerSwapDuration];
    new elapsed = now - sgPlayers[playerid][sgPlayerSwapTick];

    if (elapsed < 0)
    {
        elapsed = duration;
    }
    if (elapsed >= duration)
    {
        new Float:x, Float:y, Float:z;
        new const bool:fake = sgPlayers[playerid][sgPlayerSwapFake];
        SG_GetSlotPosition(tableid, fake ? slotA : slotB, x, y, z);
        new positioned = SetDynamicObjectPos(
            sgPlayers[playerid][sgPlayerShellObject][shellA],
            x,
            y,
            z
        );
        SG_GetSlotPosition(tableid, fake ? slotB : slotA, x, y, z);
        if (!SetDynamicObjectPos(
            sgPlayers[playerid][sgPlayerShellObject][shellB],
            x,
            y,
            z
        ))
        {
            positioned = false;
        }
        if (!positioned)
        {
            SG_Notify(playerid, SHELLGAME_COLOUR_ERROR, "Shell game round voided: shuffle movement failed.");
            SG_EmitResult(playerid, SHELLGAME_RESULT_VOID);
            SG_EndSession(playerid, SHELLGAME_END_INTERNAL_ERROR, true);
            return 0;
        }

        if (!fake)
        {
            sgPlayers[playerid][sgPlayerShellAtSlot][slotA] = shellB;
            sgPlayers[playerid][sgPlayerShellAtSlot][slotB] = shellA;
        }

        ++sgPlayers[playerid][sgPlayerShuffleIndex];
        sgPlayers[playerid][sgPlayerSwapActive] = false;
        sgPlayers[playerid][sgPlayerSwapFake] = false;
        sgPlayers[playerid][sgPlayerSwapPauseTick] = now;
        return 1;
    }

    new const Float:progress = float(elapsed) / float(duration);
    new Float:pathProgress = progress;
    if (sgPlayers[playerid][sgPlayerSwapFake] && pathProgress > 0.5)
    {
        pathProgress = 1.0 - pathProgress;
    }
    new Float:startAX, Float:startAY, Float:startAZ;
    new Float:startBX, Float:startBY, Float:startBZ;
    SG_GetSlotPosition(tableid, slotA, startAX, startAY, startAZ);
    SG_GetSlotPosition(tableid, slotB, startBX, startBY, startBZ);

    new const Float:deltaX = startBX - startAX;
    new const Float:deltaY = startBY - startAY;
    new const Float:length = floatsqroot(deltaX * deltaX + deltaY * deltaY);
    new Float:perpX = 0.0;
    new Float:perpY = 0.0;
    if (length > 0.0001)
    {
        perpX = -deltaY / length;
        perpY = deltaX / length;
    }
    new const Float:curve = floatsin(pathProgress * 180.0, degrees) * SG_SHUFFLE_ARC;

    new const Float:posAX = startAX + deltaX * pathProgress + perpX * curve;
    new const Float:posAY = startAY + deltaY * pathProgress + perpY * curve;
    new const Float:posBX = startBX - deltaX * pathProgress - perpX * curve;
    new const Float:posBY = startBY - deltaY * pathProgress - perpY * curve;

    if (!SetDynamicObjectPos(
        sgPlayers[playerid][sgPlayerShellObject][shellA],
        posAX,
        posAY,
        startAZ
    ) || !SetDynamicObjectPos(
        sgPlayers[playerid][sgPlayerShellObject][shellB],
        posBX,
        posBY,
        startBZ
    ))
    {
        SG_Notify(playerid, SHELLGAME_COLOUR_ERROR, "Shell game round voided: shuffle movement failed.");
        SG_EmitResult(playerid, SHELLGAME_RESULT_VOID);
        SG_EndSession(playerid, SHELLGAME_END_INTERNAL_ERROR, true);
        return 0;
    }
    return 1;
}

static stock bool:SG_RaiseAllShells(playerid, durationMs)
{
    return SG_MoveAllShellsToPose(playerid, true, durationMs);
}

SG_INTERNAL_STOCK bool:SG_CreateAndSynchroniseRevealBall(playerid)
{
    return SG_CreateBallObject(playerid)
        && SG_SynchroniseSessionObjects(playerid, false, true);
}

static stock SG_FinishLockedRevealFailure(playerid)
{
    // Presentation failure cannot change an immutable result.
    SG_ResolveRound(playerid, true);
}

static stock SG_EmitResult(playerid, E_SHELLGAME_RESULT:result)
{
    new const tableid = sgPlayers[playerid][sgPlayerTable];
    new ballSlot = _:INVALID_SHELLGAME_SLOT;
    if (0 <= sgPlayers[playerid][sgPlayerBallShell] <= 2)
    {
        ballSlot = SG_FindShellSlot(
            playerid,
            sgPlayers[playerid][sgPlayerBallShell]
        );
    }
    if (funcidx("OnShellGameResult") != -1)
    {
        sgPlayers[playerid][sgPlayerInCallback] = true;
        CallLocalFunction(
            "OnShellGameResult",
            "iiiiiiii",
            playerid,
            tableid,
            sgPlayers[playerid][sgPlayerLevel],
            sgPlayers[playerid][sgPlayerSelectedSlot],
            ballSlot,
            _:result,
            sgPlayers[playerid][sgPlayerStake],
            sgPlayers[playerid][sgPlayerReturn]
        );
        sgPlayers[playerid][sgPlayerInCallback] = false;
    }
}

SG_INTERNAL_STOCK SG_ResolveRound(playerid, bool:prepareNextRound)
{
    new const tableid = sgPlayers[playerid][sgPlayerTable];
    if (!ShellGame_IsValidTable(tableid) || !SG_IsPermutationValid(playerid))
    {
        SG_EmitResult(playerid, SHELLGAME_RESULT_VOID);
        SG_EndSession(playerid, SHELLGAME_END_INTERNAL_ERROR, true);
        return 0;
    }

    if (!sgPlayers[playerid][sgPlayerWon])
    {
        SG_PlayInterfaceSound(playerid, SHELLGAME_SOUND_LOSS);
        sgPlayers[playerid][sgPlayerStakeLive] = false;
        sgPlayers[playerid][sgPlayerReturn] = 0;
        SG_EmitResult(
            playerid,
            sgPlayers[playerid][sgPlayerSelectedSlot] == _:INVALID_SHELLGAME_SLOT
                ? SHELLGAME_RESULT_TIMEOUT
                : SHELLGAME_RESULT_LOSS
        );
        SG_Notify(playerid, SHELLGAME_COLOUR_ERROR, "Wrong shell. Your run has ended.");
        SG_EndSession(
            playerid,
            sgPlayers[playerid][sgPlayerSelectedSlot] == _:INVALID_SHELLGAME_SLOT
                ? SHELLGAME_END_TIMEOUT
                : SHELLGAME_END_LOST,
            false
        );
        return 1;
    }

    new const returnAmount = sgPlayers[playerid][sgPlayerWinReturn];
    SG_PlayInterfaceSound(playerid, SHELLGAME_SOUND_WIN);
    sgPlayers[playerid][sgPlayerReturn] = returnAmount;
    // Record the payout entitlement even if settlement is deferred.
    sgPlayers[playerid][sgPlayerTotalNet] = SG_SaturatingAdd(
        sgPlayers[playerid][sgPlayerTotalNet],
        returnAmount
    );
    if (!SG_Payout(playerid, tableid, returnAmount))
    {
        sgPlayers[playerid][sgPlayerStakeLive] = false;
        new const bool:pendingSettlement = SG_RecordFailedCredit(
            playerid,
            tableid,
            SHELLGAME_TRANSACTION_PAYOUT,
            returnAmount
        );
        SG_EmitResult(playerid, SHELLGAME_RESULT_WIN);
        SG_Notify(
            playerid,
            pendingSettlement ? SHELLGAME_COLOUR_ERROR : SHELLGAME_COLOUR_INFO,
            pendingSettlement
                ? "You won, but the payout needs manual settlement."
                : "You won. The economy adapter recorded your payout for settlement."
        );
        SG_EndSession(playerid, SHELLGAME_END_INTERNAL_ERROR, false);
        return 0;
    }

    sgPlayers[playerid][sgPlayerStakeLive] = false;
    SG_EmitResult(playerid, SHELLGAME_RESULT_WIN);

    new message[144];
    format(
        message,
        sizeof message,
        "Correct! You received %s%d.",
        SHELLGAME_CURRENCY_PREFIX,
        returnAmount
    );
    SG_Notify(playerid, SHELLGAME_COLOUR_SUCCESS, message);

    if (!prepareNextRound)
    {
        // External-interruption callers perform terminal cleanup.
        return 1;
    }

    new const maxLevel = sgTables[tableid][sgTableMaxLevel];
    if ((maxLevel > 0 && sgPlayers[playerid][sgPlayerLevel] >= maxLevel)
        || sgPlayers[playerid][sgPlayerLevel] >= SG_INT_MAX)
    {
        SG_EndSession(playerid, SHELLGAME_END_COMPLETED, false);
        return 1;
    }

    ++sgPlayers[playerid][sgPlayerLevel];
    if (funcidx("OnShellGameLevelUp") != -1)
    {
        sgPlayers[playerid][sgPlayerInCallback] = true;
        CallLocalFunction(
            "OnShellGameLevelUp",
            "iii",
            playerid,
            tableid,
            sgPlayers[playerid][sgPlayerLevel]
        );
        sgPlayers[playerid][sgPlayerInCallback] = false;
    }

    new const nextStake = SG_GetStake(
        playerid,
        tableid,
        sgPlayers[playerid][sgPlayerLevel]
    );
    new const nextReturn = SG_CalculateReturn(tableid, nextStake);
    sgPlayers[playerid][sgPlayerStake] = nextStake;
    sgPlayers[playerid][sgPlayerWinReturn] = nextReturn;
    sgPlayers[playerid][sgPlayerQuoteValid] = true;
    sgPlayers[playerid][sgPlayerQuoteTable] = tableid;
    sgPlayers[playerid][sgPlayerState] = SHELLGAME_STATE_BETWEEN_ROUNDS;
    sgPlayers[playerid][sgPlayerPhaseTick] = GetTickCount();
    #if defined SHELLGAME_DISABLE_DEFAULT_CONTROLS
        format(
            message,
            sizeof message,
            "~g~LEVEL COMPLETE~w~~n~Level %d: %s%d -> %s%d",
            sgPlayers[playerid][sgPlayerLevel],
            SHELLGAME_CURRENCY_PREFIX,
            nextStake,
            SHELLGAME_CURRENCY_PREFIX,
            nextReturn
        );
    #else
        format(
            message,
            sizeof message,
            "~g~LEVEL COMPLETE~w~~n~Level %d: %s%d -> %s%d~n~ENTER: continue  -  SPACE: stop",
            sgPlayers[playerid][sgPlayerLevel],
            SHELLGAME_CURRENCY_PREFIX,
            nextStake,
            SHELLGAME_CURRENCY_PREFIX,
            nextReturn
        );
    #endif
    SG_ShowStatus(playerid, message);
    return 1;
}

// -------------------------------------------------------------------------
// Public player API
// -------------------------------------------------------------------------

stock E_SHELLGAME_STATE:ShellGame_GetPlayerState(playerid)
{
    if (!SG_IsPlayerIndexValid(playerid))
    {
        return SHELLGAME_STATE_NONE;
    }
    return sgPlayers[playerid][sgPlayerState];
}

stock ShellGame_GetPlayerTable(playerid)
{
    if (!SG_IsPlayerIndexValid(playerid))
    {
        return INVALID_SHELLGAME_TABLE;
    }
    return sgPlayers[playerid][sgPlayerTable];
}

stock ShellGame_GetPlayerNearbyTable(playerid)
{
    if (!SG_IsPlayerIndexValid(playerid))
    {
        return INVALID_SHELLGAME_TABLE;
    }
    return sgPlayers[playerid][sgPlayerNearbyTable];
}

stock ShellGame_GetPlayerLevel(playerid)
{
    return SG_IsPlayerIndexValid(playerid) ? sgPlayers[playerid][sgPlayerLevel] : 0;
}

stock ShellGame_GetPlayerStake(playerid)
{
    return SG_IsPlayerIndexValid(playerid) ? sgPlayers[playerid][sgPlayerStake] : 0;
}

stock ShellGame_GetPlayerPotentialReturn(playerid)
{
    return SG_IsPlayerIndexValid(playerid) ? sgPlayers[playerid][sgPlayerWinReturn] : 0;
}

stock ShellGame_GetPlayerNet(playerid)
{
    return SG_IsPlayerIndexValid(playerid) ? sgPlayers[playerid][sgPlayerTotalNet] : 0;
}

stock ShellGame_GetPlayerChoiceResponse(playerid)
{
    return SG_IsPlayerIndexValid(playerid)
        ? sgPlayers[playerid][sgPlayerChoiceElapsed]
        : 0;
}

stock ShellGame_GetPlayerSelectorMoves(playerid)
{
    return SG_IsPlayerIndexValid(playerid)
        ? sgPlayers[playerid][sgPlayerChoiceMoves]
        : 0;
}

stock bool:ShellGame_HasPendingTransaction(playerid)
{
    return SG_IsPlayerIndexValid(playerid)
        && sgPlayers[playerid][sgPlayerPendingAmount] > 0;
}

stock ShellGame_GetPendingTransactionAmount(playerid)
{
    return SG_IsPlayerIndexValid(playerid)
        ? sgPlayers[playerid][sgPlayerPendingAmount]
        : 0;
}

stock ShellGame_GetPendingTransactionTable(playerid)
{
    return SG_IsPlayerIndexValid(playerid)
        ? sgPlayers[playerid][sgPlayerPendingTable]
        : INVALID_SHELLGAME_TABLE;
}

stock E_SHELLGAME_TRANSACTION:ShellGame_GetPendingTransactionType(playerid)
{
    return SG_IsPlayerIndexValid(playerid)
        ? sgPlayers[playerid][sgPlayerPendingTransaction]
        : SHELLGAME_TRANSACTION_REFUND;
}

stock bool:ShellGame_AcknowledgePendingTransaction(playerid)
{
    if (!ShellGame_HasPendingTransaction(playerid))
    {
        return false;
    }
    sgPlayers[playerid][sgPlayerPendingTable] = INVALID_SHELLGAME_TABLE;
    sgPlayers[playerid][sgPlayerPendingAmount] = 0;
    return true;
}

static stock bool:SG_IsPlayerInTableDimension(playerid, tableid)
{
    return (sgTables[tableid][sgTableWorld] == -1
            || GetPlayerVirtualWorld(playerid) == sgTables[tableid][sgTableWorld])
        && (sgTables[tableid][sgTableInterior] == -1
            || GetPlayerInterior(playerid) == sgTables[tableid][sgTableInterior]);
}

static stock bool:SG_IsPlayerWithinTableStreamDistance(playerid, tableid)
{
    return IsPlayerInRangeOfPoint(
        playerid,
        sgTables[tableid][sgTableStreamDistance],
        sgTables[tableid][sgTableX],
        sgTables[tableid][sgTableY],
        sgTables[tableid][sgTableZ]
    );
}

stock bool:ShellGame_IsPlayerAtTable(playerid, tableid)
{
    if (!IsPlayerConnected(playerid) || !ShellGame_IsValidTable(tableid))
    {
        return false;
    }
    if (!SG_IsPlayerInTableDimension(playerid, tableid))
    {
        return false;
    }
    // Streamer's cached area state may lag. Use the live position.
    return IsPlayerInRangeOfPoint(
        playerid,
        sgTables[tableid][sgTableRadius],
        sgTables[tableid][sgTableX],
        sgTables[tableid][sgTableY],
        sgTables[tableid][sgTableZ]
    );
}

static stock bool:SG_IsActiveEnvironmentValid(playerid, tableid)
{
    return IsPlayerConnected(playerid)
        && !IsPlayerNPC(playerid)
        && IsPlayerSpawned(playerid)
        && GetPlayerState(playerid) == PLAYER_STATE_ONFOOT
        && SG_IsPlayerInTableDimension(playerid, tableid)
        && SG_IsPlayerWithinTableStreamDistance(playerid, tableid)
        && (!sgPlayers[playerid][sgPlayerRequireProximity]
            || ShellGame_IsPlayerAtTable(playerid, tableid));
}

static stock bool:SG_StartInternal(
    playerid,
    tableid,
    bool:requireProximity,
    requestedLevel
)
{
    if (!SG_IsPlayerEligible(playerid)
        || !ShellGame_IsValidTable(tableid)
        || sgTables[tableid][sgTableDestroying]
        || sgPlayers[playerid][sgPlayerState] != SHELLGAME_STATE_NONE
        || sgPlayers[playerid][sgPlayerInCallback]
        || ShellGame_HasPendingTransaction(playerid))
    {
        return false;
    }
    if (!SG_IsEconomyAdapterValid())
    {
        SG_Notify(playerid, SHELLGAME_COLOUR_ERROR, "Shell game economy callbacks must provide pay, payout, and refund together.");
        return false;
    }
    if (!SG_IsPlayerInTableDimension(playerid, tableid)
        || !SG_IsPlayerWithinTableStreamDistance(playerid, tableid)
        || (requireProximity && !ShellGame_IsPlayerAtTable(playerid, tableid))
    )
    {
        return false;
    }
    if (requestedLevel < 0
        || (requestedLevel > 0
            && (requestedLevel < sgTables[tableid][sgTableStartLevel]
                || (sgTables[tableid][sgTableMaxLevel] > 0
                    && requestedLevel > sgTables[tableid][sgTableMaxLevel]))))
    {
        return false;
    }

    new const capacity = sgTables[tableid][sgTableCapacity];
    if (capacity > 0 && sgTables[tableid][sgTableActivePlayers] >= capacity)
    {
        SG_Notify(playerid, SHELLGAME_COLOUR_ERROR, "This shell game table is at capacity.");
        return false;
    }

    new const bool:useRequestedLevel = requestedLevel > 0;
    new const bool:hasQuote = !useRequestedLevel
        && sgPlayers[playerid][sgPlayerQuoteValid]
        && sgPlayers[playerid][sgPlayerQuoteTable] == tableid;

    // Reserve capacity before re-entrant stake or economy callbacks.
    sgPlayers[playerid][sgPlayerTable] = tableid;
    sgPlayers[playerid][sgPlayerTotalNet] = 0;
    sgPlayers[playerid][sgPlayerStakeLive] = false;
    sgPlayers[playerid][sgPlayerRequireProximity] = requireProximity;
    ++sgPlayers[playerid][sgPlayerGeneration];
    ++sgTables[tableid][sgTableActivePlayers];

    if (useRequestedLevel || !hasQuote)
    {
        if (useRequestedLevel)
        {
            // Forced-level starts ignore and invalidate cached quotes.
            sgPlayers[playerid][sgPlayerQuoteValid] = false;
            sgPlayers[playerid][sgPlayerQuoteTable] = INVALID_SHELLGAME_TABLE;
        }
        sgPlayers[playerid][sgPlayerLevel] = useRequestedLevel
            ? requestedLevel
            : sgTables[tableid][sgTableStartLevel];
        sgPlayers[playerid][sgPlayerStake] = SG_GetStake(
            playerid,
            tableid,
            sgPlayers[playerid][sgPlayerLevel]
        );
        sgPlayers[playerid][sgPlayerWinReturn] = SG_CalculateReturn(
            tableid,
            sgPlayers[playerid][sgPlayerStake]
        );
    }

    if (!SG_ChargeRound(playerid, true))
    {
        if (sgTables[tableid][sgTableActivePlayers] > 0)
        {
            --sgTables[tableid][sgTableActivePlayers];
        }
        sgPlayers[playerid][sgPlayerTable] = INVALID_SHELLGAME_TABLE;
        if (useRequestedLevel)
        {
            SG_InvalidateQuote(playerid);
        }
        return false;
    }
    sgPlayers[playerid][sgPlayerQuoteValid] = false;
    sgPlayers[playerid][sgPlayerQuoteTable] = INVALID_SHELLGAME_TABLE;
    sgPlayers[playerid][sgPlayerBallShell] = _:INVALID_SHELLGAME_SLOT;

    // Economy callbacks may have moved or changed the player.
    if (!SG_IsPlayerEligible(playerid)
        || !SG_IsActiveEnvironmentValid(playerid, tableid))
    {
        SG_Notify(playerid, SHELLGAME_COLOUR_ERROR, "You can no longer start this shell game round.");
        SG_EmitResult(playerid, SHELLGAME_RESULT_VOID);
        SG_EndSession(playerid, SHELLGAME_END_INTERNAL_ERROR, true);
        return false;
    }

    if (!SG_CreateSessionObjects(playerid))
    {
        SG_Notify(playerid, SHELLGAME_COLOUR_ERROR, "The shell game could not create its private objects.");
        SG_EmitResult(playerid, SHELLGAME_RESULT_VOID);
        SG_EndSession(playerid, SHELLGAME_END_INTERNAL_ERROR, true);
        return false;
    }

    if (!SG_ToggleIdleShellsForPlayer(playerid, tableid, false)
        || !SG_SynchroniseSessionObjects(playerid, false, false))
    {
        SG_Notify(playerid, SHELLGAME_COLOUR_ERROR, "The shell game objects could not be shown to you.");
        SG_EmitResult(playerid, SHELLGAME_RESULT_VOID);
        SG_EndSession(playerid, SHELLGAME_END_INTERNAL_ERROR, true);
        return false;
    }
    if (!SG_SetGameCamera(playerid))
    {
        SG_Notify(playerid, SHELLGAME_COLOUR_ERROR, "The shell game camera could not be started.");
        SG_EmitResult(playerid, SHELLGAME_RESULT_VOID);
        SG_EndSession(playerid, SHELLGAME_END_INTERNAL_ERROR, true);
        return false;
    }
    if (!SG_BeginPreview(playerid))
    {
        SG_Notify(playerid, SHELLGAME_COLOUR_ERROR, "The shell game ball preview could not be shown.");
        SG_EmitResult(playerid, SHELLGAME_RESULT_VOID);
        SG_EndSession(playerid, SHELLGAME_END_INTERNAL_ERROR, true);
        return false;
    }

    sgPlayers[playerid][sgPlayerTimer] = SetTimerEx(
        "SG_InternalTick",
        SHELLGAME_TICK_MS,
        true,
        "ii",
        playerid,
        sgPlayers[playerid][sgPlayerGeneration]
    );
    if (sgPlayers[playerid][sgPlayerTimer] == INVALID_TIMER)
    {
        SG_EmitResult(playerid, SHELLGAME_RESULT_VOID);
        SG_EndSession(playerid, SHELLGAME_END_INTERNAL_ERROR, true);
        return false;
    }
    return true;
}

stock bool:ShellGame_Start(playerid, tableid, bool:requireProximity = true)
{
    return SG_StartInternal(playerid, tableid, requireProximity, 0);
}

stock bool:ShellGame_StartAtLevel(
    playerid,
    tableid,
    level,
    bool:requireProximity = true
)
{
    if (level < 1)
    {
        return false;
    }
    return SG_StartInternal(playerid, tableid, requireProximity, level);
}

stock bool:ShellGame_Select(playerid, E_SHELLGAME_SLOT:slot)
{
    if (!SG_IsPlayerIndexValid(playerid)
        || sgPlayers[playerid][sgPlayerState] != SHELLGAME_STATE_SELECTING
        || sgPlayers[playerid][sgPlayerInCallback]
        || slot < SHELLGAME_SLOT_LEFT
        || slot > SHELLGAME_SLOT_RIGHT
        || !SG_IsPermutationValid(playerid))
    {
        return false;
    }
    new const tableid = sgPlayers[playerid][sgPlayerTable];
    if (!ShellGame_IsValidTable(tableid) || sgTables[tableid][sgTableDestroying])
    {
        return false;
    }

    new const now = GetTickCount();
    if (SG_HasElapsed(
        now,
        sgPlayers[playerid][sgPlayerChoiceTick],
        sgTables[tableid][sgTableChoiceMs]
    ))
    {
        return false;
    }
    sgPlayers[playerid][sgPlayerSelectedSlot] = _:slot;
    sgPlayers[playerid][sgPlayerCurrentSlot] = _:slot;

    new const ballSlot = SG_FindShellSlot(playerid, sgPlayers[playerid][sgPlayerBallShell]);
    sgPlayers[playerid][sgPlayerWon] = (ballSlot == _:slot);

    sgPlayers[playerid][sgPlayerState] = SHELLGAME_STATE_REVEAL_SELECTED;
    sgPlayers[playerid][sgPlayerRevealClosing] = false;
    sgPlayers[playerid][sgPlayerPhaseTick] = now;
    SG_EmitChoiceLocked(playerid, slot, now);
    SG_PlayInterfaceSound(playerid, SHELLGAME_SOUND_SELECTION_CONFIRM);
    if (!SG_HideSelector(playerid))
    {
        printf(
            "[shellgame] WARNING: player %d level %d locked reveal could not remove the selector.",
            playerid,
            sgPlayers[playerid][sgPlayerLevel]
        );
        SG_Notify(playerid, SHELLGAME_COLOUR_ERROR, "The locked result could not be displayed; it will still be settled.");
        SG_FinishLockedRevealFailure(playerid);
        return true;
    }
    if (!SG_CreateAndSynchroniseRevealBall(playerid))
    {
        printf(
            "[shellgame] WARNING: player %d level %d locked reveal ball failed creation or visibility synchronisation.",
            playerid,
            sgPlayers[playerid][sgPlayerLevel]
        );
        SG_Notify(playerid, SHELLGAME_COLOUR_ERROR, "The locked result could not be displayed; it will still be settled.");
        SG_FinishLockedRevealFailure(playerid);
        return true;
    }

    new const shell = sgPlayers[playerid][sgPlayerShellAtSlot][_:slot];
    if (!SG_MoveShellToPose(
        playerid,
        shell,
        _:slot,
        true,
        SG_GetShellMoveDuration(tableid, sgTables[tableid][sgTableRevealMs])
    ))
    {
        printf(
            "[shellgame] WARNING: player %d level %d locked reveal could not animate the selected shell.",
            playerid,
            sgPlayers[playerid][sgPlayerLevel]
        );
        SG_Notify(playerid, SHELLGAME_COLOUR_ERROR, "The locked result could not be animated; it will still be settled.");
        SG_FinishLockedRevealFailure(playerid);
        return true;
    }
    sgPlayers[playerid][sgPlayerPhaseTick] = GetTickCount();
    SG_UpdateBallPosition(playerid);
    SG_ShowRoundHeader(playerid, "~y~LOCKED IN~w~~n~Revealing your choice...");
    return true;
}

stock bool:ShellGame_Continue(playerid)
{
    if (!SG_IsPlayerIndexValid(playerid)
        || sgPlayers[playerid][sgPlayerState] != SHELLGAME_STATE_BETWEEN_ROUNDS
        || sgPlayers[playerid][sgPlayerInCallback])
    {
        return false;
    }

    new const tableid = sgPlayers[playerid][sgPlayerTable];
    if (!ShellGame_IsValidTable(tableid) || sgTables[tableid][sgTableDestroying])
    {
        return false;
    }

    if (!SG_IsActiveEnvironmentValid(playerid, tableid))
    {
        SG_EndSession(playerid, SHELLGAME_END_STOPPED, false);
        return false;
    }

    if (!sgPlayers[playerid][sgPlayerQuoteValid]
        || sgPlayers[playerid][sgPlayerQuoteTable] != sgPlayers[playerid][sgPlayerTable]
        || !SG_ChargeRound(playerid, true))
    {
        SG_EndSession(playerid, SHELLGAME_END_STOPPED, false);
        return false;
    }
    sgPlayers[playerid][sgPlayerQuoteValid] = false;
    sgPlayers[playerid][sgPlayerQuoteTable] = INVALID_SHELLGAME_TABLE;
    sgPlayers[playerid][sgPlayerBallShell] = _:INVALID_SHELLGAME_SLOT;
    if (!SG_BeginPreview(playerid))
    {
        SG_Notify(playerid, SHELLGAME_COLOUR_ERROR, "The shell game ball preview could not be shown.");
        SG_EmitResult(playerid, SHELLGAME_RESULT_VOID);
        SG_EndSession(playerid, SHELLGAME_END_INTERNAL_ERROR, true);
        return false;
    }
    return true;
}

stock bool:ShellGame_Stop(playerid)
{
    if (!SG_IsPlayerIndexValid(playerid)
        || sgPlayers[playerid][sgPlayerState] == SHELLGAME_STATE_NONE
        || sgPlayers[playerid][sgPlayerState] == SHELLGAME_STATE_REVEAL_SELECTED
        || sgPlayers[playerid][sgPlayerState] == SHELLGAME_STATE_REVEAL_ALL
        || sgPlayers[playerid][sgPlayerInCallback])
    {
        return false;
    }

    new const tableid = sgPlayers[playerid][sgPlayerTable];
    if (!ShellGame_IsValidTable(tableid) || sgTables[tableid][sgTableDestroying])
    {
        return false;
    }

    if (sgPlayers[playerid][sgPlayerState] == SHELLGAME_STATE_BETWEEN_ROUNDS)
    {
        SG_EndSession(playerid, SHELLGAME_END_STOPPED, false);
    }
    else
    {
        sgPlayers[playerid][sgPlayerStakeLive] = false;
        SG_EmitResult(playerid, SHELLGAME_RESULT_FORFEIT);
        SG_EndSession(playerid, SHELLGAME_END_FORFEIT, false);
    }
    return true;
}

stock bool:ShellGame_Void(playerid)
{
    if (!SG_IsPlayerIndexValid(playerid)
        || sgPlayers[playerid][sgPlayerState] == SHELLGAME_STATE_NONE
        || sgPlayers[playerid][sgPlayerInCallback])
    {
        return false;
    }
    new const tableid = sgPlayers[playerid][sgPlayerTable];
    if (!ShellGame_IsValidTable(tableid) || sgTables[tableid][sgTableDestroying])
    {
        return false;
    }
    if (sgPlayers[playerid][sgPlayerStakeLive])
    {
        SG_EmitResult(playerid, SHELLGAME_RESULT_VOID);
    }
    SG_EndSession(playerid, SHELLGAME_END_VOIDED, true);
    return true;
}

// -------------------------------------------------------------------------
// Per-player timer
// -------------------------------------------------------------------------

public SG_InternalTick(playerid, generation)
{
    if (!SG_IsPlayerIndexValid(playerid)
        || generation != sgPlayers[playerid][sgPlayerGeneration]
        || sgPlayers[playerid][sgPlayerState] == SHELLGAME_STATE_NONE)
    {
        return 0;
    }

    new const tableid = sgPlayers[playerid][sgPlayerTable];
    if (!ShellGame_IsValidTable(tableid))
    {
        if (sgPlayers[playerid][sgPlayerStakeLive])
        {
            SG_EmitResult(playerid, SHELLGAME_RESULT_VOID);
        }
        SG_EndSession(playerid, SHELLGAME_END_TABLE_DESTROYED, true);
        return 0;
    }
    if (!SG_IsActiveEnvironmentValid(playerid, tableid))
    {
        if (sgPlayers[playerid][sgPlayerState] == SHELLGAME_STATE_REVEAL_SELECTED
            || sgPlayers[playerid][sgPlayerState] == SHELLGAME_STATE_REVEAL_ALL)
        {
            // Settle locked results even when the environment becomes invalid.
            printf(
                "[shellgame] WARNING: player %d level %d left the valid environment during locked reveal.",
                playerid,
                sgPlayers[playerid][sgPlayerLevel]
            );
            SG_ResolveRound(playerid, false);
            if (sgPlayers[playerid][sgPlayerState] != SHELLGAME_STATE_NONE)
            {
                SG_EndSession(playerid, SHELLGAME_END_INTERNAL_ERROR, false);
            }
        }
        else if (sgPlayers[playerid][sgPlayerState] == SHELLGAME_STATE_SHUFFLING || sgPlayers[playerid][sgPlayerState] == SHELLGAME_STATE_SELECTING)
        {
            // Leaving during shuffling or selection forfeits the round.
            if (sgPlayers[playerid][sgPlayerStakeLive])
            {
                sgPlayers[playerid][sgPlayerStakeLive] = false;
                sgPlayers[playerid][sgPlayerReturn] = 0;
                SG_EmitResult(playerid, SHELLGAME_RESULT_FORFEIT);
            }
            SG_EndSession(playerid, SHELLGAME_END_FORFEIT, false);
        }
        else if (sgPlayers[playerid][sgPlayerState] == SHELLGAME_STATE_BETWEEN_ROUNDS)
        {
            SG_EndSession(playerid, SHELLGAME_END_STOPPED, false);
        }
        else
        {
            if (sgPlayers[playerid][sgPlayerStakeLive])
            {
                SG_EmitResult(playerid, SHELLGAME_RESULT_VOID);
            }
            SG_EndSession(playerid, SHELLGAME_END_INTERNAL_ERROR, true);
        }
        return 0;
    }

    new const now = GetTickCount();
    switch (sgPlayers[playerid][sgPlayerState])
    {
        case SHELLGAME_STATE_NONE:
        {
        }
        case SHELLGAME_STATE_PREVIEW:
        {
            if (SG_HasElapsed(now, sgPlayers[playerid][sgPlayerPhaseTick], sgTables[tableid][sgTablePreviewMs]))
            {
                new const ballSlot = SG_FindShellSlot(playerid, sgPlayers[playerid][sgPlayerBallShell]);
                if (!SG_SetShellPosition(
                    playerid,
                    sgPlayers[playerid][sgPlayerBallShell],
                    ballSlot,
                    true
                ) || !SG_MoveShellToPose(
                    playerid,
                    sgPlayers[playerid][sgPlayerBallShell],
                    ballSlot,
                    false,
                    sgTables[tableid][sgTableLowerMs]
                ))
                {
                    SG_Notify(playerid, SHELLGAME_COLOUR_ERROR, "The shell game could not lower its shell safely.");
                    SG_EmitResult(playerid, SHELLGAME_RESULT_VOID);
                    SG_EndSession(playerid, SHELLGAME_END_INTERNAL_ERROR, true);
                    return 0;
                }
                // Keep the ball visible until the shell closes completely.
                sgPlayers[playerid][sgPlayerState] = SHELLGAME_STATE_LOWERING;
                sgPlayers[playerid][sgPlayerPhaseTick] = GetTickCount();
                SG_ShowRoundHeader(playerid, "~y~GET READY");
            }
        }
        case SHELLGAME_STATE_LOWERING:
        {
            if (SG_HasElapsed(now, sgPlayers[playerid][sgPlayerPhaseTick], sgTables[tableid][sgTableLowerMs]))
            {
                new const ballSlot = SG_FindShellSlot(
                    playerid,
                    sgPlayers[playerid][sgPlayerBallShell]
                );
                if (!SG_SetShellPosition(
                    playerid,
                    sgPlayers[playerid][sgPlayerBallShell],
                    ballSlot,
                    false
                ) || !SG_HideBallObject(playerid)
                    || !SG_SynchroniseSessionObjects(playerid, false, false))
                {
                    SG_Notify(playerid, SHELLGAME_COLOUR_ERROR, "The shell game could not conceal the ball safely.");
                    SG_EmitResult(playerid, SHELLGAME_RESULT_VOID);
                    SG_EndSession(playerid, SHELLGAME_END_INTERNAL_ERROR, true);
                    return 0;
                }
                sgPlayers[playerid][sgPlayerState] = SHELLGAME_STATE_SHUFFLING;
                sgPlayers[playerid][sgPlayerSwapActive] = false;
                SG_ApplyShuffleAnimations(playerid, tableid);
                SG_ShowRoundHeader(playerid, "~r~SHUFFLING~w~~n~Follow its shell");
                SG_BeginSwap(playerid);
            }
        }
        case SHELLGAME_STATE_SHUFFLING:
        {
            if (sgPlayers[playerid][sgPlayerSwapActive])
            {
                SG_UpdateSwap(playerid, now);
            }
            else if (SG_HasElapsed(
                now,
                sgPlayers[playerid][sgPlayerSwapPauseTick],
                sgTables[tableid][sgTableSwapPauseMs]
            ))
            {
                SG_BeginSwap(playerid);
            }
        }
        case SHELLGAME_STATE_SELECTING:
        {
            if (SG_HasElapsed(now, sgPlayers[playerid][sgPlayerChoiceTick], sgTables[tableid][sgTableChoiceMs]))
            {
                sgPlayers[playerid][sgPlayerSelectedSlot] = _:INVALID_SHELLGAME_SLOT;
                sgPlayers[playerid][sgPlayerWon] = false;
                sgPlayers[playerid][sgPlayerState] = SHELLGAME_STATE_REVEAL_ALL;
                sgPlayers[playerid][sgPlayerRevealClosing] = false;
                sgPlayers[playerid][sgPlayerPhaseTick] = now;
                SG_EmitChoiceLocked(playerid, INVALID_SHELLGAME_SLOT, now);
                if (!SG_HideSelector(playerid))
                {
                    printf(
                        "[shellgame] WARNING: player %d level %d timeout reveal could not remove the selector.",
                        playerid,
                        sgPlayers[playerid][sgPlayerLevel]
                    );
                    SG_Notify(playerid, SHELLGAME_COLOUR_ERROR, "The timeout result could not be displayed; it will still be settled.");
                    SG_FinishLockedRevealFailure(playerid);
                    return 0;
                }
                if (!SG_CreateAndSynchroniseRevealBall(playerid))
                {
                    printf(
                        "[shellgame] WARNING: player %d level %d timeout reveal ball failed creation or visibility synchronisation.",
                        playerid,
                        sgPlayers[playerid][sgPlayerLevel]
                    );
                    SG_Notify(playerid, SHELLGAME_COLOUR_ERROR, "The timeout result could not be displayed; it will still be settled.");
                    SG_FinishLockedRevealFailure(playerid);
                    return 0;
                }
                if (!SG_RaiseAllShells(
                    playerid,
                    SG_GetShellMoveDuration(tableid, sgTables[tableid][sgTableRevealMs])
                ))
                {
                    printf(
                        "[shellgame] WARNING: player %d level %d timeout reveal could not animate all shells.",
                        playerid,
                        sgPlayers[playerid][sgPlayerLevel]
                    );
                    SG_Notify(playerid, SHELLGAME_COLOUR_ERROR, "The timeout result could not be animated; it will still be settled.");
                    SG_FinishLockedRevealFailure(playerid);
                    return 0;
                }
                sgPlayers[playerid][sgPlayerPhaseTick] = GetTickCount();
                SG_ShowRoundHeader(playerid, "~r~TIME EXPIRED~w~~n~Revealing all shells...");
            }
        }
        case SHELLGAME_STATE_REVEAL_SELECTED:
        {
            if (SG_HasElapsed(now, sgPlayers[playerid][sgPlayerPhaseTick], sgTables[tableid][sgTableRevealMs]))
            {
                new const selectedSlot = sgPlayers[playerid][sgPlayerSelectedSlot];
                new const selectedShell =
                    sgPlayers[playerid][sgPlayerShellAtSlot][selectedSlot];
                if (!SG_SetShellPosition(
                    playerid,
                    selectedShell,
                    selectedSlot,
                    true
                ) || !SG_RaiseAllShells(
                    playerid,
                    SG_GetShellMoveDuration(tableid, sgTables[tableid][sgTableRevealMs])
                ))
                {
                    printf(
                        "[shellgame] WARNING: player %d level %d reveal could not animate all shells.",
                        playerid,
                        sgPlayers[playerid][sgPlayerLevel]
                    );
                    SG_Notify(playerid, SHELLGAME_COLOUR_ERROR, "The locked result could not be fully animated; it will still be settled.");
                    SG_FinishLockedRevealFailure(playerid);
                    return 0;
                }
                sgPlayers[playerid][sgPlayerState] = SHELLGAME_STATE_REVEAL_ALL;
                sgPlayers[playerid][sgPlayerRevealClosing] = false;
                sgPlayers[playerid][sgPlayerPhaseTick] = GetTickCount();
                SG_ShowRoundHeader(playerid, "~y~REVEALING ALL SHELLS");
            }
        }
        case SHELLGAME_STATE_REVEAL_ALL:
        {
            if (!sgPlayers[playerid][sgPlayerRevealClosing]
                && SG_HasElapsed(
                    now,
                    sgPlayers[playerid][sgPlayerPhaseTick],
                    sgTables[tableid][sgTableRevealMs]
                ))
            {
                if (!SG_MoveAllShellsToPose(playerid, true, 0)
                    || !SG_MoveAllShellsToPose(
                        playerid,
                        false,
                        sgTables[tableid][sgTableLowerMs]
                    ))
                {
                    printf(
                        "[shellgame] WARNING: player %d level %d reveal could not close all shells.",
                        playerid,
                        sgPlayers[playerid][sgPlayerLevel]
                    );
                    SG_Notify(playerid, SHELLGAME_COLOUR_ERROR, "The locked result could not finish animating; it will still be settled.");
                    SG_FinishLockedRevealFailure(playerid);
                    return 0;
                }
                sgPlayers[playerid][sgPlayerRevealClosing] = true;
                sgPlayers[playerid][sgPlayerPhaseTick] = GetTickCount();
                SG_ShowRoundHeader(playerid, "~y~CLOSING SHELLS");
            }
            else if (sgPlayers[playerid][sgPlayerRevealClosing]
                && SG_HasElapsed(
                    now,
                    sgPlayers[playerid][sgPlayerPhaseTick],
                    sgTables[tableid][sgTableLowerMs]
                ))
            {
                if (!SG_MoveAllShellsToPose(playerid, false, 0)
                    || !SG_HideBallObject(playerid)
                    || !SG_SynchroniseSessionObjects(playerid, false, false))
                {
                    printf(
                        "[shellgame] WARNING: player %d level %d reveal could not finish closing all shells.",
                        playerid,
                        sgPlayers[playerid][sgPlayerLevel]
                    );
                    SG_Notify(playerid, SHELLGAME_COLOUR_ERROR, "The locked result could not finish animating; it will still be settled.");
                    SG_FinishLockedRevealFailure(playerid);
                    return 0;
                }
                sgPlayers[playerid][sgPlayerRevealClosing] = false;
                SG_ResolveRound(playerid, true);
            }
        }
        case SHELLGAME_STATE_BETWEEN_ROUNDS:
        {
            if (SG_HasElapsed(now, sgPlayers[playerid][sgPlayerPhaseTick], sgTables[tableid][sgTableBetweenMs]))
            {
                SG_EndSession(playerid, SHELLGAME_END_STOPPED, false);
            }
        }
    }
    return 1;
}

// -------------------------------------------------------------------------
// Public table API
// -------------------------------------------------------------------------

static stock SG_FindNearbyTable(playerid, excludedTable = INVALID_SHELLGAME_TABLE);

static stock bool:SG_AreDefaultTableSettingsValid()
{
    return SHELLGAME_DEFAULT_BASE_STAKE >= 0 && SHELLGAME_DEFAULT_PAYOUT >= 0.0 && SHELLGAME_DEFAULT_START_LEVEL >= 1 && SHELLGAME_DEFAULT_MAX_LEVEL >= 0 &&
    (SHELLGAME_DEFAULT_MAX_LEVEL == SHELLGAME_UNLIMITED || SHELLGAME_DEFAULT_MAX_LEVEL >= SHELLGAME_DEFAULT_START_LEVEL) &&
    SHELLGAME_DEFAULT_BASE_SHUFFLES >= 1 &&
    SHELLGAME_DEFAULT_SHUFFLES_PER_LEVEL >= 0 &&
    SHELLGAME_DEFAULT_MAX_TABLE_SHUFFLES >= 0 &&
    SHELLGAME_DEFAULT_MAX_TABLE_SHUFFLES <= SHELLGAME_MAX_SHUFFLES &&
    SHELLGAME_DEFAULT_SWAP_MS >= SHELLGAME_TICK_MS &&
    SHELLGAME_DEFAULT_MIN_SWAP_MS >= SHELLGAME_TICK_MS &&
    SHELLGAME_DEFAULT_MIN_SWAP_MS <= SHELLGAME_DEFAULT_SWAP_MS &&
    SHELLGAME_DEFAULT_SPEED_PER_LEVEL >= 0.0 &&
    SHELLGAME_DEFAULT_SWAP_PAUSE_MS >= 0 &&
    SHELLGAME_DEFAULT_PREVIEW_MS >= 0 &&
    SHELLGAME_DEFAULT_LOWER_MS >= 0 &&
    SHELLGAME_DEFAULT_CHOICE_MS >= 1 &&
    SHELLGAME_DEFAULT_REVEAL_MS >= 0 &&
    SHELLGAME_DEFAULT_BETWEEN_MS >= 1 &&
    SHELLGAME_DEFAULT_CAPACITY >= 0;
}

stock ShellGame_CreateTable(
    Float:x,
    Float:y,
    Float:z,
    Float:angle = 90.0,
    worldid = 0,
    interiorid = -1,
    Float:radius = SHELLGAME_DEFAULT_RADIUS,
    bool:createDealer = true,
    Float:streamDistance = SHELLGAME_STREAM_DISTANCE,
    Float:drawDistance = SHELLGAME_DRAW_DISTANCE
)
{
    new const tableid = SG_GetFreeTableID();
    if (tableid == INVALID_SHELLGAME_TABLE || !SG_AreDefaultTableSettingsValid() || radius <= 0.0 || streamDistance <= 0.0 || drawDistance < 0.0)
    {
        return INVALID_SHELLGAME_TABLE;
    }

    sgTables[tableid][sgTableX] = x;
    sgTables[tableid][sgTableDestroying] = false;
    sgTables[tableid][sgTableInCallback] = false;
    sgTables[tableid][sgTableY] = y;
    sgTables[tableid][sgTableZ] = z;
    sgTables[tableid][sgTableAngle] = angle;
    sgTables[tableid][sgTableRadius] = radius;
    sgTables[tableid][sgTableWorld] = worldid;
    sgTables[tableid][sgTableInterior] = interiorid;
    sgTables[tableid][sgTableStreamDistance] = streamDistance;
    sgTables[tableid][sgTableDrawDistance] = drawDistance;

    sgTables[tableid][sgTableObject] = CreateDynamicObject(
        SHELLGAME_MODEL_TABLE,
        x,
        y,
        z,
        0.0,
        0.0,
        angle,
        worldid,
        interiorid,
        -1,
        streamDistance,
        drawDistance,
        SG_NO_AREA_FILTER,
        SHELLGAME_STREAMER_PRIORITY
    );
    if (sgTables[tableid][sgTableObject] == SG_INVALID_OBJECT)
    {
        return INVALID_SHELLGAME_TABLE;
    }

    new Float:objectX, Float:objectY, Float:objectZ;
    for (new shell; shell < 3; ++shell)
    {
        SG_GetSlotPosition(tableid, shell, objectX, objectY, objectZ);
        sgTables[tableid][sgTableIdleShell][shell] = CreateDynamicObject(
            SHELLGAME_MODEL_SHELL,
            objectX,
            objectY,
            objectZ,
            180.0,
            0.0,
            angle - 90.0,
            worldid,
            interiorid,
            -1,
            streamDistance,
            drawDistance,
            SG_NO_AREA_FILTER,
            SHELLGAME_STREAMER_PRIORITY
        );
        if (sgTables[tableid][sgTableIdleShell][shell] == SG_INVALID_OBJECT)
        {
            for (new created; created < shell; ++created)
            {
                DestroyDynamicObject(sgTables[tableid][sgTableIdleShell][created]);
            }
            DestroyDynamicObject(sgTables[tableid][sgTableObject]);
            return INVALID_SHELLGAME_TABLE;
        }
    }

    sgTables[tableid][sgTableArea] = CreateDynamicSphere(x, y, z, radius, worldid, interiorid);
    if (sgTables[tableid][sgTableArea] == SG_INVALID_AREA)
    {
        for (new shell; shell < 3; ++shell)
        {
            DestroyDynamicObject(sgTables[tableid][sgTableIdleShell][shell]);
        }
        DestroyDynamicObject(sgTables[tableid][sgTableObject]);
        return INVALID_SHELLGAME_TABLE;
    }

    sgTables[tableid][sgTableDealer] = SG_INVALID_ACTOR;
    if (createDealer)
    {
        SG_LocalToWorld(tableid, SHELLGAME_DEALER_FORWARD, SHELLGAME_DEALER_LATERAL, objectX, objectY);
        sgTables[tableid][sgTableDealer] = CreateDynamicActor(SHELLGAME_DEALER_SKIN, objectX, objectY, z + SHELLGAME_DEALER_Z_OFFSET, angle, true, 100.0, worldid, interiorid, -1, streamDistance);
        if (sgTables[tableid][sgTableDealer] == SG_INVALID_ACTOR)
        {
            DestroyDynamicArea(sgTables[tableid][sgTableArea]);
            for (new shell; shell < 3; ++shell)
            {
                DestroyDynamicObject(sgTables[tableid][sgTableIdleShell][shell]);
            }
            DestroyDynamicObject(sgTables[tableid][sgTableObject]);
            return INVALID_SHELLGAME_TABLE;
        }
    }

    sgTables[tableid][sgTableBaseStake] = SHELLGAME_DEFAULT_BASE_STAKE;
    sgTables[tableid][sgTablePayout] = SHELLGAME_DEFAULT_PAYOUT;
    sgTables[tableid][sgTableStartLevel] = SHELLGAME_DEFAULT_START_LEVEL;
    sgTables[tableid][sgTableMaxLevel] = SHELLGAME_DEFAULT_MAX_LEVEL;
    sgTables[tableid][sgTableBaseShuffles] = SHELLGAME_DEFAULT_BASE_SHUFFLES;
    sgTables[tableid][sgTableShufflesPerLevel] = SHELLGAME_DEFAULT_SHUFFLES_PER_LEVEL;
    sgTables[tableid][sgTableMaxShuffles] = SHELLGAME_DEFAULT_MAX_TABLE_SHUFFLES;
    sgTables[tableid][sgTableBaseSwapMs] = SHELLGAME_DEFAULT_SWAP_MS;
    sgTables[tableid][sgTableMinSwapMs] = SHELLGAME_DEFAULT_MIN_SWAP_MS;
    sgTables[tableid][sgTableSpeedPerLevel] = SHELLGAME_DEFAULT_SPEED_PER_LEVEL;
    sgTables[tableid][sgTableFakeChance] = SHELLGAME_DEFAULT_FAKE_CHANCE;
    sgTables[tableid][sgTableSwapPauseMs] = SHELLGAME_DEFAULT_SWAP_PAUSE_MS;
    sgTables[tableid][sgTablePreviewMs] = SHELLGAME_DEFAULT_PREVIEW_MS;
    sgTables[tableid][sgTableLowerMs] = SHELLGAME_DEFAULT_LOWER_MS;
    sgTables[tableid][sgTableChoiceMs] = SHELLGAME_DEFAULT_CHOICE_MS;
    sgTables[tableid][sgTableRevealMs] = SHELLGAME_DEFAULT_REVEAL_MS;
    sgTables[tableid][sgTableBetweenMs] = SHELLGAME_DEFAULT_BETWEEN_MS;
    sgTables[tableid][sgTableCapacity] = SHELLGAME_DEFAULT_CAPACITY;
    sgTables[tableid][sgTableActivePlayers] = 0;
    sgTables[tableid][sgTableShufflingPlayers] = 0;
    sgTables[tableid][sgTableValid] = true;

    if (funcidx("OnShellGameTableCreated") != -1)
    {
        sgTables[tableid][sgTableInCallback] = true;
        CallLocalFunction("OnShellGameTableCreated", "i", tableid);
        sgTables[tableid][sgTableInCallback] = false;
    }

    // Refresh Streamer state so stationary nearby players see the new table.
    for (new playerid; playerid < MAX_PLAYERS; ++playerid)
    {
        if (IsPlayerConnected(playerid))
        {
            Streamer_Update(playerid, -1);
        }
    }
    return tableid;
}

stock bool:ShellGame_DestroyTable(tableid)
{
    if (!ShellGame_IsValidTable(tableid) || sgTables[tableid][sgTableDestroying] || sgTables[tableid][sgTableInCallback])
    {
        return false;
    }

    for (new playerid; playerid < MAX_PLAYERS; ++playerid)
    {
        if (sgPlayers[playerid][sgPlayerTable] == tableid && sgPlayers[playerid][sgPlayerInCallback])
        {
            return false;
        }
    }

    // Block start or destruction re-entry before ending table sessions.
    sgTables[tableid][sgTableDestroying] = true;

    for (new playerid; playerid < MAX_PLAYERS; ++playerid)
    {
        if (sgPlayers[playerid][sgPlayerTable] == tableid && sgPlayers[playerid][sgPlayerState] != SHELLGAME_STATE_NONE)
        {
            if (sgPlayers[playerid][sgPlayerStakeLive])
            {
                SG_EmitResult(playerid, SHELLGAME_RESULT_VOID);
            }
            SG_EndSession(playerid, SHELLGAME_END_TABLE_DESTROYED, true);
        }
    }

    DestroyDynamicObject(sgTables[tableid][sgTableObject]);
    for (new shell; shell < 3; ++shell)
    {
        DestroyDynamicObject(sgTables[tableid][sgTableIdleShell][shell]);
        sgTables[tableid][sgTableIdleShell][shell] = SG_INVALID_OBJECT;
    }
    DestroyDynamicArea(sgTables[tableid][sgTableArea]);
    if (sgTables[tableid][sgTableDealer] != SG_INVALID_ACTOR)
    {
        DestroyDynamicActor(sgTables[tableid][sgTableDealer]);
    }

    sgTables[tableid][sgTableObject] = SG_INVALID_OBJECT;
    sgTables[tableid][sgTableArea] = SG_INVALID_AREA;
    sgTables[tableid][sgTableDealer] = SG_INVALID_ACTOR;
    sgTables[tableid][sgTableValid] = false;

    for (new playerid; playerid < MAX_PLAYERS; ++playerid)
    {
        new bool:refreshPrompt;
        if (sgPlayers[playerid][sgPlayerQuoteTable] == tableid)
        {
            SG_InvalidateQuote(playerid);
            refreshPrompt = true;
        }
        if (sgPlayers[playerid][sgPlayerNearbyTable] == tableid)
        {
            sgPlayers[playerid][sgPlayerNearbyTable] = INVALID_SHELLGAME_TABLE;
            refreshPrompt = true;
        }
        if (refreshPrompt && sgPlayers[playerid][sgPlayerState] == SHELLGAME_STATE_NONE && IsPlayerConnected(playerid))
        {
            new const nearbyTable = SG_FindNearbyTable(playerid, tableid);
            sgPlayers[playerid][sgPlayerNearbyTable] = nearbyTable;
            if (nearbyTable != INVALID_SHELLGAME_TABLE)
            {
                SG_ShowTablePrompt(playerid, nearbyTable);
            }
            else
            {
                SG_HideStatus(playerid);
            }
        }
    }

    if (funcidx("OnShellGameTableDestroyed") != -1)
    {
        sgTables[tableid][sgTableInCallback] = true;
        CallLocalFunction("OnShellGameTableDestroyed", "i", tableid);
        sgTables[tableid][sgTableInCallback] = false;
    }
    sgTables[tableid][sgTableDestroying] = false;
    return true;
}

stock ShellGame_DestroyAllTables()
{
    new destroyed;
    for (new tableid; tableid < SHELLGAME_MAX_TABLES; ++tableid)
    {
        if (ShellGame_DestroyTable(tableid))
        {
            ++destroyed;
        }
    }
    return destroyed;
}

stock ShellGame_GetTableCount()
{
    new count;
    for (new tableid; tableid < SHELLGAME_MAX_TABLES; ++tableid)
    {
        if (sgTables[tableid][sgTableValid])
        {
            ++count;
        }
    }
    return count;
}

stock ShellGame_GetTableActivePlayers(tableid)
{
    return ShellGame_IsValidTable(tableid) ? sgTables[tableid][sgTableActivePlayers] : 0;
}

stock bool:ShellGame_GetTablePosition(tableid, &Float:x, &Float:y, &Float:z, &Float:angle)
{
    if (!ShellGame_IsValidTable(tableid))
    {
        return false;
    }
    x = sgTables[tableid][sgTableX];
    y = sgTables[tableid][sgTableY];
    z = sgTables[tableid][sgTableZ];
    angle = sgTables[tableid][sgTableAngle];
    return true;
}

stock bool:ShellGame_SetTableLevels(tableid, startLevel, maxLevel = SHELLGAME_UNLIMITED)
{
    if (!ShellGame_IsValidTable(tableid) || startLevel < 1 || maxLevel < 0 || (maxLevel > 0 && maxLevel < startLevel))
    {
        return false;
    }
    sgTables[tableid][sgTableStartLevel] = startLevel;
    sgTables[tableid][sgTableMaxLevel] = maxLevel;
    return true;
}

stock bool:ShellGame_SetTableEconomy(tableid, baseStake, Float:payoutMultiplier)
{
    if (!ShellGame_IsValidTable(tableid) || baseStake < 0 || payoutMultiplier < 0.0)
    {
        return false;
    }
    sgTables[tableid][sgTableBaseStake] = baseStake;
    sgTables[tableid][sgTablePayout] = payoutMultiplier;
    return true;
}

stock bool:ShellGame_SetTableDifficulty(tableid, baseShuffles, shufflesPerLevel, maxShuffles, baseSwapMs, minSwapMs, Float:speedPerLevel)
{
    if (!ShellGame_IsValidTable(tableid) || baseShuffles < 1 || shufflesPerLevel < 0 || maxShuffles < 0 || maxShuffles > SHELLGAME_MAX_SHUFFLES || baseSwapMs < SHELLGAME_TICK_MS ||
        minSwapMs < SHELLGAME_TICK_MS ||
        minSwapMs > baseSwapMs ||
        speedPerLevel < 0.0)
    {
        return false;
    }
    sgTables[tableid][sgTableBaseShuffles] = baseShuffles;
    sgTables[tableid][sgTableShufflesPerLevel] = shufflesPerLevel;
    sgTables[tableid][sgTableMaxShuffles] = maxShuffles;
    sgTables[tableid][sgTableBaseSwapMs] = baseSwapMs;
    sgTables[tableid][sgTableMinSwapMs] = minSwapMs;
    sgTables[tableid][sgTableSpeedPerLevel] = speedPerLevel;
    return true;
}

stock ShellGame_GetTableFakeChance(tableid)
{
    return ShellGame_IsValidTable(tableid) ? sgTables[tableid][sgTableFakeChance] : -1;
}

stock bool:ShellGame_SetTableFakeChance(tableid, percent)
{
    if (!ShellGame_IsValidTable(tableid) || percent < 0 || percent > 100)
    {
        return false;
    }
    sgTables[tableid][sgTableFakeChance] = percent;
    return true;
}

stock bool:ShellGame_SetTableTimings(tableid, previewMs, lowerMs, swapPauseMs, choiceMs, revealMs, betweenRoundsMs)
{
    if (!ShellGame_IsValidTable(tableid) || previewMs < 0 || lowerMs < 0 || swapPauseMs < 0 || choiceMs < 1 || revealMs < 0 || betweenRoundsMs < 1)
    {
        return false;
    }
    sgTables[tableid][sgTablePreviewMs] = previewMs;
    sgTables[tableid][sgTableLowerMs] = lowerMs;
    sgTables[tableid][sgTableSwapPauseMs] = swapPauseMs;
    sgTables[tableid][sgTableChoiceMs] = choiceMs;
    sgTables[tableid][sgTableRevealMs] = revealMs;
    sgTables[tableid][sgTableBetweenMs] = betweenRoundsMs;
    return true;
}

stock bool:ShellGame_SetTableCapacity(tableid, capacity = SHELLGAME_UNLIMITED)
{
    if (!ShellGame_IsValidTable(tableid) || capacity < 0)
    {
        return false;
    }
    sgTables[tableid][sgTableCapacity] = capacity;
    return true;
}

stock ShellGame_GetTableMaxLevel(tableid)
{
    return ShellGame_IsValidTable(tableid) ? sgTables[tableid][sgTableMaxLevel] : 0;
}

// -------------------------------------------------------------------------
// Automatic interaction and callback chaining
// -------------------------------------------------------------------------
static stock SG_FindNearbyTable(playerid, excludedTable = INVALID_SHELLGAME_TABLE)
{
    for (new tableid; tableid < SHELLGAME_MAX_TABLES; ++tableid)
    {
        if (tableid != excludedTable && ShellGame_IsValidTable(tableid) && ShellGame_IsPlayerAtTable(playerid, tableid))
        {
            return tableid;
        }
    }
    return INVALID_SHELLGAME_TABLE;
}

static stock SG_ScriptInit()
{
    for (new playerid; playerid < MAX_PLAYERS; ++playerid)
    {
        SG_InitPlayer(playerid);
    }
    print("[shellgame] Reusable multi-session shell game loaded.");
}

static stock SG_ScriptExit()
{
    for (new playerid; playerid < MAX_PLAYERS; ++playerid)
    {
        if (sgPlayers[playerid][sgPlayerState] != SHELLGAME_STATE_NONE)
        {
            if (sgPlayers[playerid][sgPlayerStakeLive])
            {
                SG_EmitResult(playerid, SHELLGAME_RESULT_VOID);
            }
            SG_EndSession(playerid, SHELLGAME_END_SCRIPT_EXIT, true);
        }
        SG_DestroyTextDraw(playerid);
    }
    ShellGame_DestroyAllTables();
    print("[shellgame] Unloaded.");
}

public OnGameModeInit()
{
    SG_ScriptInit();
#if defined SG_OnGameModeInit
    return SG_OnGameModeInit();
#else
    return 1;
#endif
}

#if defined _ALS_OnGameModeInit
    #undef OnGameModeInit
#else
    #define _ALS_OnGameModeInit
#endif
#define OnGameModeInit SG_OnGameModeInit
#if defined SG_OnGameModeInit
    forward SG_OnGameModeInit();
#endif

public OnGameModeExit()
{
    SG_ScriptExit();
#if defined SG_OnGameModeExit
    return SG_OnGameModeExit();
#else
    return 1;
#endif
}

#if defined _ALS_OnGameModeExit
    #undef OnGameModeExit
#else
    #define _ALS_OnGameModeExit
#endif
#define OnGameModeExit SG_OnGameModeExit
#if defined SG_OnGameModeExit
    forward SG_OnGameModeExit();
#endif

public OnPlayerConnect(playerid)
{
    SG_InitPlayer(playerid);
    SG_PreloadAnimationLibraries(playerid);
#if defined SG_OnPlayerConnect
    return SG_OnPlayerConnect(playerid);
#else
    return 1;
#endif
}

#if defined _ALS_OnPlayerConnect
    #undef OnPlayerConnect
#else
    #define _ALS_OnPlayerConnect
#endif
#define OnPlayerConnect SG_OnPlayerConnect
#if defined SG_OnPlayerConnect
    forward SG_OnPlayerConnect(playerid);
#endif

public OnPlayerDisconnect(playerid, reason)
{
    sgPlayers[playerid][sgPlayerSuppressAnimations] = true;
    if (sgPlayers[playerid][sgPlayerState] != SHELLGAME_STATE_NONE)
    {
        if (sgPlayers[playerid][sgPlayerState] == SHELLGAME_STATE_REVEAL_SELECTED || sgPlayers[playerid][sgPlayerState] == SHELLGAME_STATE_REVEAL_ALL)
        {
            // Settle a locked result even if the player disconnects.
            SG_ResolveRound(playerid, false);
            if (sgPlayers[playerid][sgPlayerState] != SHELLGAME_STATE_NONE)
            {
                SG_EndSession(playerid, SHELLGAME_END_DISCONNECT, false);
            }
        }
        else
        {
            if (sgPlayers[playerid][sgPlayerStakeLive])
            {
                sgPlayers[playerid][sgPlayerStakeLive] = false;
                sgPlayers[playerid][sgPlayerReturn] = 0;
                SG_EmitResult(playerid, SHELLGAME_RESULT_FORFEIT);
            }
            SG_EndSession(playerid, SHELLGAME_END_DISCONNECT, false);
        }
    }
    SG_DestroyTextDraw(playerid);

#if defined SG_OnPlayerDisconnect
    return SG_OnPlayerDisconnect(playerid, reason);
#else
    return 1;
#endif
}

#if defined _ALS_OnPlayerDisconnect
    #undef OnPlayerDisconnect
#else
    #define _ALS_OnPlayerDisconnect
#endif
#define OnPlayerDisconnect SG_OnPlayerDisconnect
#if defined SG_OnPlayerDisconnect
    forward SG_OnPlayerDisconnect(playerid, reason);
#endif

public OnPlayerDeath(playerid, killerid, WEAPON:reason)
{
    if (sgPlayers[playerid][sgPlayerState] != SHELLGAME_STATE_NONE)
    {
        if (sgPlayers[playerid][sgPlayerState] == SHELLGAME_STATE_REVEAL_SELECTED || sgPlayers[playerid][sgPlayerState] == SHELLGAME_STATE_REVEAL_ALL)
        {
            // Resolve the locked result before handling the death.
            SG_ResolveRound(playerid, false);
            if (sgPlayers[playerid][sgPlayerState] != SHELLGAME_STATE_NONE)
            {
                SG_EndSession(playerid, SHELLGAME_END_INTERNAL_ERROR, false);
            }
        }
        else if (sgPlayers[playerid][sgPlayerState] == SHELLGAME_STATE_SHUFFLING || sgPlayers[playerid][sgPlayerState] == SHELLGAME_STATE_SELECTING)
        {
            // Death during shuffling or selection forfeits the round.
            if (sgPlayers[playerid][sgPlayerStakeLive])
            {
                sgPlayers[playerid][sgPlayerStakeLive] = false;
                sgPlayers[playerid][sgPlayerReturn] = 0;
                SG_EmitResult(playerid, SHELLGAME_RESULT_FORFEIT);
            }
            SG_EndSession(playerid, SHELLGAME_END_FORFEIT, false);
        }
        else if (sgPlayers[playerid][sgPlayerState] == SHELLGAME_STATE_BETWEEN_ROUNDS)
        {
            SG_EndSession(playerid, SHELLGAME_END_STOPPED, false);
        }
        else
        {
            if (sgPlayers[playerid][sgPlayerStakeLive])
            {
                SG_EmitResult(playerid, SHELLGAME_RESULT_VOID);
            }
            SG_EndSession(playerid, SHELLGAME_END_INTERNAL_ERROR, true);
        }
    }

#if defined SG_OnPlayerDeath
    return SG_OnPlayerDeath(playerid, killerid, reason);
#else
    return 1;
#endif
}

#if defined _ALS_OnPlayerDeath
    #undef OnPlayerDeath
#else
    #define _ALS_OnPlayerDeath
#endif
#define OnPlayerDeath SG_OnPlayerDeath
#if defined SG_OnPlayerDeath
    forward SG_OnPlayerDeath(playerid, killerid, WEAPON:reason);
#endif

public OnPlayerEnterDynamicArea(playerid, STREAMER_TAG_AREA:areaid)
{
    for (new tableid; tableid < SHELLGAME_MAX_TABLES; ++tableid)
    {
        if (sgTables[tableid][sgTableValid] && sgTables[tableid][sgTableArea] == areaid)
        {
            sgPlayers[playerid][sgPlayerNearbyTable] = tableid;
            if (sgPlayers[playerid][sgPlayerState] == SHELLGAME_STATE_NONE)
            {
                SG_ShowTablePrompt(playerid, tableid);
            }
            if (funcidx("OnShellGameEnterArea") != -1)
            {
                sgPlayers[playerid][sgPlayerInCallback] = true;
                sgTables[tableid][sgTableInCallback] = true;
                CallLocalFunction("OnShellGameEnterArea", "ii", playerid, tableid);
                sgTables[tableid][sgTableInCallback] = false;
                sgPlayers[playerid][sgPlayerInCallback] = false;
            }
            break;
        }
    }

#if defined SG_OnPlayerEnterDynArea
    return SG_OnPlayerEnterDynArea(playerid, areaid);
#else
    return 1;
#endif
}

#if defined _ALS_OnPlayerEnterDynamicArea
    #undef OnPlayerEnterDynamicArea
#else
    #define _ALS_OnPlayerEnterDynamicArea
#endif
#define OnPlayerEnterDynamicArea SG_OnPlayerEnterDynArea
#if defined SG_OnPlayerEnterDynArea
    forward SG_OnPlayerEnterDynArea(playerid, STREAMER_TAG_AREA:areaid);
#endif

public OnPlayerLeaveDynamicArea(playerid, STREAMER_TAG_AREA:areaid)
{
    for (new tableid; tableid < SHELLGAME_MAX_TABLES; ++tableid)
    {
        if (sgTables[tableid][sgTableValid] && sgTables[tableid][sgTableArea] == areaid)
        {
            if (funcidx("OnShellGameLeaveArea") != -1)
            {
                sgPlayers[playerid][sgPlayerInCallback] = true;
                sgTables[tableid][sgTableInCallback] = true;
                CallLocalFunction("OnShellGameLeaveArea", "ii", playerid, tableid);
                sgTables[tableid][sgTableInCallback] = false;
                sgPlayers[playerid][sgPlayerInCallback] = false;
            }
            if (sgPlayers[playerid][sgPlayerNearbyTable] == tableid)
            {
                if (sgPlayers[playerid][sgPlayerState] == SHELLGAME_STATE_NONE)
                {
                    SG_InvalidateQuote(playerid);
                }
                new const nearbyTable = SG_FindNearbyTable(playerid, tableid);
                sgPlayers[playerid][sgPlayerNearbyTable] = nearbyTable;
                if (nearbyTable != INVALID_SHELLGAME_TABLE && sgPlayers[playerid][sgPlayerState] == SHELLGAME_STATE_NONE)
                {
                    SG_ShowTablePrompt(playerid, nearbyTable);
                }
                else if (sgPlayers[playerid][sgPlayerState] == SHELLGAME_STATE_NONE)
                {
                    SG_HideStatus(playerid);
                }
            }
            break;
        }
    }

#if defined SG_OnPlayerLeaveDynArea
    return SG_OnPlayerLeaveDynArea(playerid, areaid);
#else
    return 1;
#endif
}

#if defined _ALS_OnPlayerLeaveDynamicArea
    #undef OnPlayerLeaveDynamicArea
#else
    #define _ALS_OnPlayerLeaveDynamicArea
#endif
#define OnPlayerLeaveDynamicArea SG_OnPlayerLeaveDynArea
#if defined SG_OnPlayerLeaveDynArea
    forward SG_OnPlayerLeaveDynArea(playerid, STREAMER_TAG_AREA:areaid);
#endif

public OnPlayerKeyStateChange(playerid, KEY:newkeys, KEY:oldkeys)
{
#if !defined SHELLGAME_DISABLE_DEFAULT_CONTROLS
    if (SG_PRESSED(KEY_SECONDARY_ATTACK))
    {
        switch (sgPlayers[playerid][sgPlayerState])
        {
            case SHELLGAME_STATE_NONE:
                {
                    new tableid = sgPlayers[playerid][sgPlayerNearbyTable];
                    if (!ShellGame_IsValidTable(tableid) || !ShellGame_IsPlayerAtTable(playerid, tableid))
                    {
                        tableid = SG_FindNearbyTable(playerid);
                    }
                    if (tableid != INVALID_SHELLGAME_TABLE)
                    {
                        if (sgPlayers[playerid][sgPlayerQuoteValid] && sgPlayers[playerid][sgPlayerQuoteTable] == tableid)
                        {
                            ShellGame_Start(playerid, tableid, true);
                        }
                        else
                        {
                            // Never charge before showing a fresh offer.
                            SG_ShowTablePrompt(playerid, tableid);
                        }
                    }
                }
            case SHELLGAME_STATE_SELECTING:
                {
                    ShellGame_Select(playerid, E_SHELLGAME_SLOT:sgPlayers[playerid][sgPlayerCurrentSlot]);
                }
            case SHELLGAME_STATE_BETWEEN_ROUNDS:
                {
                    ShellGame_Continue(playerid);
                }
        }
    }
    if (SG_PRESSED(KEY_SPRINT) && sgPlayers[playerid][sgPlayerState] == SHELLGAME_STATE_BETWEEN_ROUNDS)
    {
        ShellGame_Stop(playerid);
    }
#endif

#if defined SG_OnPlayerKeyStateChange
    return SG_OnPlayerKeyStateChange(playerid, newkeys, oldkeys);
#else
    return 1;
#endif
}

#if defined _ALS_OnPlayerKeyStateChange
    #undef OnPlayerKeyStateChange
#else
    #define _ALS_OnPlayerKeyStateChange
#endif
#define OnPlayerKeyStateChange SG_OnPlayerKeyStateChange
#if defined SG_OnPlayerKeyStateChange
    forward SG_OnPlayerKeyStateChange(playerid, KEY:newkeys, KEY:oldkeys);
#endif

public OnPlayerUpdate(playerid)
{
#if !defined SHELLGAME_DISABLE_DEFAULT_CONTROLS
    if (sgPlayers[playerid][sgPlayerState] == SHELLGAME_STATE_SELECTING)
    {
        new KEY:keys, updown, leftright;
        GetPlayerKeys(playerid, keys, updown, leftright);
        if (leftright != 0 && sgPlayers[playerid][sgPlayerLastLeftRight] == 0)
        {
            if (leftright < 0)
            {
                --sgPlayers[playerid][sgPlayerCurrentSlot];
                if (sgPlayers[playerid][sgPlayerCurrentSlot] < SG_SLOT_LEFT)
                {
                    sgPlayers[playerid][sgPlayerCurrentSlot] = SG_SLOT_RIGHT;
                }
            }
            else
            {
                ++sgPlayers[playerid][sgPlayerCurrentSlot];
                if (sgPlayers[playerid][sgPlayerCurrentSlot] > SG_SLOT_RIGHT)
                {
                    sgPlayers[playerid][sgPlayerCurrentSlot] = SG_SLOT_LEFT;
                }
            }
            if (!SG_UpdateSelector(playerid))
            {
                SG_EmitResult(playerid, SHELLGAME_RESULT_VOID);
                SG_EndSession(playerid, SHELLGAME_END_INTERNAL_ERROR, true);
            }
            else
            {
                if (sgPlayers[playerid][sgPlayerChoiceMoves] < SG_INT_MAX)
                {
                    ++sgPlayers[playerid][sgPlayerChoiceMoves];
                }
                SG_PlayInterfaceSound(playerid, SHELLGAME_SOUND_SELECTION_MOVE);
            }
        }
        if (sgPlayers[playerid][sgPlayerState] == SHELLGAME_STATE_SELECTING)
        {
            sgPlayers[playerid][sgPlayerLastLeftRight] = leftright;
        }
    #pragma unused keys, updown
    }
    else
    {
        sgPlayers[playerid][sgPlayerLastLeftRight] = 0;
    }
#endif

#if defined SG_OnPlayerUpdate
    return SG_OnPlayerUpdate(playerid);
#else
    return 1;
#endif
}

#if defined _ALS_OnPlayerUpdate
    #undef OnPlayerUpdate
#else
    #define _ALS_OnPlayerUpdate
#endif
#define OnPlayerUpdate SG_OnPlayerUpdate
#if defined SG_OnPlayerUpdate
    forward SG_OnPlayerUpdate(playerid);
#endif

#undef SG_PRESSED
#undef SG_INTERNAL_STOCK
